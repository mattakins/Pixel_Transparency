// LCD Grid v2 – Y Integral Cache
// Adapted from lcd-cgwg/lcd-grid-v2.slang.
// GLSL port of cache_y.slang. The preset gives this pass a floating-point
// buffer and the alias PTIntegratedY.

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
    float coordinate = frag.y / FinalViewportSize.y / original_texel.y - 0.4999;
    float origin = floor(coordinate);
    float phase = coordinate - origin;
    float width = viewport_texel.y / original_texel.y;
    FragColor = vec4(intsmear_y(phase, width, 0.63),
                     intsmear_y(phase - 1.0, width, 0.63), origin, 0.0);
}
#endif
