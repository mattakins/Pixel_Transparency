// Authentic GBC – Linear Colour Pass
// From authentic_gbc/to_lin_fast.slang by fishku, Copyright (C) 2024-2025,
// public domain (CC0). Squares the colour; the preset stores it in an sRGB buffer.

#include "../../core/common.inc"
// @PARAMETERS

#if defined(VERTEX)
void main() {
    gl_Position = MVPMatrix * VertexCoord;
    vTexCoord = TexCoord.xy;
}
#elif defined(FRAGMENT)
uniform sampler2D Texture;
void main() {
    vec3 s = COMPAT_TEXTURE(Texture, vTexCoord).rgb;
    FragColor = vec4(s * s, 1.0);
}
#endif
