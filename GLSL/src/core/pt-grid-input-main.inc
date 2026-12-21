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
                          |_|              GRID INPUT MAIN  |___/
    v3.1 by mattakins
    Copyright (C) 2025-2026 Matt Akins.
    License: MIT

    Input pass entry point, included after the grid's grid.inc.

    Options a grid's input.glsl can define before its includes:
      PT_GRID_SAMPLE_CENTER  Soft samples the game pixel center.
      PT_GRID_READS_SOURCE   Soft draws gridImage() from native pixels.
      PT_GRID_CUSTOM_INPUT   The grid supplies its own main().

*/

#if defined(FRAGMENT)
#ifndef PT_GRID_READS_SOURCE
uniform sampler2D OrigTexture;
#endif

vec3 originalAt(vec2 cell) {
    return fetchTexelBorder(OrigTexture, cell, OrigInputSize, OrigTextureSize).rgb;
}

#ifndef PT_GRID_CUSTOM_INPUT
void main() {
    if (PT_GRID > 0.5) {
        FragColor = vec4(originalAt(floor(vTexCoord * OrigInputSize)), 1.0);
        return;
    }
#ifdef PT_GRID_READS_SOURCE
    FragColor = vec4(gridImage(vTexCoord), 1.0);
#else
#ifdef PT_GRID_SAMPLE_CENTER
    vec3 source = originalAt(floor(vTexCoord * OrigInputSize));
#else
    vec3 source = COMPAT_TEXTURE(OrigTexture, vTexCoord * OrigInputSize / OrigTextureSize).rgb;
#endif
    FragColor = vec4(applyGrid(source, vTexCoord, OutputSize), 1.0);
#endif
}
#endif
#endif
