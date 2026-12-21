#version 450
// Draws a PS1 shape into a frame, with positions in PS1 pixels as the game places its frames. The corners go on
// 16ths of a pixel, the grid Vulkan promises every card at least.

layout(location = 0) in vec2 position;
layout(location = 1) in vec4 color;
layout(location = 2) in vec2 texcoord;
layout(location = 3) in uint texture_info;  // texture page settings in the low 16 bits, the layer of a texture
                                            // with a palette in the high 16
layout(location = 4) in uint flags;         // kTexturedShape and the others, with a decal's steps on top
layout(location = 5) in float depth;        // 1 for flat shapes; a 3D corner's distance for textures in perspective
layout(location = 6) in float distance;     // a 3D corner's distance for the depth test (1 for flat shapes)
layout(location = 7) in uint table_place;   // its place in the 3D ordering table, for the drawing order
layout(location = 9) in uint texture_measures;  // where its texture measures or a band's two outlines start in
                                                // the tables, a sprite's corner past its 4096ths of a PS1 pixel (in
                                                // 65536ths of those), or a narrowed sprite's own corner across in
                                                // 4096ths
// A triangle's number + 1 in a followed run, where a surface shape's measures start, or the parts a sprite is
// narrowed to (low byte) of so many (next byte) toward a place in half PS1 pixels (high 16 bits)
layout(location = 8) in uint run_triangle;
layout(location = 10) in vec4 texture_range;

layout(location = 0) out vec4 out_color;
layout(location = 1) out vec2 out_texcoord;
layout(location = 2) flat out uint out_texture_info;
layout(location = 3) flat out uint out_flags;
layout(location = 4) out float out_distance;  // for the smooth fog
layout(location = 5) flat out uint out_table_place;
// For a sprite, the parts it is narrowed to across (low 16 bits) of so many
layout(location = 7) flat out uint out_texture_measures;
// A sprite's texture coordinate at the render target's corner, in steps of 1 / pixels of a texel (target_scale's
// pixels), so each of the render target's pixels is a whole number of steps
layout(location = 8) flat out ivec2 out_texture_at_corner;
layout(location = 9) flat out vec4 out_texture_range;

#ifdef FOLLOWS_RUN
layout(location = 6) flat out uint out_run_triangle;
#endif

layout(push_constant) uniform Settings {
    uint texel_filter;
    uint scale;        // used by the fragment shader
    uint read_offset;  // used by the fragment shader
    uint set_mask;
    uint decal_steps;       // a decal's corners count as nearer by its step for the depth test
    uint blend;             // used by the fragment shader
    uint fog_map_shift;
    uint drawing_order;  // kSkyBehind3D lies at the farthest depth
    uvec4 fog_levels;
    uint fog_color;
    uint fog_strengths_low;
    uint fog_strengths_high;
    uint fog_game_limit;
    uint fog_far_limit;
    uint full_resolution_texels;  // used by the fragment shader
    uint run_table;               // used by the fragment shader
    uint texture_scrolls[6];      // used by the fragment shader
    uint strip_layers[2];         // used by the fragment shader
    uint target_offset;           // the corner of the render target drawn into, in PS1 pixels, x | y << 16
    uint target_scale_x;          // its pixels per PS1 pixel across, as the fraction pixels | PS1 pixels << 16
    uint target_scale_y;          // and down
} settings;

// The game's places in PS1 pixels, which the viewport holds in the first powers of two of the render target's
// pixels that they fit
const ivec2 kPlaces = ivec2(1024, 512);

// A sprite's corners come in 4096ths of a PS1 pixel, which a float holds exactly, and the rest apart
const int kSteps = 4096;

// a / b rounded down, for b above 0
int floor_divided(int a, int b)
{
    return a >= 0 ? a / b : -((b - 1 - a) / b);
}

// (steps + rest / 65536) * times / (kSteps * per) rounded down, for steps of kSteps to a PS1 pixel and the render
// target's scale as times / per, in parts that stay within 32 bits for the game's frames (times up to 32, per up to
// 2)
int scaled(int steps, int rest, int times, int per)
{
    if (rest < 0) {
        steps -= 1;
        rest += 65536;
    }
    int span = kSteps * per, whole = floor_divided(steps * times, span);
    return whole + ((steps * times - whole * span) * 65536 + rest * times) / (span * 65536);
}

ivec2 scaled(ivec2 steps, ivec2 rest, ivec2 times, ivec2 per)
{
    return ivec2(scaled(steps.x, rest.x, times.x, per.x), scaled(steps.y, rest.y, times.y, per.y));
}

// a * times / span rounded down, in parts that stay within 32 bits
int divided(int a, int times, int span)
{
    int whole = floor_divided(a, span);
    return whole * times + (a - whole * span) * times / span;
}

// 1 / (16 * half the viewport's size), a power of two made from the float's bits
float grid_step(int half_viewport)
{
    return uintBitsToFloat(uint(127 - 4 - findMSB(half_viewport)) << 23);
}

// Where a corner goes, in 16ths of the render target's pixels from the render target's corner. A scale has 1 or 2
// PS1 pixels, so the steps are whole.
vec2 on_grid(vec2 place, ivec2 pixels, ivec2 per)
{
    ivec2 corner = ivec2(settings.target_offset & 0xFFFFu, settings.target_offset >> 16);
    vec2 steps = vec2(16 * pixels) * vec2(per.x == 2 ? 0.5 : 1.0, per.y == 2 ? 0.5 : 1.0);
    precise vec2 nearest = floor(place * steps + 0.5) - vec2(corner) * steps;
    return nearest;
}

void main()
{
    uvec2 scale = uvec2(settings.target_scale_x, settings.target_scale_y);
    ivec2 pixels = ivec2(scale & 0xFFFFu), per = ivec2(scale >> 16);
    vec2 grid_place = on_grid(position, pixels, per);
    out_texture_measures = texture_measures;
    out_texture_range = texture_range;
    if ((flags & kSprite) != 0u) {
        // A sprite goes on the whole pixels of the render target whose corners lie inside it, so its texels can be
        // counted in them
        ivec2 corner = ivec2(settings.target_offset & 0xFFFFu, settings.target_offset >> 16);
        ivec2 rest = (flags & kNarrowed) != 0u ? ivec2(0) : ivec2(texture_measures & 0xFFFFu, texture_measures >> 16);
        ivec2 from_corner = ivec2(position * float(kSteps)) - corner * kSteps;
        ivec2 edge = -scaled(-from_corner, -rest, pixels, per);
        ivec2 at_corner = ivec2((texcoord - position) * float(kSteps)) + corner * kSteps;
        out_texture_at_corner = scaled(at_corner, -rest, pixels, ivec2(1));
        // The parts a sprite is narrowed to across, of so many
        ivec2 to = ivec2(1), of = ivec2(1);
        if ((flags & kNarrowed) != 0u) {
            // The narrowed corner, toward + (own place - toward) * to / of, in kSteps * of to a PS1 pixel
            to.x = int(run_triangle & 255u);
            of.x = int((run_triangle >> 8) & 255u);
            int toward = (int(run_triangle) >> 16) * (kSteps / 2);
            int across = (toward - corner.x * kSteps) * of.x + (int(texture_measures) - toward) * to.x;
            edge.x = -divided(-across, pixels.x, kSteps * of.x * per.x);
            out_texture_at_corner.x = int(texcoord.x) * to.x * pixels.x + divided(-across, pixels.x, kSteps);
        }
        out_texture_measures = uint(to.x) | uint(of.x) << 16;
        // Less the half pixel every shape is moved by
        grid_place = vec2(16 * edge - 8);
    }
    // Half a pixel to the right and down, since the PS1 fills a pixel when its corner lies inside a shape and the card
    // when its middle does. The viewport's width and height are powers of two, so the card's own arithmetic takes
    // nothing off a corner without perspective. The viewport's middle lies half of the game's places past the render
    // target's corner.
    ivec2 places = kPlaces * pixels / per;
    ivec2 half_viewport = ivec2(1) << findMSB(places - 1);
    precise vec2 ndc = (grid_place + 8.0 - vec2(8 * places)) *
                       vec2(grid_step(half_viewport.x), grid_step(half_viewport.y));
    // w is the corner's distance, for textures and shading in perspective; the depth is 1 / distance, nearer is larger
    float tolerance = settings.decal_steps != 0u ? float(flags >> kDecalShift) : 0.0;
    const float z = settings.drawing_order == kSkyBehind3D ? 0.0 : depth / max(distance - tolerance, 1.0);
    gl_Position = vec4(ndc * depth, z, depth);
    out_color = color;
    out_texcoord = texcoord;
    out_texture_info = texture_info;
    out_flags = flags;
    out_distance = distance;
    out_table_place = table_place;
#ifdef FOLLOWS_RUN
    out_run_triangle = run_triangle;
#endif
}
