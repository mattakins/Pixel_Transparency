/*
  ____  _          _
 |  _ \(_)_  _____| |
 | |_) | \ \/ / _ \ |
 |  __/| |>  <  __/ |
 |_|___|_/_/\_\___|_|
 |_   _| __ __ _ _ __  ___ _ __   __ _ _ __ ___ _ __   ___ _   _
   | || '__/ _` | '_ \/ __| '_ \ / _` | '__/ _ \ '_ \ / __| | | |
   | || | | (_| | | | \__ \ |_) | (_| | | |  __/ | | | (__| |_| |
   |_||_|  \__,_|_| |_|___/ .__/ \__,_|_|  \___|_| |_|\___|\__, |
                          |_|                 SHADOW CACHE  |___/
    v3.1 by mattakins
    Copyright (C) 2025-2026 Matt Akins.
    License: MIT

    Builds the source-cell shadow cache before LCD rendering.
    GLSL port of pt-0-shadow-cache.slang. The preset gives this pass a
    floating-point buffer and the alias PixelShadowCache.

*/

#include "pt-params.inc"
#include "common.inc"
// @PARAMETERS

// Zero when the frontend has no sensor uniforms, which keeps the static offset.
uniform vec3 Accelerometer;

// Constant across the pass; integer cells are rounded on use.
COMPAT_VARYING vec2 shadow_origin;
COMPAT_VARYING vec2 native_radius;

#if defined(VERTEX)
void main() {
    gl_Position = MVPMatrix * VertexCoord;
    vTexCoord = outputCoord();
    vec2 offset = vec2(PT_SHADOW_OFFSET_X, PT_SHADOW_OFFSET_Y);
    if (PT_ACCEL_ENABLE > 0.5 && PT_SHADOW_MOTION > 0.5) {
        float magnitude = length(Accelerometer);
        if (magnitude > 0.01) {
            vec2 gravity = clamp(vec2(-Accelerometer.x, Accelerometer.y)
                / magnitude * PT_ACCEL_SENSITIVITY, vec2(-1.0), vec2(1.0));
            offset = vec2(PT_SHADOW_MOTION_X, PT_SHADOW_MOTION_Y)
                + gravity * PT_SHADOW_MAX_OFFSET;
        }
    }
    vec2 viewport_texel = vec2(1.0) / FinalViewportSize;
    float scale = sqrt((FinalViewportSize.x / 640.0)
        * (FinalViewportSize.y / 480.0));
    vec2 native_offset = -offset * scale * viewport_texel * OrigInputSize;
    shadow_origin = floor(native_offset);
    native_radius = PT_SHADOW_BLUR > 0.1
        ? PT_SHADOW_BLUR * scale * viewport_texel * OrigInputSize
        : vec2(0.0);
}

#elif defined(FRAGMENT)
uniform sampler2D OrigTexture;

// Shared nearest-filtered kernel for cached cells and samples outside the image.
float adaptiveShadowCaster(vec2 cell, vec2 size) {
    if (any(lessThan(cell, vec2(0.0))) || any(greaterThanEqual(cell, size)))
        return PT_SHADOW_EDGE_ENABLE > 0.5 ? 1.0 : 0.0;
    vec3 color = fetchTexel(OrigTexture, cell, OrigTextureSize).rgb;
    float brightness = PT_BRIGHTNESS_MODE < 0.5
        ? (color.r + color.g + color.b) / 3.0
        : (0.2126 * color.r) + (0.7152 * color.g) + (0.0722 * color.b);
    return 1.0 - brightness;
}

// Integer tap positions keep very narrow phase intervals stable at large sizes.
float shadowPhase(vec2 cell, vec2 phase, vec2 size) {
    vec2 whole = floor(native_radius);
    vec2 lower_first = vec2(lessThanEqual(fract(native_radius), vec2(0.5)));
    vec2 lower_cross = vec2(greaterThanEqual(phase, vec2(2.0)))
        + vec2(equal(phase, vec2(1.0))) * lower_first;
    vec2 upper_cross = vec2(greaterThanEqual(phase, vec2(2.0)))
        + vec2(equal(phase, vec2(1.0))) * (vec2(1.0) - lower_first);
    vec2 low = cell - whole - vec2(1.0) + lower_cross;
    vec2 high = cell + whole + upper_cross;
    // Fast blur: 5-tap cross, Gaussian weights center=4, cardinal=2 (total 12).
    float value = adaptiveShadowCaster(cell, size) * 4.0;
    value += adaptiveShadowCaster(vec2(low.x, cell.y), size) * 2.0;
    value += adaptiveShadowCaster(vec2(high.x, cell.y), size) * 2.0;
    value += adaptiveShadowCaster(vec2(cell.x, low.y), size) * 2.0;
    value += adaptiveShadowCaster(vec2(cell.x, high.y), size) * 2.0;
    if (PT_SHADOW_FAST_BLUR < 0.5) return value / 12.0;
    // Smooth blur: full 3x3 grid, center=4, edge=2, corner=1 (total 16).
    value += adaptiveShadowCaster(low, size);
    value += adaptiveShadowCaster(vec2(high.x, low.y), size);
    value += adaptiveShadowCaster(vec2(low.x, high.y), size);
    value += adaptiveShadowCaster(high, size);
    return value / 16.0;
}

void main() {
    vec2 output_cell = outputPixel();
    vec2 size = OrigInputSize;
    // Three cache texels per source cell; the +0.5 keeps the division exact.
    float window_x = floor((output_cell.x + 0.5) / 3.0);
    float phase = output_cell.x - 3.0 * window_x;
    vec2 window_cell = vec2(window_x, output_cell.y);
    if (any(greaterThan(window_cell, size))) discard;
    vec2 cell = floor(shadow_origin + vec2(0.5)) + window_cell;
    vec2 radius = native_radius;
    if (PT_SHADOW_BLUR <= 0.1) {
        float value = adaptiveShadowCaster(cell, size);
        FragColor = vec4(value, value, value, 1.0);
        return;
    }
    if (all(lessThan(radius, vec2(0.499)))) {
        // Small kernels need only the current cell and its immediate neighbors.
        float side = phase - 1.0;
        float middle = adaptiveShadowCaster(cell, size);
        float up = adaptiveShadowCaster(cell + vec2(0.0, -1.0), size);
        float down = adaptiveShadowCaster(cell + vec2(0.0, 1.0), size);
        float other = adaptiveShadowCaster(cell + vec2(side, 0.0), size);
        if (PT_SHADOW_FAST_BLUR < 0.5) {
            float horizontal = 6.0 * middle + 2.0 * other;
            FragColor = vec4((horizontal + 2.0 * up + 2.0 * middle) / 12.0,
                             (horizontal + 4.0 * middle) / 12.0,
                             (horizontal + 2.0 * middle + 2.0 * down) / 12.0, 1.0);
        } else {
            float hmiddle = 3.0 * middle + other;
            float hup = 3.0 * up + adaptiveShadowCaster(cell + vec2(side, -1.0), size);
            float hdown = 3.0 * down + adaptiveShadowCaster(cell + vec2(side, 1.0), size);
            FragColor = vec4((hup + 3.0 * hmiddle) / 16.0, hmiddle / 4.0,
                             (3.0 * hmiddle + hdown) / 16.0, 1.0);
        }
        return;
    }
    FragColor = vec4(shadowPhase(cell, vec2(phase, 0.0), size),
                     shadowPhase(cell, vec2(phase, 1.0), size),
                     shadowPhase(cell, vec2(phase, 2.0), size), 1.0);
}
#endif
