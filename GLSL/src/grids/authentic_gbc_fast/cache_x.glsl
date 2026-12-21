// Authentic GBC – X Coverage Cache
// Adapted from authentic_gbc/authentic_gbc_fast.slang by fishku.
// Cache one-dimensional grid overlap at the final viewport's pixel spacing.
// GLSL port of cache_x.slang. The preset gives this pass a floating-point
// buffer and the alias PTGridXCache.

#include "parameters.inc"
#define PT_GRID_AXIS_ONLY
#include "../../core/common.inc"
// @PARAMETERS

#include "grid.inc"

#if defined(VERTEX)
void main() { gl_Position = MVPMatrix * VertexCoord; vTexCoord = outputCoord(); prepareLCD(); }
#elif defined(FRAGMENT)
void main() {
    vec2 frag = outputPixel() + vec2(0.5);
    float coordinate = frag.x * OrigInputSize.x / FinalViewportSize.x;
    float part = fract(coordinate);
    float neighbor = step(0.5, part) * 2.0 - 1.0;
    vec3 first0, second0, first1, second1;
    horizontal_coverage(-part * lcd_scale.x, lcd_scale, first0, second0);
    horizontal_coverage((neighbor - part) * lcd_scale.x, lcd_scale, first1, second1);
    float stripe = floor(frag.y);
    vec3 value;
    if (stripe == 0.0) value = first0;
    else if (stripe == 1.0) value = second0;
    else if (stripe == 2.0) value = first1;
    else if (stripe == 3.0) value = second1;
    else if (stripe == 4.0) value = first0 + first1;
    else value = second0 + second1;
    // Cache the sampling decisions alongside their weights. At half-cell
    // boundaries, different render targets can round coordinates differently.
    float metadata = stripe == 0.0 ? floor(coordinate) :
                     stripe == 1.0 ? neighbor : 4.0 * lcd_coord.z * lcd_coord.z;
    FragColor = vec4(value, metadata);
}
#endif
