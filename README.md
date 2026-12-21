<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="Logos/Pixel%20Transparency%20Logo%20-%20White.png">
    <source media="(prefers-color-scheme: light)" srcset="Logos/Pixel%20Transparency%20Logo%20-%20Black.png">
    <img src="Logos/Pixel%20Transparency%20Logo%20-%20Grey.png" alt="Pixel Transparency" width="200">
  </picture>
</p>

# Pixel Transparency Shader
_v3.0 by mattakins · Copyright (C) 2025–2026 Matt Akins._

<img width="2240" height="1008" alt="image (28)" src="https://github.com/user-attachments/assets/226d963a-0a63-4959-a64f-4f16d45d55f4" />

Pixel Transparency recreates the reflective look of a Game Boy Color LCD. Bright pixels reveal a textured backing, with adjustable tint, transparency, and pixel shadows.

**Sunlight Shimmer** adds moving glare and rainbow shimmer. Motion follows device tilt when supported by the device and RetroArch build; lighting and shadows also have manual controls.

<a href='https://ko-fi.com/W7W51SGAZ2' target='_blank'><img height='36' style='border:0px;height:36px;' src='https://storage.ko-fi.com/cdn/kofi5.png?v=6' border='0' alt='Buy Me a Coffee at ko-fi.com' /></a>

## What’s new in v3.0

- LCD grids are integrated into the shader pipeline.
- Pixel Transparency and Sunlight Shimmer each include eight grid styles.
- Soft and Accurate modes control how the grid combines with the screen effects.
- Shared cache passes handle shadows, film noise, and lighting.

## Install and load in RetroArch

1. Copy the entire [`Slang/`](Slang/) folder into RetroArch’s shaders directory. You can rename the folder to `Pixel Transparency`. Keep the files inside it together.
2. Load a game with a Slang-compatible video driver.
3. Open **Quick Menu → Shaders → Load Preset** and browse to the copied folder.
4. Choose [Pixel Transparency](Slang/Pixel%20Transparency.slangp) for transparency and shadows or [Sunlight Shimmer](Slang/Sunlight%20Shimmer.slangp) for added glare and rainbow shimmer.
5. Enable color correction and interframe blending in the core options where available.

Both presets use Authentic GBC Fast. Load them directly. If you previously saved a preset that references the old `handheld/` or `presets/` paths, load the new preset and save it again.

## Choose a grid

Open [Pixel Transparency/](Slang/Pixel%20Transparency/) or [Sunlight Shimmer/](Slang/Sunlight%20Shimmer/) to choose a grid for that effect.

Both folders include AGS001, Authentic GBC Fast, Dot, LCD Grid v2, LCD1x, LCD3x, Simpletex LCD and ZFast LCD.

Under **Shader Parameters → Grid**, choose how the grid combines with the effects.

- **Soft (0)** applies transparency and lighting over the grid. This is the default.
- **Accurate (1)** applies the grid after the screen effects.

Each folder also includes an `Accurate.slangp` shortcut for Authentic GBC Fast in Accurate mode.

## How the shader is organized

- [`Slang/shaders/core/`](Slang/shaders/core/) holds the shared parameters, cache passes and compositing code for both effects.
- [`Slang/shaders/grids/`](Slang/shaders/grids/) holds one folder per grid. Each folder includes its controls, passes, source notices and any extra dependencies, such as Simpletex LCD’s paper texture.

To add a grid, copy a similar grid folder, adapt its code and controls, then add a preset to each effect folder. Keep the source attribution and license notices with the grid.

To remove a grid, delete its folder and both matching presets. If you remove Authentic GBC Fast, also update or remove the two top-level presets and both Accurate shortcuts.

## Other downloads

The [`pixel_transparency-glsl/`](pixel_transparency-glsl/) folder contains the older GLSL release. It has not been updated to the v3.0 pipeline.

![Pixel Transparency with LCD1x](Screenshots/lcd1x%20-%202.png)

## License

Matt Akins’s original shader code is [MIT licensed](LICENSE). Third-party grid code retains its original terms.

| Grid folder | Adapted from | License |
|---|---|---|
| `ags001` | mGBA AGS-001 and AGS-001 Light by endrift | MPL-2.0 |
| `authentic_gbc_fast` | Authentic GBC by fishku | Public domain (CC0) |
| `dot` | Dot by Themaister | Public domain per the GLSL and Cg versions |
| `lcd3x` | lcd3x by Gigaherz | Public domain |
| `lcd1x` | lcd1x by jdgleaver, based on lcd3x | GPL-2.0-or-later |
| `zfast_lcd` | zfast_lcd by Greg Hogan (SoltanGris42) | GPL-2.0-or-later |
| `simpletex_lcd` | simpletex_lcd by jdgleaver, using zfast_lcd's line weighting | GPL-2.0-or-later |
| `lcd-grid-v2` | lcd-grid-v2 by cgwg | None stated upstream |
