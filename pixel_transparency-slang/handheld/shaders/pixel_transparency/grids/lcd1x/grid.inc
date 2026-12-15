// LCD1x – Grid
// Adapted from handheld/shaders/lcd1x.slang, a slightly tweaked version of
// lcd3x. Original code written by Gigaherz and released into the public
// domain. Edited by jdgleaver.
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
    vec2 angle = 2.0 * 3.141592654 * (uv * global.OriginalSize.xy - 0.25);
    float y = (global.BRIGHTEN_SCANLINES + sin(angle.y)) / (global.BRIGHTEN_SCANLINES + 1.0);
    vec3 x = vec3((global.BRIGHTEN_LCD + sin(angle.x)) / (global.BRIGHTEN_LCD + 1.0));
    return y * x * (color - vec3(global.PT_GRID_BRIGHTNESS))
         + vec3(global.PT_GRID_BRIGHTNESS);
}
