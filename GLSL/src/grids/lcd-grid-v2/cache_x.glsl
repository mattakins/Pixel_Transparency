// LCD Grid v2 – X Integral Cache
// Adapted from lcd-cgwg/lcd-grid-v2.slang.
// GLSL port of cache_x.slang. The preset gives this pass a floating-point
// buffer and the alias PTIntegratedX.

#include "parameters.inc"
#include "../../core/common.inc"
// @PARAMETERS

#if defined(VERTEX)
void main() { gl_Position = MVPMatrix * VertexCoord; vTexCoord = outputCoord(); }
#elif defined(FRAGMENT)
#include "integral.inc"

void main() {
    vec2 frag = outputPixel() + vec2(0.5);
    vec2 viewport_texel = vec2(1.0) / FinalViewportSize;
    vec2 original_texel = vec2(1.0) / OrigInputSize;
    float coordinate = frag.x / FinalViewportSize.x / original_texel.x - 0.4999;
    float origin = floor(coordinate);
    float phase = (coordinate - origin) * 3.0;
    float width = viewport_texel.x / original_texel.x * 3.0;
    if (floor(frag.y) == 1.0) phase -= 3.0;
    vec3 weights = vec3(intsmear_x(phase + 1.0, width, 1.5),
                        intsmear_x(phase, width, 1.5),
                        intsmear_x(phase - 1.0, width, 1.5));
    if (BGR > 0.5) weights = weights.bgr;
    FragColor = vec4(weights, origin);
}
#endif
