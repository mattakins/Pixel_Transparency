// LCD1x – Grid
// Adapted from LCD1x by jdgleaver.
// Based on LCD3x by Gigaherz.
// License: GPL-2.0-or-later.
//
// The files in this folder are under the same license.

#if defined(VERTEX)
void prepareLCD() {
}
#endif

#if defined(FRAGMENT)

// The same operator runs either on native colour or the full-resolution effects.
vec3 applyGrid(vec3 color, vec2 uv, vec2 outputSize) {
    vec2 angle = 2.0 * 3.141592654 * (uv * OrigInputSize - 0.25);
    float y = (BRIGHTEN_SCANLINES + sin(angle.y)) / (BRIGHTEN_SCANLINES + 1.0);
    vec3 x = vec3((BRIGHTEN_LCD + sin(angle.x)) / (BRIGHTEN_LCD + 1.0));
    return y * x * (color - vec3(PT_GRID_BRIGHTNESS))
         + vec3(PT_GRID_BRIGHTNESS);
}
#endif
