// Dot – Grid
// Adapted from Dot by Themaister.
// License: Public domain.
//
// The files in this folder are under the same license.

#if defined(VERTEX)
void prepareLCD() {
}
#endif

#if defined(FRAGMENT)

#ifdef PT_GRID_INPUT
uniform sampler2D OrigTexture;
#endif
vec3 gridSource(vec2 uv) {
    return fetchTexelBorder(OrigTexture, floor(uv * OrigInputSize), OrigInputSize, OrigTextureSize).rgb;
}

vec3 dotLookup(vec2 pixel, vec2 offset, vec3 color) {
    vec2 delta = fract(pixel) - (offset + vec2(0.5, 0.5));
    float bright = dot(color, vec3(0.30, 0.59, 0.11));
    float bloom = mix(1.0 + shine, 1.0 - shine, bright);
    return color * exp(-gamma * sqrt(dot(delta, delta)) * bloom);
}
// Each native pixel glows into its 3x3 neighbourhood. From source it reads
// the neighbours (offset by Dot soft); otherwise all nine taps use one colour.
vec3 dotGrid(vec2 uv, vec3 color, bool fromSource) {
    vec2 pixel = uv * OrigInputSize;
    vec3 mid = vec3(0.0);
    vec3 sum = vec3(0.0);
    for (int y = -1; y <= 1; y++) {
        for (int x = -1; x <= 1; x++) {
            vec2 offset = vec2(x, y);
            // Sample the texel centre so the tap always matches fract(pixel) at texel edges.
            vec2 cell = floor(pixel + offset * soft) + vec2(0.5);
            vec3 tap = fromSource ? gridSource(cell * (vec2(1.0) / OrigInputSize)) : color;
            vec3 glow = dotLookup(pixel, offset, tap);
            if (x == 0 && y == 0) mid = glow;
            sum += glow;
        }
    }
    return mix(1.2 * mid, sum, blend);
}

// Soft placement: rebuild the original shader from native pixels.
vec3 gridImage(vec2 uv) {
    return dotGrid(uv, vec3(0.0), true);
}

// The same operator runs either on native colour or the full-resolution effects.
vec3 applyGrid(vec3 color, vec2 uv, vec2 outputSize) {
    return dotGrid(uv, color, false);
}
#endif
