// LCD3x – Grid
// Adapted from LCD3x by Gigaherz.
// License: Public domain.
//
// The files in this folder are under the same license.

#if defined(VERTEX)
void prepareLCD() {
}
#endif

#if defined(FRAGMENT)

// The same operator runs either on native colour or the full-resolution effects.
vec3 applyGrid(vec3 color, vec2 uv, vec2 outputSize) {
    vec2 angle = uv * (vec2(3.141592654) * vec2(2.0) * OrigInputSize);
    const vec3 offsets = vec3(3.141592654) * vec3(0.5, 0.5 - 2.0 / 3.0, 0.5 - 4.0 / 3.0);
    float y = (brighten_scanlines + sin(angle.y)) / (brighten_scanlines + 1.0);
    vec3 x = (brighten_lcd + sin(angle.x + offsets)) / (brighten_lcd + 1.0);
    return y * x * (color - vec3(PT_GRID_BRIGHTNESS))
         + vec3(PT_GRID_BRIGHTNESS);
}
#endif
