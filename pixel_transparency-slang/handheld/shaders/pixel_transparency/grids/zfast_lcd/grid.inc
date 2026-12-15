// zfast LCD – Grid
// Adapted from handheld/shaders/zfast_lcd.slang (zfast_lcd_standard).
// Copyright (C) 2017 Greg Hogan (SoltanGris42)
//
// This program is free software; you can redistribute it and/or modify it
// under the terms of the GNU General Public License as published by the Free
// Software Foundation; either version 2 of the License, or (at your option)
// any later version.
//
// The files in this folder are under the same license.

#pragma stage vertex
void prepareLCD() {
}
#pragma stage fragment

// The same operator runs either on native colour or the full-resolution effects.
vec3 applyGrid(vec3 color, vec2 uv, vec2 outputSize) {
    vec2 coordinate = uv * global.OriginalSize.xy;
    vec2 distance = abs(floor(coordinate) + vec2(0.5) - coordinate);
    float d2 = max(distance.x, distance.y);
    d2 *= d2;
    float d4 = d2 * d2;
    float d6 = d4 * d2;
    float lineWeight = global.BORDERMULT * (d4 - 2.7 * d6);
    color = (color - vec3(global.PT_GRID_BRIGHTNESS)) * (1.0 - lineWeight)
          + vec3(global.PT_GRID_BRIGHTNESS);
    if (global.GBAGAMMA > 0.5) color *= 0.6 + 0.4 * color;
    return color;
}
