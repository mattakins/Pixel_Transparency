<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="Logos/Pixel%20Transparency%20Logo%20-%20White.png">
    <source media="(prefers-color-scheme: light)" srcset="Logos/Pixel%20Transparency%20Logo%20-%20Black.png">
    <img src="Logos/Pixel%20Transparency%20Logo%20-%20Grey.png" alt="Pixel Transparency" width="200">
  </picture>
</p>

# Pixel Transparency Shader
_v3.1 by mattakins · Copyright (C) 2025–2026 Matt Akins._

[![Pokémon Polished Crystal · Pokédex, unshaded on the left and Sunlight Shimmer with LCD1x on the right](Screenshots/3.1/Polished-Crystal-Pokedex-LCD1x.png)](Screenshots/3.1/Polished-Crystal-Pokedex-LCD1x.png)

Both sides use accurate GBC color correction. The unshaded left side is brightness-matched to the untouched Sunlight Shimmer + LCD1x capture on the right.

Pixel Transparency recreates the reflective look of a Game Boy Color LCD. Bright pixels reveal a textured backing, with adjustable tint, transparency, and pixel shadows.

**Sunlight Shimmer** adds moving glare and rainbow shimmer. Motion follows device tilt when supported by the device and RetroArch build; lighting and shadows also have manual controls.

<a href='https://ko-fi.com/W7W51SGAZ2' target='_blank'><img height='36' style='border:0px;height:36px;' src='https://storage.ko-fi.com/cdn/kofi5.png?v=6' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>

## What’s new in v3.1

- Slang and GLSL now include the same 20 presets.
- AGS001 and Dot bring both effects to eight grid styles.
- Each effect has its own preset folder and an Accurate shortcut.
- Grid code and assets live in separate folders alongside the shared core.
- LCD grids are integrated into the shader pipeline.
- Shared cache passes handle shadows, film noise, and lighting.

## Install and load in RetroArch

1. Choose a folder for your video driver. Use [Slang](Slang/) for Vulkan or [GLSL](GLSL/) for OpenGL (`gl`).
2. Copy the whole folder into RetroArch’s shaders directory. Keep its contents together.
3. Load a game and open **Quick Menu → Shaders → Load Preset**.
4. Choose **Pixel Transparency** for transparency and shadows or **Sunlight Shimmer** for added glare and rainbow shimmer. Use `.slangp` for Slang or `.glslp` for GLSL.
5. Enable color correction and interframe blending in the core options where available.

Both presets use Authentic GBC Fast. Load them directly. If you previously saved a preset that references the old `handheld/` or `presets/` paths or `pixel_transparency.glslp`, load the new preset and save it again.

## Choose a grid

Open the **Pixel Transparency** or **Sunlight Shimmer** folder inside your chosen format to select a grid.

Both folders include AGS001, Authentic GBC Fast, Dot, LCD Grid v2, LCD1x, LCD3x, Simpletex LCD and ZFast LCD.

Under **Shader Parameters → Grid**, choose how the grid combines with the effects.

- **Soft (0)** applies transparency and lighting over the grid. This is the default.
- **Accurate (1)** applies the grid after the screen effects.

Each folder also includes an **Accurate** shortcut for Authentic GBC Fast in Accurate mode.

## How the shader is organized

- [Slang shaders](Slang/shaders/) and [GLSL source](GLSL/src/) both use `core/` for shared code and `grids/` for individual grids.
- Each grid folder contains its controls, passes, source notices and any extra assets, such as Simpletex LCD’s paper texture.
- RetroArch loads the generated files in [GLSL/shaders/](GLSL/shaders/). Edit [GLSL/src/](GLSL/src/) and run `python3 GLSL/build.py` from the repository root to rebuild them.

To add a grid, copy a similar grid folder, adapt its code and controls, then add a preset to each effect folder. Keep the source attribution and license notices with the grid.

To remove a grid, delete its folder and both matching presets. For GLSL, remove the grid from both `src/grids/` and `shaders/grids/`. If you remove Authentic GBC Fast, also update or remove the two top-level presets and both Accurate shortcuts.

[![Pokémon Polished Crystal · Trainer card, unshaded on the left and Sunlight Shimmer with LCD1x on the right](Screenshots/3.1/Polished-Crystal-Trainer-Card-LCD1x.png)](Screenshots/3.1/Polished-Crystal-Trainer-Card-LCD1x.png)

[![Link’s Awakening DX · Title screen, unshaded on the left and Sunlight Shimmer with LCD1x on the right](Screenshots/3.1/Links-Awakening-DX-Title-LCD1x.png)](Screenshots/3.1/Links-Awakening-DX-Title-LCD1x.png)

[![Link’s Awakening DX · Village, unshaded on the left and Sunlight Shimmer with LCD1x on the right](Screenshots/3.1/Links-Awakening-DX-Village-LCD1x.png)](Screenshots/3.1/Links-Awakening-DX-Village-LCD1x.png)

[![Mario Tennis, unshaded on the left and Sunlight Shimmer with LCD1x on the right](Screenshots/3.1/Mario-Tennis-LCD1x.png)](Screenshots/3.1/Mario-Tennis-LCD1x.png)

## License

My original shader code is [MIT licensed](LICENSE). Third-party grid code retains its original terms.

| Grid folder | Adapted from | License |
|---|---|---|
| `ags001` | mGBA AGS-001 and AGS-001 Light by endrift | MPL-2.0 |
| `authentic_gbc_fast` | Authentic GBC by fishku | Public domain (CC0) |
| `dot` | Dot by Themaister | Public domain |
| `lcd3x` | lcd3x by Gigaherz | Public domain |
| `lcd1x` | lcd1x by jdgleaver, based on lcd3x | GPL-2.0-or-later |
| `zfast_lcd` | zfast_lcd by Greg Hogan (SoltanGris42) | GPL-2.0-or-later |
| `simpletex_lcd` | simpletex_lcd by jdgleaver, using zfast_lcd's line weighting | GPL-2.0-or-later |
| `lcd-grid-v2` | lcd-grid-v2 by cgwg | None stated upstream |
