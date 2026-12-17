#version 450
// Colors the overlay's rectangles, its letters cut out of the atlas (coverage in the red channel) and its images,
// shaded by the vertex color.

layout(location = 0) in vec2 texcoord;
layout(location = 1) in vec4 color;

layout(location = 0) out vec4 out_color;

layout(set = 0, binding = 0) uniform sampler2D overlay_image;

layout(push_constant) uniform Settings {
    vec2 window_size;
    uint is_image;  // 0 for letters or plain rectangles, 1 for an image with texture coordinates from 0 to 1
} settings;

// Noise of half a color step, so soft shading doesn't show steps on an 8-bit screen
float dither()
{
    return (fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715)))) - 0.5) / 255.0;
}

void main()
{
    if (settings.is_image != 0u) {
        out_color = texture(overlay_image, texcoord) * color;
        out_color.rgb += dither();
        return;
    }
    float coverage = 1.0;
    if (texcoord.x >= 0.0) {
        coverage = texture(overlay_image, texcoord / vec2(textureSize(overlay_image, 0))).r;
    }
    out_color = vec4(color.rgb + dither(), color.a * coverage);
}
