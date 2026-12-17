#version 450
// Draws the launcher menu's overlay at the window's own resolution over the PS1 frame, with positions in window
// pixels.

layout(location = 0) in vec2 position;
layout(location = 1) in vec2 texcoord;  // atlas pixels for letters (negative for plain rectangles), 0 to 1 for images
layout(location = 2) in vec4 color;

layout(push_constant) uniform Settings {
    vec2 window_size;
    uint is_image;
} settings;

layout(location = 0) out vec2 out_texcoord;
layout(location = 1) out vec4 out_color;

void main()
{
    gl_Position = vec4(position / settings.window_size * 2.0 - 1.0, 0.0, 1.0);
    out_texcoord = texcoord;
    out_color = color;
}
