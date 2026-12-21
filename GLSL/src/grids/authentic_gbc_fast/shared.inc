// Authentic GBC – Shared Vertex Setup
// From authentic_gbc/shared.inc by fishku, Copyright (C) 2024-2025, public domain (CC0).
// This is the bulk of the shared vertex shader.

// rot_corr = (1, 0, -1, 0) indexed by a whole number 0 to 3.
float rot_corr(float index) {
    return index < 0.5 ? 1.0 : (index < 1.5 ? 0.0 : (index < 2.5 ? -1.0 : 0.0));
}

void calculate_lcd_params(vec2 source_size, vec2 output_size, float rotation, float use_subpx,
                          float subpx_orientation, float brightness_boost, vec2 tex_coord,
                          inout vec4 lcd_subpx_rect1, inout vec4 lcd_subpx_rect2,
                          inout vec2 subpx_offset_in_px, inout vec2 tx_coord, inout vec2 tx_to_px,
                          inout vec2 tx_orig_offs) {
    subpx_offset_in_px = use_subpx / 3.0 *
                         vec2(rot_corr(mod(rotation + subpx_orientation, 4.0)),
                              rot_corr(mod(rotation + subpx_orientation + 3.0, 4.0)));
    tx_coord = tex_coord * source_size;
    tx_to_px = output_size / source_size;
    // As determined by counting pixels on a photo.
    const vec2 subpx_ratio = vec2(0.296, 0.910);
    const vec2 notch_ratio = vec2(0.115, 0.166);
    // Scale the subpixel and notch sizes with the brightness parameter.
    // The maximally bright numbers are chosen manually.
    vec2 lcd_subpx_size_in_px = tx_to_px * mix(subpx_ratio, vec2(0.75, 0.93), brightness_boost);
    vec2 notch_size_in_px = tx_to_px * mix(notch_ratio, vec2(0.29, 0.17), brightness_boost);
    lcd_subpx_rect1 = vec4(vec2(0.0), lcd_subpx_size_in_px - vec2(0.0, notch_size_in_px.y));
    lcd_subpx_rect2 =
        vec4(notch_size_in_px.x, lcd_subpx_size_in_px.y - notch_size_in_px.y, lcd_subpx_size_in_px);
    tx_orig_offs = (tx_to_px - lcd_subpx_size_in_px) * 0.5;
}
