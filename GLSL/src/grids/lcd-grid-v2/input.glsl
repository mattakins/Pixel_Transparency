// LCD Grid v2 – Grid Input Pass

#define PT_GRID_CUSTOM_INPUT
#include "parameters.inc"
#include "../../core/pt-grid-input.inc"
#include "grid.inc"
#include "../../core/pt-grid-input-main.inc"
#if defined(FRAGMENT)
void main() {
    vec4 left, right, vertical;
    gridWeights(vTexCoord, left, right, vertical);
    vec2 origin = vec2(left.a, vertical.z);
    vec3 tl = gridLinear(originalAt(origin));
    vec3 br = gridLinear(originalAt(origin + vec2(1.0, 1.0)));
    vec3 bl = gridLinear(originalAt(origin + vec2(0.0, 1.0)));
    vec3 tr = gridLinear(originalAt(origin + vec2(1.0, 0.0)));
    vec3 color = tl * left.rgb * vertical.x + br * right.rgb * vertical.y
               + bl * left.rgb * vertical.y + tr * right.rgb * vertical.x;
    if (PT_GRID > 0.5) {
        // Accurate keeps the neighbouring-pixel colour mix; the final pass applies coverage.
        vec3 coverage = (left.rgb + right.rgb) * (vertical.x + vertical.y);
        vec3 mixed = mix(tl, color / max(coverage, vec3(1e-4)), step(vec3(1e-4), coverage));
        FragColor = vec4(gridDisplay(mixed), 1.0);
        return;
    }
    FragColor = vec4(gridEncodeLines(color, left, right, vertical), 0.0);
}
#endif
