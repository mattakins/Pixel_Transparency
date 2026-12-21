/*
  ____  _          _
 |  _ \(_)_  _____| |
 | |_) | \ \/ / _ \ |
 |  __/| |>  <  __/ |
 |_|___|_/_/\_\___|_|
 |_   _| __ __ _ _ __  ___ _ __   __ _ _ __ ___ _ __   ___ _   _
   | || '__/ _` | '_ \/ __| '_ \ / _` | '__/ _ \ '_ \ / __| | | |
   | || | | (_| | | | \__ \ |_) | (_| | | |  __/ | | | (__| |_| |
   |_||_|  \__,_|_| |_|___/ .__/ \__,_|_|  \___|_| |_|\___|\__, |
                          |_|             FILM NOISE CACHE  |___/
    v3.1 by mattakins
    Copyright (C) 2025-2026 Matt Akins.
    License: MIT

    Caches four procedural noise corners per lattice cell for the sunlight field.
    Sunlight Shimmer only; the preset uses a 128 x 128 floating-point texture
    with the alias FilmNoiseCache. GLSL port of pt-2-film-noise-cache.slang.

*/

#include "common.inc"
// @PARAMETERS

#if defined(VERTEX)
void main() {
    gl_Position = MVPMatrix * VertexCoord;
    vTexCoord = outputCoord();
}

#elif defined(FRAGMENT)
// Match the procedural field used by the original Sunlight Shimmer path and
// the final pass's out-of-range fallback.
float hash(vec2 p) {
    vec3 p3 = fract(vec3(p.xyx) * 0.1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

void main() {
    // The absolute 128x128 target maps one fragment to one noise lattice cell.
    vec2 cell = outputPixel();
    // Store bilinear corners as R=(0,0), G=(1,0), B=(0,1), A=(1,1).
    FragColor = vec4(hash(cell), hash(cell + vec2(1.0, 0.0)),
                     hash(cell + vec2(0.0, 1.0)), hash(cell + vec2(1.0, 1.0)));
}
#endif
