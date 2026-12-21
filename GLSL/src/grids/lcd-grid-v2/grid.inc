// LCD Grid v2 – Grid
// Adapted from LCD Grid v2 by cgwg.

COMPAT_VARYING vec3 grid_red;
COMPAT_VARYING vec3 grid_green;
COMPAT_VARYING vec3 grid_blue;
COMPAT_VARYING float grid_line_linear;

#if defined(VERTEX)
void prepareLCD() {
    grid_red = pow(vec3(RSUBPIX_R, RSUBPIX_G, RSUBPIX_B), vec3(2.2));
    grid_green = pow(vec3(GSUBPIX_R, GSUBPIX_G, GSUBPIX_B), vec3(2.2));
    grid_blue = pow(vec3(BSUBPIX_R, BSUBPIX_G, BSUBPIX_B), vec3(2.2));
    grid_line_linear = pow(PT_GRID_BRIGHTNESS, 2.2);
}
#endif

#if defined(FRAGMENT)
uniform sampler2D PTIntegratedXTexture;
uniform vec2 PTIntegratedXTextureSize;
uniform vec2 PTIntegratedXInputSize;
uniform sampler2D PTIntegratedYTexture;
uniform vec2 PTIntegratedYTextureSize;
uniform vec2 PTIntegratedYInputSize;

vec3 gridLinear(vec3 color) {
    return pow(gain * color + vec3(blacklevel), vec3(gamma)) + vec3(ambient);
}

// Inverse of gridLinear.
vec3 gridDisplay(vec3 color) {
    vec3 encoded = pow(max(color - vec3(ambient), vec3(0.0)), vec3(1.0 / gamma));
    return (encoded - vec3(blacklevel)) / gain;
}

vec3 gridEncode(vec3 color) {
    return pow(mat3(grid_red, grid_green, grid_blue) * color, vec3(1.0 / 2.2));
}

// Fill only the uncovered subpixel area; retain the original dark-line path.
vec3 gridEncodeLines(vec3 color, vec4 left, vec4 right, vec4 vertical) {
    if (PT_GRID_BRIGHTNESS > 0.0) {
        vec3 coverage = (left.rgb + right.rgb) * (vertical.x + vertical.y);
        vec3 gaps = clamp(vec3(1.0) - coverage, 0.0, 1.0);
        vec3 linear = mat3(grid_red, grid_green, grid_blue) * color;
        return pow(linear + grid_line_linear * gaps, vec3(1.0 / 2.2));
    }
    return gridEncode(color);
}

void gridWeights(vec2 uv, out vec4 left, out vec4 right, out vec4 vertical) {
    vec2 extent = vec2(PTIntegratedXInputSize.x, PTIntegratedYInputSize.y);
    vec2 pixel = clamp(floor(uv * extent), vec2(0.0), extent - vec2(1.0));
    left = fetchTexel(PTIntegratedXTexture, vec2(pixel.x, 0.0), PTIntegratedXTextureSize);
    right = fetchTexel(PTIntegratedXTexture, vec2(pixel.x, 1.0), PTIntegratedXTextureSize);
    vertical = fetchTexel(PTIntegratedYTexture, vec2(0.0, pixel.y), PTIntegratedYTextureSize);
}

// The same operator runs either on native colour or the full-resolution effects.
vec3 applyGrid(vec3 color, vec2 uv, vec2 outputSize) {
    vec4 left, right, vertical;
    gridWeights(uv, left, right, vertical);
    vec3 linearColor = gridLinear(color);
    // Preserve the source shader's summation order, including non-diagonal matrices.
    vec3 weighted = linearColor * left.rgb * vertical.x + linearColor * right.rgb * vertical.y
                  + linearColor * left.rgb * vertical.y + linearColor * right.rgb * vertical.x;
    return gridEncodeLines(weighted, left, right, vertical);
}
#endif
