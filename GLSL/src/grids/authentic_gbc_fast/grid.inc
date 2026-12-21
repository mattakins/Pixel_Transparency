// Authentic GBC Fast – Grid
// Adapted from Authentic GBC Fast by fishku.
// Copyright (C) 2024-2025 fishku.
// License: Public domain (CC0).
//
// The files in this folder are under the same license.

// Grid geometry and sampling coordinates shared by the separate stages.
#ifdef PT_GRID_AXIS_ONLY
COMPAT_VARYING vec4 lcd_subpx_rect1;
COMPAT_VARYING vec4 lcd_subpx_rect2;
COMPAT_VARYING vec4 lcd_geometry;
#endif
COMPAT_VARYING vec3 lcd_coord;
COMPAT_VARYING vec2 lcd_scale;

#if defined(VERTEX)
#include "shared.inc"

uniform int Rotation;

void prepareLCD() {
    vec2 subpx_offset, tx_coord, tx_to_px, tx_orig_offs;
    vec4 subpx_rect1, subpx_rect2;
    calculate_lcd_params(OrigInputSize, FinalViewportSize, float(Rotation),
                         AUTH_GBC_SUBPX, floor(AUTH_GBC_SUBPX_ORIENTATION),
                         AUTH_GBC_BRIG, outputCoord(), subpx_rect1, subpx_rect2,
                         subpx_offset, tx_coord, tx_to_px, tx_orig_offs);
    float eff_blur = 0.7 * AUTH_GBC_BLUR * min(tx_to_px.x, tx_to_px.y) * 0.5;
    float half_px = 0.5 * clamp(1.0 + eff_blur, 1.0, min(tx_to_px.x, tx_to_px.y));
#ifdef PT_GRID_AXIS_ONLY
    lcd_subpx_rect1 = subpx_rect1;
    lcd_subpx_rect2 = subpx_rect2;
    lcd_geometry = vec4(subpx_offset, tx_orig_offs);
#endif
    lcd_scale = tx_to_px;
    lcd_coord = vec3(tx_coord, half_px);
}
#endif

#if defined(FRAGMENT)
#ifdef PT_GRID_AXIS_ONLY
vec3 overlap(vec3 lo, vec3 hi, vec3 origin, float start, float end) {
    return max(min(hi, origin + end) - max(lo, origin + start), vec3(0.0));
}

void horizontal_coverage(float origin, vec2 tx_to_px, out vec3 first, out vec3 second) {
    vec3 offset = vec3(-lcd_geometry.x, 0.0, lcd_geometry.x);
    vec3 subpixel = vec3(origin) + vec3(lcd_geometry.z - tx_to_px.x / 3.0,
                                       lcd_geometry.z,
                                       lcd_geometry.z + tx_to_px.x / 3.0);
    first = overlap(offset - lcd_coord.z, offset + lcd_coord.z, subpixel,
                    lcd_subpx_rect1.x, lcd_subpx_rect1.z);
    second = overlap(offset - lcd_coord.z, offset + lcd_coord.z, subpixel,
                     lcd_subpx_rect2.x, lcd_subpx_rect2.z);
}

void vertical_coverage(float origin, out vec3 first, out vec3 second) {
    float subpixel = origin + lcd_geometry.w;
    if (lcd_geometry.y == 0.0) {
        first = vec3(max(min(lcd_coord.z, subpixel + lcd_subpx_rect1.w) -
                         max(-lcd_coord.z, subpixel + lcd_subpx_rect1.y), 0.0));
        second = vec3(max(min(lcd_coord.z, subpixel + lcd_subpx_rect2.w) -
                          max(-lcd_coord.z, subpixel + lcd_subpx_rect2.y), 0.0));
    } else {
        vec3 offset = vec3(-lcd_geometry.y, 0.0, lcd_geometry.y);
        first = overlap(offset - lcd_coord.z, offset + lcd_coord.z, vec3(subpixel),
                        lcd_subpx_rect1.y, lcd_subpx_rect1.w);
        second = overlap(offset - lcd_coord.z, offset + lcd_coord.z, vec3(subpixel),
                         lcd_subpx_rect2.y, lcd_subpx_rect2.w);
    }
}

#else
void lcdWeights(out vec2 cell, out vec2 offset, out vec3 w0, out vec3 w1,
                out vec3 w2, out vec3 w3, out float area) {
    vec2 pixel = floor(lcd_coord.xy * lcd_scale);
    vec4 xMeta0 = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 0.0), PTGridXCacheTextureSize);
    vec3 x0_first = xMeta0.rgb;
    vec4 xMeta1 = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 1.0), PTGridXCacheTextureSize);
    vec3 x0_second = xMeta1.rgb;
    vec3 x1_first = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 2.0), PTGridXCacheTextureSize).rgb;
    vec3 x1_second = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 3.0), PTGridXCacheTextureSize).rgb;
    vec4 yMeta0 = fetchTexel(PTGridYCacheTexture, vec2(0.0, pixel.y), PTGridYCacheTextureSize);
    vec3 y0_first = yMeta0.rgb;
    vec4 yMeta1 = fetchTexel(PTGridYCacheTexture, vec2(1.0, pixel.y), PTGridYCacheTextureSize);
    vec3 y0_second = yMeta1.rgb;
    vec3 y1_first = fetchTexel(PTGridYCacheTexture, vec2(2.0, pixel.y), PTGridYCacheTextureSize).rgb;
    vec3 y1_second = fetchTexel(PTGridYCacheTexture, vec2(3.0, pixel.y), PTGridYCacheTextureSize).rgb;
    cell = vec2(xMeta0.a, yMeta0.a);
    offset = vec2(xMeta1.a, yMeta1.a);
    w0 = x0_first * y0_first + x0_second * y0_second;
    w1 = x1_first * y0_first + x1_second * y0_second;
    w2 = x0_first * y1_first + x0_second * y1_second;
    w3 = x1_first * y1_first + x1_second * y1_second;
    area = 4.0 * lcd_coord.z * lcd_coord.z;
}

vec3 nativeSample(vec2 cell) {
    return fetchTexelBorder(PTLinearColourTexture, cell, PTLinearColourInputSize,
                            PTLinearColourTextureSize).rgb;
}

vec4 sampleLCD() {
    vec2 cell, offset;
    vec3 w0, w1, w2, w3;
    float area;
    lcdWeights(cell, offset, w0, w1, w2, w3, area);
    vec3 sample0 = nativeSample(cell);
    vec3 sample1 = nativeSample(cell + vec2(offset.x, 0.0));
    vec3 sample2 = nativeSample(cell + vec2(0.0, offset.y));
    vec3 sample3 = nativeSample(cell + offset);
    vec3 res = (w0 * sample0 + w1 * sample1 + w2 * sample2 + w3 * sample3) / area;
    bool above = PT_GRID > 0.5;
    // The framebuffer clips and rounds the result to 8 bits.
    if (!above && PT_GRID_STRENGTH == 1.0 &&
        PT_GRID_BRIGHTNESS == 0.0)
        return vec4(sqrt(res), 1.0);
    vec3 coverage = clamp((w0 + w1 + w2 + w3) / area, 0.0, 1.0);
    vec3 covered = vec3(greaterThan(coverage, vec3(0.000001)));
    vec3 native_color = sample0 * (vec3(1.0) - covered)
                      + res / max(coverage, vec3(0.000001)) * covered;
    // In Accurate placement the final pass applies the grid, so pass the native colour through.
    if (above)
        return vec4(sqrt(max(native_color, vec3(0.0))), 1.0);
    float strength = PT_GRID_STRENGTH;
    vec3 lcd_coverage = mix(vec3(1.0), coverage, strength);
    vec3 line = vec3(PT_GRID_BRIGHTNESS);
    vec3 lcd_line_color = line * line;
    vec3 colored = native_color * lcd_coverage + lcd_line_color * (vec3(1.0) - lcd_coverage);
    return vec4(sqrt(max(colored, vec3(0.0))), 1.0);
}
#endif
#endif
