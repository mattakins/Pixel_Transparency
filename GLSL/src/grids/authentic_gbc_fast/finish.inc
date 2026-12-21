#if defined(FRAGMENT)
// Authentic GBC by fishku, Copyright (C) 2024-2025, public domain (CC0).
// Coverage was rendered separately; only the layer blend runs here.
uniform sampler2D PTGridXCacheTexture;
uniform vec2 PTGridXCacheTextureSize;
uniform sampler2D PTGridYCacheTexture;
uniform vec2 PTGridYCacheTextureSize;

vec4 finishGrid(vec4 color) {
    if (PT_GRID > 0.5 &&
        (PT_HIDE_CONTENT < 0.5 || PT_ENABLE < 0.5)) {
        vec2 pixel = outputPixel();
        vec4 xFirst = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 4.0), PTGridXCacheTextureSize);
        vec3 xSecond = fetchTexel(PTGridXCacheTexture, vec2(pixel.x, 5.0), PTGridXCacheTextureSize).rgb;
        vec3 yFirst = fetchTexel(PTGridYCacheTexture, vec2(4.0, pixel.y), PTGridYCacheTextureSize).rgb;
        vec3 ySecond = fetchTexel(PTGridYCacheTexture, vec2(5.0, pixel.y), PTGridYCacheTextureSize).rgb;
        vec3 coverage = clamp((xFirst.rgb * yFirst + xSecond * ySecond) / xFirst.a, 0.0, 1.0);
        float strength = PT_GRID_STRENGTH;
        coverage = mix(vec3(1.0), coverage, strength);
        vec3 line = vec3(PT_GRID_BRIGHTNESS);
        vec3 linear = max(color.rgb, vec3(0.0));
        color.rgb = sqrt(linear * linear * coverage + line * line * (vec3(1.0) - coverage));
    }
    return color;
}
#endif
