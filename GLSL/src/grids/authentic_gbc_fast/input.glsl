// Authentic GBC – Grid Input Pass
// Authentic's integrated controls in a separate LCD pass.
// GLSL port of input.slang. The preset gives this pass the alias LCDInput.

#include "parameters.inc"
#include "../../core/common.inc"
// @PARAMETERS

#if defined(FRAGMENT)
uniform sampler2D PTLinearColourTexture;
uniform vec2 PTLinearColourTextureSize;
uniform vec2 PTLinearColourInputSize;
uniform sampler2D PTGridXCacheTexture;
uniform vec2 PTGridXCacheTextureSize;
// PTGridYCache is the previous pass, so it is read as Source.
uniform sampler2D Texture;
#define PTGridYCacheTexture Texture
#define PTGridYCacheTextureSize TextureSize
#endif

#include "grid.inc"

#if defined(VERTEX)
void main() { gl_Position = MVPMatrix * VertexCoord; prepareLCD(); }
#elif defined(FRAGMENT)
void main() { FragColor = sampleLCD(); }
#endif
