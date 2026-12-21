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
                          |_|        FINAL COMPOSITOR MAIN  |___/
    v3.1 by mattakins
    Copyright (C) 2025-2026 Matt Akins.
    License: MIT

    Final-pass entry logic, included after the grid's own code. Combines
    transparency, optional sunlight, Accurate placement and final dither.

    Define PT_GRID_OPAQUE for opaque output in Accurate mode.

    Grids without PT_CUSTOM_LCD supply their own finishGrid().

*/

#if defined(FRAGMENT)
#ifdef PT_CUSTOM_LCD
vec4 finishGrid(vec4 color) {
    if (PT_GRID > 0.5) {
        // Gamma-based grids require nonnegative display colour.
        color.rgb = applyGrid(max(color.rgb, vec3(0.0)), vTexCoord, OutputSize);
#ifdef PT_GRID_OPAQUE
        color.a = 1.0;
#endif
    }
    return color;
}
#endif

#ifdef PT_LIGHT_FIELD
#include "sunlight_shimmer.inc"
#endif

vec4 sampleLCD() {
    return COMPAT_TEXTURE(LCDInputTexture, vTexCoord * LCDInputInputSize / LCDInputTextureSize);
}

void main() {
    vec3 original_pixel;
    float original_brightness;
    bool effects_enabled = renderPixelTransparency(original_pixel, original_brightness);
#ifdef PT_LIGHT_FIELD
    // Sunlight places the grid between the rainbow and the front-surface glare.
    pt_color = applyCachedSunlight(pt_color, original_pixel, original_brightness, effects_enabled);
#else
    pt_color = finishGrid(pt_color);
#endif
    // Dither whenever Pixel Transparency runs, including with Sunlight off; nothing when it is disabled.
#ifdef PT_LIGHT_FIELD
    if (effects_enabled)
#else
    if (effects_enabled && PT_DEFER_DITHER < 0.5)
#endif
        pt_color.rgb += (hash(outputPixel() + vec2(0.5)) - 0.5) / 255.0;
    FragColor = pt_color;
}
#endif
