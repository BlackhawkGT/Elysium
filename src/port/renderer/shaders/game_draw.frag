#version 450
// Colors one pixel of a PS1 shape with its shading color, or with a texel shaded by the vertex colors. The texel
// comes from the layer of ready colors made for its texture page and palette, or for a 15-bit texture from what the
// game drew, a frame or a copy of one.
//
// Both are 8-bit RGBA images, with the PS1's 5 bits per channel and the 16-bit pixel's top bit (the mask bit, which
// marks semi-transparent texels) in alpha.
//
// A color that is cut off, and one a shape blends itself, is counted in whole levels of 255.

// A solid 3D shape in a plane it shares with others of its model, as its colors, its colors and places or its depths
// PLAIN is for shapes that use no scrolled strip, measured texels, 15-bit texture or letters
// ORDER_BY_CARD is a see-through 3D shape going by the drawing order where the card's depth test compares the depths
#ifdef ORDER_BY_CARD
#define DRAWING_ORDER
#endif
#ifdef IN_PLANE_DEPTHS
#define IN_PLANE
#define DEPTH_ONLY
#elif defined(IN_PLANE_PLACES)
#define IN_PLANE
#define SOLID_PART
#endif

layout(location = 0) in vec4 color;
layout(location = 1) in vec2 texcoord;
// The texture page settings in the low 16 bits, and above them the layer of a texture with a palette, or of the
// loaded textures of a 15-bit shape's page (0x3FF when it reads none)
layout(location = 2) flat in uint texture_info;
layout(location = 3) flat in uint flags;
layout(location = 4) in float distance;  // a 3D shape's distance at this pixel
layout(location = 5) flat in uint table_place;  // the shape's place in the 3D ordering table
// Where the shape's texture measures start in the tables (top bit set with a rectangle's limits), where a band's two
// outlines do, or the parts a sprite is narrowed to across (low 16 bits) of so many
layout(location = 7) flat in uint texture_measures;
// A sprite's texture coordinate at the render target's corner, in steps of 1 / pixels of a texel (target_scale's
// pixels), or the whole texture coordinates a shape has at every corner
layout(location = 8) flat in ivec2 texture_at_corner;

layout(location = 0) out vec4 out_color;

#ifndef PLAIN
// The render target a 15-bit shape reads, another frame, a copy the game made of one or a copy of the frame drawn
// into taken before the shape was drawn, read texel by texel (no filtering)
layout(set = 1, binding = 0) uniform sampler2D read_target;
#endif
// The letters of sharp text, each pixel holding its distance from a letter's outline (0.5 on it, more inside)
layout(set = 0, binding = 3) uniform sampler2D letters;
// Each texture page with a palette as ready colors, 256 x 256 texels a layer
layout(set = 0, binding = 5) uniform usampler2DArray layers;

#ifdef SOLID_PART
// Each pixel of the solid 3D also keeps the place of the shape that shows there
layout(location = 1) out uint out_table_place;
#else
// The places the solid part of the 3D left
layout(set = 0, binding = 1) uniform usampler2D solid_places;
#endif

// Texture measures, run tables, shared planes and surface measures
layout(std430, set = 0, binding = 2) readonly buffer Tables {
    uint run_words[];
};

#if defined(FOLLOWS_RUN) || defined(ON_SURFACE) || defined(IN_PLANE)
// A run of shapes that read the frame they draw into, where a shape can read what one before it drew. The copy
// they read holds the frame before the run. For a shape drawn onto the surface under it, run_triangle is where its
// measures start in the tables, and for one in a shared plane, where the plane does.
layout(location = 6) flat in uint run_triangle;
#endif

#if defined(ON_SURFACE) || (defined(DRAWING_ORDER) && !defined(ORDER_BY_CARD))
// The depths the solid part of the 3D left, each 1 / distance, 0 where nothing is
layout(set = 0, binding = 4) uniform sampler2D solid_depths;
#endif

layout(push_constant) uniform Settings {
    // kAllTexels and the others; for a band its whole or its part pixels
    uint texel_filter;
    uint scale;            // a 320 x 240 frame's pixels per PS1 pixel, across | down << 16
    uint read_offset;      // the corner of the render target a 15-bit shape reads, in PS1 pixels, x | y << 16
    uint set_mask;         // 1 marks every drawn pixel with the mask bit
    uint decal_steps;      // a decal's corners count as nearer by its step for the depth test
    uint blend;            // kOpaque and the others
    uint fog_map_shift;    // the map's scale, which the smooth fog counts depths with
    uint drawing_order;    // kNoDrawingOrder and the others
    uvec4 fog_levels;      // the area's fog table for the smooth fog, 32 palette steps of 4 bits
    uint fog_color;        // the fog's red, green and blue in the low 3 bytes
    uint fog_strengths_low;  // how far toward it steps 0-3 go, a byte each
    uint fog_strengths_high; // steps 4-7
    uint fog_game_limit;   // the area's own view distance in the drawing list's units (a distance / 4)
    uint fog_far_limit;    // and the farthest anything is drawn, where the fog is complete
    uint full_resolution_texels;  // 1 when 15-bit textures are read at the read target's own resolution
    uint run_table;        // where the table of the run this shape is part of starts
    // Up to 2 strips of texture the game scrolls by copying a window of a longer strip, 3 words each, with the
    // place, the size (no strip when 0) and the window's place in the longer strip
    uint texture_scrolls[6];
    // Where each strip's longer strip lies, 0 for the shape's own layer
    uint strip_layers[2];
    uint target_offset;    // the corner of the render target drawn into, in PS1 pixels, x | y << 16
    uint target_scale_x;   // and its pixels per PS1 pixel across, as the fraction pixels | PS1 pixels << 16
    uint target_scale_y;   // and down
    uint read_scale_x;     // the same for the render target a 15-bit shape reads
    uint read_scale_y;
} settings;

ivec2 frame_scale()
{
    return ivec2(settings.scale & 0xFFFFu, settings.scale >> 16);
}

ivec2 target_corner()
{
    return ivec2(settings.target_offset & 0xFFFFu, settings.target_offset >> 16);
}

// The render target's pixels per PS1 pixel, as a whole number of pixels to a whole number of PS1 pixels
ivec2 target_pixels()
{
    return ivec2(settings.target_scale_x & 0xFFFFu, settings.target_scale_y & 0xFFFFu);
}

ivec2 target_per()
{
    return ivec2(settings.target_scale_x >> 16, settings.target_scale_y >> 16);
}

vec2 target_scale()
{
    return vec2(target_pixels()) / vec2(target_per());
}

// 1 when colors are cut off to whole levels as the PS1 cuts them. Set when the pipelines are made, so a pixel
// doesn't test it.
layout(constant_id = 0) const uint cut_colors = 0u;

// Levels from 0 to 255 as whole ones, cut off as the PS1 cuts them or rounded with a half going to the even one, so
// what is drawn again and again doesn't drift lighter or darker
vec3 whole_levels(vec3 levels)
{
    return cut_colors != 0u ? floor(levels) : roundEven(levels);
}

// Levels as the image's value
vec3 stored_value(vec3 levels)
{
    return levels * (1.0 / 255.0);
}

// A color as the PS1's 16-bit value, 5 bits each of red, green and blue, then the mask bit
uint texel_value(uvec4 c)
{
    return (c.r >> 3) | ((c.g >> 3) << 5) | ((c.b >> 3) << 10) | (c.a > 127u ? 0x8000u : 0u);
}

// The corner of a texture page word's page, in PS1 pixels
ivec2 page_place(uint page)
{
    return ivec2(int(page & kPageColumnBits) * int(kPageColumnWidth),
                 int((page >> kPageRowShift) & 1u) * int(kTexturePageSize));
}

// Where a texel of the page lies in the layers. In a scrolled strip it comes from the longer strip at the window's
// place plus the fraction of a row the texture coordinate lies into its texel. A strip whose rows go round goes on
// from its first row past its last. The strips are given in the game's 16-bit pixels, each 4 texels of 4 bits or 2
// of 8.
ivec3 layer_texel(ivec2 texel, float within_row)
{
    int layer = int(texture_info >> kLayerShift);
#ifndef PLAIN
    int shift = ((texture_info >> kDepthShift) & kDepthBits) == kDepth4Bit ? 2 : 1;
    ivec2 page = page_place(texture_info);
    ivec2 at = page + ivec2(texel.x >> shift, texel.y);
    for (int i = 0; i < 2; ++i) {
        uint place = settings.texture_scrolls[3 * i], size = settings.texture_scrolls[3 * i + 1];
        uint source = settings.texture_scrolls[3 * i + 2], other = settings.strip_layers[i];
        ivec2 corner = ivec2(place & kStripPlaceBits, place >> 16);
        ivec2 extent = ivec2(size & kStripPlaceBits, (size >> kStripHeightShift) & kStripPlaceBits);
        if (extent.y > 0 && (other & (kStripOnOtherPage | kStripOnTwoPages)) != kStripOnTwoPages &&
            all(greaterThanEqual(at, corner)) &&
            all(lessThan(at, corner + extent))) {
            float row = float(source >> 16) / float(kStripRowSteps) + float(at.y - corner.y) + within_row;
            if ((size & kStripRowsGoRound) != 0u) {
                float first = float((size >> kStripRoundRowShift) & kStripRoundRowBits);
                row = first + mod(row - first, float(extent.y));
            }
            if ((other & kStripOnOtherPage) != 0u) {
                layer = int(other & kStripLayerBits);
                page = page_place(other >> kStripPageShift);
            }
            ivec2 from = ivec2(int(source & kStripPlaceBits) + at.x - corner.x, int(floor(row))) - page;
            return ivec3((from.x << shift) | (texel.x & ((1 << shift) - 1)), from.y, layer);
        }
    }
#endif
    return ivec3(texel, layer);
}

// The texel a pixel takes, before the wrap at 256, and where in it the pixel lies, in the scale's pixels across
// the texel's block and as a part of its row
struct TexelPlace {
    ivec2 texel;
    ivec2 within;
    float row_part;
};

// Only 15-bit texels read at the read target's own resolution use the pixel's place inside its texel
bool reads_within()
{
#ifdef PLAIN
    return false;
#else
    return settings.full_resolution_texels != 0u && ((texture_info >> kDepthShift) & kDepthBits) >= kDepth15Bit;
#endif
}

// Only a scrolled strip of texture uses the part of a texel's row
bool reads_row_part()
{
#ifdef PLAIN
    return false;
#else
    return (settings.texture_scrolls[1] | settings.texture_scrolls[4]) != 0u;
#endif
}

// a / b rounded down for b above 0, since the card's own whole-number division is slow
ivec2 whole_divided(ivec2 a, ivec2 b)
{
    ivec2 result = ivec2(vec2(a) / vec2(b));
    ivec2 left = a - result * b;
    return result + ivec2(greaterThanEqual(left, b)) - ivec2(lessThan(left, ivec2(0)));
}

TexelPlace texel_part(ivec2 texel, vec2 part)
{
    return TexelPlace(texel, min(ivec2(part * vec2(frame_scale())), frame_scale() - 1), part.y);
}

TexelPlace texel_at(vec2 coordinates)
{
    vec2 texel = floor(coordinates);
    return texel_part(ivec2(texel), coordinates - texel);
}

// The texel a shape's texture measures give at `at`, so a pixel whose corner lies on a texel's border takes the
// right one
TexelPlace measured_texel(uint measures, bool limited, ivec2 at, ivec2 pixels, vec2 coordinates)
{
    ivec2 texel = ivec2(floor(coordinates));
    vec2 part = coordinates - vec2(texel);
    ivec2 scale = frame_scale();
    ivec2 within = min(ivec2(part * vec2(scale)), scale - 1);
    // Both ways in one unit when the render target's scales are the same
    bool same = pixels.x == pixels.y;
    int unit = same ? pixels.x : pixels.x * pixels.y;
    ivec2 place = same ? at : at * pixels.yx;
    bool fine = reads_within();
    for (int k = 0; k < 2; ++k) {
        uint measure = measures + 4u * uint(k);
        int whole = int(run_words[measure + 3u]);
        if (whole == 0 || float(whole) * float(unit) >= 1073741824.0) {
            continue;  // not told this way, or too large to count in 32 bits
        }
        int texel_span = whole * unit;
        int left = int(run_words[measure]) * unit + int(run_words[measure + 1u]) * place.x +
                   int(run_words[measure + 2u]) * place.y - texel[k] * texel_span;
        int off = left < 0 ? -1 : left >= texel_span ? 1 : 0;
        texel[k] += off;
        left -= off * texel_span;
        if (fine || (k == 1 && reads_row_part())) {
            part[k] = float(left) / float(texel_span);
        }
        if (fine) {
            // The pixel's place in the texel's block, counted the same way
            int inside = int(part[k] * float(scale[k]));
            int over = left * scale[k] - inside * texel_span;
            within[k] = inside + (over < 0 ? -1 : over >= texel_span ? 1 : 0);
        }
    }
    if (limited) {
        uint first = run_words[measures + 8u], last = run_words[measures + 9u];
        if (last != 0xFFFFFFFFu) {
            texel = clamp(texel, ivec2(first & 0xFFFFu, first >> 16), ivec2(last & 0xFFFFu, last >> 16));
        }
    }
    return TexelPlace(texel, within, part.y);
}

// A sprite's pixel takes the texel its corner lies on, counted from the pixel's number in the render target. A sprite
// with more steps than a float division tells the texel of for certain comes as a rectangle instead.
TexelPlace sprite_texel()
{
    ivec2 pixels = target_pixels() * ivec2(int(texture_measures & 0xFFFFu), 1);
    ivec2 steps = ivec2(gl_FragCoord.xy) * target_per() * ivec2(int(texture_measures >> 16), 1) + texture_at_corner;
    // Half a step more keeps the quotient clear of the whole numbers
    precise vec2 texels = (vec2(steps) + 0.5) / vec2(pixels);
    ivec2 texel = ivec2(texels);
    ivec2 within = ivec2(0);
    float row_part = 0.0;
    if (reads_within() || reads_row_part()) {
        ivec2 part = steps - texel * pixels;
        within = whole_divided(part * frame_scale(), pixels);
        row_part = float(part.y) / float(pixels.y);
    }
    return TexelPlace(texel, within, row_part);
}

// Where a 15-bit texel is read, in the scale's pixels from the corner of the game's places, at the read target's
// own resolution so a redrawn part of the frame keeps its detail, else the first pixel of the PS1 texel's block
ivec2 texel_place(ivec2 page, TexelPlace place)
{
    ivec2 at = page + (place.texel & 255);
    ivec2 within = settings.full_resolution_texels != 0u ? place.within : ivec2(0);
    return ivec2(at.x & 1023, at.y & 511) * frame_scale() + within;
}

// Where the middle of this pixel of the render target drawn into lies, counted the same way, rounded down
ivec2 scaled_position()
{
    ivec2 middles = (2 * ivec2(gl_FragCoord.xy) + 1) * frame_scale() * target_per();
    return target_corner() * frame_scale() + whole_divided(middles, 2 * target_pixels());
}

#ifndef PLAIN
// The read target's color at a place counted in the scale's pixels, in levels of 255. A target with larger pixels
// gives the one the place lies in.
ivec2 read_pixel(ivec2 at)
{
    ivec2 within = at - ivec2(settings.read_offset & 0xFFFFu, settings.read_offset >> 16) * frame_scale();
    ivec2 pixels = ivec2(settings.read_scale_x & 0xFFFFu, settings.read_scale_y & 0xFFFFu);
    ivec2 per = ivec2(settings.read_scale_x >> 16, settings.read_scale_y >> 16) * frame_scale();
    return whole_divided((2 * within + 1) * pixels, 2 * per);
}

uvec4 read_color(ivec2 at)
{
    vec4 color = texelFetch(read_target, clamp(read_pixel(at), ivec2(0), textureSize(read_target, 0) - 1), 0);
    return uvec4(round(color * 255.0));
}

// A 15-bit texel at a place counted in the scale's pixels. Outside the read target the PS1 reads what lies there,
// the textures loaded at that place, which are the layer `loaded` of the texel's page.
uvec4 texel_color(ivec2 at, ivec2 page, uint loaded)
{
    ivec2 pixel = read_pixel(at);
    bool outside = any(lessThan(pixel, ivec2(0))) || any(greaterThanEqual(pixel, textureSize(read_target, 0)));
    if (loaded != kNoLayer && (outside || (flags & kLoadedTexels) != 0u)) {
        return texelFetch(layers, ivec3((at / frame_scale() - page) & 255, int(loaded)), 0);
    }
    return read_color(at);
}
#endif

#ifdef FOLLOWS_RUN
// The PS1's semi-transparency in whole levels of 255, where `under` is what is already there and `levels` the new
// color. The true half and quarter, so a frame drawn into itself again and again doesn't grow lighter.
vec3 blended(vec3 under, vec3 levels, uint blend)
{
    vec3 over = whole_levels(levels);
    if (blend == kAverage) {
        return whole_levels((under + over) * 0.5);
    }
    if (blend == kAddQuarter) {
        return min(under + whole_levels(over * 0.25), vec3(255.0));
    }
    return blend == kSubtract ? max(under - over, vec3(0.0)) : min(under + over, vec3(255.0));
}
#else
// What the card takes for a color. The card makes a color a whole level itself, so only one that is cut off is made
// one here.
vec3 drawn_value(vec3 color)
{
    if (cut_colors != 0u) {
        color = stored_value(floor(color * 255.0));
    }
    return color;
}
#endif

#if defined(FOLLOWS_RUN) || defined(ON_SURFACE) || defined(IN_PLANE) || !defined(PLAIN)
float run_float(uint at)
{
    return uintBitsToFloat(run_words[at]);
}
#endif

#ifndef PLAIN
// The share of this pixel's square on the inner side of a line. The line's first two numbers in the tables are its
// direction across, one pixel long, and with the third they give how far inside the pixel's middle lies.
float share_inside(uint line)
{
    vec2 across = vec2(run_float(line), run_float(line + 1u));
    precise float inside = across.x * gl_FragCoord.x + across.y * gl_FragCoord.y + run_float(line + 2u);
    float longer = max(abs(across.x), abs(across.y)), shorter = min(abs(across.x), abs(across.y));
    // The line cuts a strip off the square, or only a corner when it passes more than `strip` from the middle
    float away = abs(inside), strip = 0.5 * (longer - shorter), corner = max(0.5 * (longer + shorter) - away, 0.0);
    float cut = away <= strip ? 0.5 - away / longer : corner > 0.0 ? corner * corner / (2.0 * longer * shorter) : 0.0;
    return inside < 0.0 ? cut : 1.0 - cut;
}
#endif

#ifdef IN_PLANE
// The shared plane's depth at this pixel, worked out alike for each of its shapes so they give exactly the same one
float shared_plane_depth()
{
    precise vec2 pixel = vec2(target_corner()) + (gl_FragCoord.xy - 0.5) / target_scale();
    precise float depth = run_float(run_triangle + 4u) +
                          (pixel.x - run_float(run_triangle)) * run_float(run_triangle + 2u) +
                          (pixel.y - run_float(run_triangle + 1u)) * run_float(run_triangle + 3u);
    float nearer = float(flags >> kDecalShift);
    if (settings.decal_steps != 0u && nearer > 0.0 && depth > 0.0) {
        depth = 1.0 / max(1.0 / depth - nearer, 1.0);
    }
    return clamp(depth, 0.0, 1.0);
}
#endif

#ifdef ON_SURFACE
// Where the solid surface's point `step` pixels from this one lies in the shape's box, 0 to 1 along each side, with
// its distance (0 where nothing solid is)
vec4 surface_point(ivec2 step)
{
    ivec2 at = clamp(ivec2(gl_FragCoord.xy) + step, ivec2(0), textureSize(solid_depths, 0) - 1);
    float depth = texelFetch(solid_depths, at, 0).r;
    if (depth <= 0.0) {
        return vec4(0.0);
    }
    vec2 pixel = vec2(target_corner()) + (gl_FragCoord.xy + vec2(step) - 0.5) / target_scale();
    vec2 middle = vec2(run_float(run_triangle + 12u), run_float(run_triangle + 13u));
    vec3 point = vec3(pixel - middle, 1.0) / depth;
    vec4 place = vec4(0.0, 0.0, 0.0, 1.0 / depth);
    for (uint side = 0u; side < 3u; ++side) {
        uint row = run_triangle + 4u * side;
        place[side] = dot(vec3(run_float(row), run_float(row + 1u), run_float(row + 2u)), point) + run_float(row + 3u);
    }
    return place;
}

// The way the surface runs from one pixel to the next, taken from the neighbor that lies nearer this pixel's
// distance, so that another surface's edge beside it doesn't count
vec3 surface_run(vec4 here, vec4 next, vec4 last)
{
    bool forward = next.w > 0.0 && (last.w <= 0.0 || abs(next.w - here.w) <= abs(here.w - last.w));
    return forward ? next.xyz - here.xyz : last.w > 0.0 ? here.xyz - last.xyz : vec3(0.0);
}

// Whether a point lies on the inner side of a triangle's edge from one corner to the next. A point on the edge counts
// as moved a hair across and a far smaller hair down, so of two triangles sharing an edge exactly one has it.
bool inside_edge(ivec2 from, ivec2 to, ivec2 point)
{
    int high, low, other_high, other_low;
    imulExtended(to.x - from.x, point.y - from.y, high, low);
    imulExtended(to.y - from.y, point.x - from.x, other_high, other_low);
    if (high != other_high) {
        return high > other_high;
    }
    if (low != other_low) {
        return uint(low) > uint(other_low);
    }
    return to.y < from.y || (to.y == from.y && to.x > from.x);
}

// Whether another of the box's solid triangles lies over the one the point is on, the one nearest it in depth
bool surface_covered(vec3 place)
{
    uint first = run_triangle + 28u, count = uint(run_float(run_triangle + 26u));
    ivec2 point = ivec2(place.xy * run_float(run_triangle + 27u));  // on the grid of the triangles' corners
    bool found = false;
    float own = 0.0, own_gap = 0.0, top = 2.0;
    for (uint i = 0u; i < count; ++i) {
        uint at = first + 9u * i;
        ivec2 a = ivec2(run_words[at], run_words[at + 1u]);
        ivec2 b = ivec2(run_words[at + 2u], run_words[at + 3u]);
        ivec2 c = ivec2(run_words[at + 4u], run_words[at + 5u]);
        if (!inside_edge(a, b, point) || !inside_edge(b, c, point) || !inside_edge(c, a, point)) {
            continue;
        }
        // Triangles of one plane come with the same numbers, so neither lies over the other
        precise float depth = run_float(at + 6u) + run_float(at + 7u) * place.x + run_float(at + 8u) * place.y;
        float gap = abs(depth - place.z);
        if (!found || gap < own_gap) {
            found = true;
            own = depth;
            own_gap = gap;
        }
        if (depth >= 0.0) {
            top = min(top, depth);
        }
    }
    return found && top < own;
}
#endif

#ifdef FOLLOWS_RUN
// Twice the area of the triangle a, b, p, positive when p lies on the inner side of the edge from a to b (run
// triangles are clockwise on the screen)
float edge(vec2 a, vec2 b, vec2 p)
{
    precise float area = (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
    return area;
}

uint run_triangle_start(uint triangle)
{
    return settings.run_table + run_words[settings.run_table + kRunTrianglesStart] + triangle * kRunTriangleWords;
}

vec2 run_corner(uint start, uint k)
{
    return vec2(run_float(start + kRunCorners + 2u * k), run_float(start + kRunCorners + 2u * k + 1u));
}

vec2 run_texcoord(uint start, uint k)
{
    return vec2(run_float(start + kRunTexcoords + 2u * k), run_float(start + kRunTexcoords + 2u * k + 1u));
}

// Whether the run's triangle drew the pixel `at`, counted in the scale's pixels, as the graphics card fills pixels.
// It did when the pixel's middle lies inside, or on an edge it draws (top and left). Corners and pixel both leave
// out the half pixel the vertex shader moves shapes by.
bool run_triangle_drew(uint triangle, ivec2 at)
{
    uint start = run_triangle_start(triangle);
    vec2 a = run_corner(start, 0u), b = run_corner(start, 1u), c = run_corner(start, 2u);
    uint own = run_words[start + kRunOwnEdges];
    vec2 p = vec2(at);
    float e0 = edge(a, b, p), e1 = edge(b, c, p), e2 = edge(c, a, p);
    return (e0 > 0.0 || (e0 == 0.0 && (own & 1u) != 0u)) && (e1 > 0.0 || (e1 == 0.0 && (own & 2u) != 0u)) &&
           (e2 > 0.0 || (e2 == 0.0 && (own & 4u) != 0u));
}

// Where the run's triangle read the texel that it drew at `at`, with its page and the layer of its loaded textures
ivec2 run_triangle_read(uint triangle, ivec2 at, out ivec2 page_corner, out uint loaded)
{
    uint start = run_triangle_start(triangle);
    vec2 a = run_corner(start, 0u), b = run_corner(start, 1u), c = run_corner(start, 2u);
    vec2 p = vec2(at);
    precise vec2 coordinates = (edge(b, c, p) * run_texcoord(start, 0u) + edge(c, a, p) * run_texcoord(start, 1u) +
                                edge(a, b, p) * run_texcoord(start, 2u)) /
                               edge(a, b, c);
    uint page = run_words[start + kRunPage];
    page_corner = ivec2(page & ((1u << kRunRowShift) - 1u),
                        (page >> kRunRowShift) & ((1u << (kRunLayerShift - kRunRowShift)) - 1u));
    loaded = page >> kRunLayerShift;
    return texel_place(page_corner, measured_texel(start + kRunMeasures, true, at, frame_scale(), coordinates));
}

// The last of the run's triangles before the given one that drew the pixel `at`
bool run_drawn_by(ivec2 at, uint before, out uint drawn_by)
{
    uint table = settings.run_table;
    ivec2 pixel = at / frame_scale();
    uint area_start = run_words[table + kRunAreaStart], area_end = run_words[table + kRunAreaEnd];
    if (pixel.x < int(area_start & 0xFFFFu) || pixel.y < int(area_start >> 16) || pixel.x > int(area_end & 0xFFFFu) ||
        pixel.y > int(area_end >> 16)) {
        return false;  // outside the drawing area
    }
    uint columns = run_words[table + kRunColumns], rows = run_words[table + kRunRows];
    ivec2 cell = (pixel >> kRunCellShift) - ivec2(run_words[table + kRunFirstColumn], run_words[table + kRunFirstRow]);
    if (cell.x < 0 || cell.y < 0 || cell.x >= int(columns) || cell.y >= int(rows)) {
        return false;
    }
    uint starts = table + kRunHeaderWords;
    uint lists = starts + columns * rows + 1u;
    uint index = uint(cell.y) * columns + uint(cell.x);
    uint first = run_words[starts + index];
    for (uint k = run_words[starts + index + 1u]; k > first; --k) {
        uint triangle = run_words[lists + k - 1u];
        if (triangle < before && run_triangle_drew(triangle, at)) {
            drawn_by = triangle;
            return true;
        }
    }
    return false;
}

// What the run's triangle drew at a pixel that held `under`, where it read `texel`. Nothing on the see-through
// value 0, else the texel in its color, blended with what was there if the triangle is semi-transparent and the
// texel says so.
uvec4 run_drew(uint triangle, uvec4 under, uvec4 texel)
{
    if (texel_value(texel) == 0u) {
        return under;
    }
    uint shading = run_words[run_triangle_start(triangle) + kRunShading];
    precise vec3 rgb = vec3(texel.rgb);
    if ((shading & kShadingAsItIs) == 0u) {
        vec3 color = vec3(shading & 255u, (shading >> 8) & 255u, (shading >> 16) & 255u);
        rgb = min(rgb * color * (1.0 / 128.0), vec3(255.0));
    }
    bool semi_transparent = texel.a > 127u;
    vec3 drew = (shading & kShadingBlends) != 0u && semi_transparent
                    ? blended(vec3(under.rgb), rgb, (shading >> kShadingBlendShift) & kShadingBlendBits)
                    : whole_levels(rgb);
    return uvec4(uvec3(drew), (semi_transparent || (shading & kShadingSetsMask) != 0u) ? 255u : 0u);
}

// The texel at `at` as this shape reads it, after the run's earlier shapes drew one at a time. What one drew
// depends on the texel it read, found the same way, down to a texel no shape of the run drew. What each drew over
// is taken from the frame before the run, since a run that blends has no shape drawing over another, and in one
// that doesn't a shape that read the see-through value 0 leaves what was there.
const int kRunSteps = 64;

uvec4 run_texel(ivec2 at, uint before, ivec2 page, uint loaded)
{
    uint places[kRunSteps];
    uint drawn_by[kRunSteps];
    int steps = 0;
    for (; steps < kRunSteps; ++steps) {
        uint triangle;
        if (!run_drawn_by(at, before, triangle)) {
            break;
        }
        places[steps] = uint(at.x) | uint(at.y) << 16;
        drawn_by[steps] = triangle;
        at = run_triangle_read(triangle, at, page, loaded);
        before = triangle;
    }
    uvec4 texel = texel_color(at, page, loaded);
    for (int i = steps - 1; i >= 0; --i) {
        ivec2 place = ivec2(int(places[i] & 0xFFFFu), int(places[i] >> 16));
        texel = run_drew(drawn_by[i], read_color(place), texel);
    }
    return texel;
}
#endif

// The palette step the game's fog table gives one of its 32 distances
float fog_level(uint distance_step)
{
    uint word = settings.fog_levels[distance_step / kFogLevelsPerWord];
    return float((word >> (distance_step % kFogLevelsPerWord * kFogLevelBits)) & kFogLevelMask);
}

// The smooth fog's step at this pixel's distance. The game's fog table gives a whole step for each 128 units of the
// drawing list's depth (a distance / 4), shifted by the map's scale, and the PS1 uses one step for a whole polygon.
// Here the step changes smoothly from the middle of one range to the middle of the next.
float fog_step()
{
    float entry = distance * 0.25 / float(128u << settings.fog_map_shift);
    float at = clamp(entry - 0.5, 0.0, 31.0);
    int first = int(at);
    int second = min(first + 1, 31);
    float near_step = fog_level(uint(first));
    float far_step = fog_level(uint(second));
    return mix(near_step, far_step, at - float(first));
}

float fog_strength(int step)
{
    uint bytes = step < 4 ? settings.fog_strengths_low : settings.fog_strengths_high;
    return float((bytes >> uint((step & 3) * 8)) & 255u) / 255.0;
}

// A pixel's color with the smooth fog, moved toward the fog's color by its step's strength (a mix between two
// steps). Light added or taken away fades out instead.
vec3 fogged(vec3 rgb)
{
    float step = min(fog_step(), 7.0);
    int nearer = int(step);
    float strength = mix(fog_strength(nearer), fog_strength(min(nearer + 1, 7)), step - float(nearer));
    if (settings.fog_far_limit > settings.fog_game_limit) {
        // past the area's own view distance, where the PS1 drew nothing, the fog grows until it is complete where
        // drawing ends
        float past = smoothstep(float(settings.fog_game_limit), float(settings.fog_far_limit), distance * 0.25);
        strength = mix(strength, 1.0, past);
    }
    if (settings.blend >= kAdd) {
        return rgb * (1.0 - strength);
    }
    vec3 fog_color = vec3(settings.fog_color & 255u, (settings.fog_color >> 8) & 255u, (settings.fog_color >> 16) & 255u);
    return mix(rgb, fog_color / 255.0, strength);
}

// The game's sine in 64 steps around the circle, with 4096 for 1. The table holds a quarter of it and the rest
// follows by symmetry.
const int kQuarterSine[17] = int[17](0, 401, 799, 1189, 1567, 1931, 2276, 2598, 2896, 3166, 3406, 3612, 3784, 3920,
                                     4017, 4076, 4096);

int sine64(int step)
{
    step &= 63;
    int quarter = step & 15;
    int value = (step & 16) != 0 ? kQuarterSine[16 - quarter] : kQuarterSine[quarter];
    return step >= 32 ? -value : value;
}

#ifdef ROW_WAVE
// The game's screen ripple, kept apart since it covers the whole frame. Each line is taken from a line above or
// below along a sine wave that repeats every 128 lines, and tinted. Each pixel takes the same pixel of its source
// line, so the frame stays sharp.
void main()
{
    int top = int(texture_info & kRippleTopBits);
    int phase = int((texture_info >> kRippleLineShift) & kRippleLineBits);
    bool by_factor = (texture_info & kRippleByFactor) != 0u;
    int amount = int(texture_info >> kRippleAmountShift);
    int height = int((flags >> kRippleHeightShift) & kRippleHeightBits);
    // Where the middle of the pixel's line lies below the frame's top, in 256ths of a PS1 line times the render
    // target's pixels per PS1 pixel, and the wave's position in the same steps, with its 128ths of a line between
    // the game's frames
    int unit = 256 * target_pixels().y;
    int line = (target_corner().y - top) * unit + (2 * int(gl_FragCoord.y) + 1) * target_per().y * 128;
    int position = phase * unit + int((texture_info >> kRippleStepShift) & kRippleLineBits) * 2 * target_pixels().y;
    // Whole lines from the PS1's sine table, read every other line. Read where the pixel lies within its line, so
    // the steps glide between the game's frames and land on the PS1's lines at each frame's end.
    int sine = sine64((whole_divided(ivec2(line - position, 0), ivec2(unit, 1)).x & 127) >> 1);
    int lines = by_factor ? (sine * amount) >> 12 : (sine + (1 << (amount - 1))) >> amount;
    ivec2 source = scaled_position();
    if (line + lines * unit >= 0 && line + lines * unit < height * unit) {
        source.y += lines * frame_scale().y;
    }
    uvec4 texel = read_color(source);
    if (((texel.r >> 3) | (texel.g >> 3) | (texel.b >> 3)) == 0u && texel.a < 128u) {
        discard;  // a black pixel without the mask bit is see-through, as the PS1's sprites drew it
    }
    vec3 tint = color.rgb * 255.0;
    precise vec3 tinted = min(vec3(texel.rgb) * tint * (1.0 / 128.0), vec3(255.0));
    out_color = vec4(stored_value(whole_levels(tinted)), 1.0);
}
#else
void main()
{
#ifndef PLAIN
    // A letter's distance from its outline and its change from one pixel to the next, taken before any pixel is
    // left out. Before SPIR-V 1.6 a pixel left out no longer counts for its neighbors' change.
    float letter_inside = 0.0, letter_pixel = 1.0;
    if ((flags & kLetter) != 0u) {
        // Each pixel of a letter is one texel of the atlas, read as it is; thicker strokes move the outline out
        ivec2 in_atlas = ivec2(texcoord * vec2(textureSize(letters, 0)));
        letter_inside =
            (texelFetch(letters, in_atlas, 0).r * 255.0 - 128.0) / 127.0 +
            float((flags >> kThickerShift) & kRangeSteps) / float(kRangeSteps);
        letter_pixel = max(fwidthFine(letter_inside), 1e-4);
    }
#endif
#ifdef IN_PLANE
    gl_FragDepth = shared_plane_depth();
#endif
#ifdef SOLID_PART
    // Below 0xFFFF, which stays where no solid shape shows
    out_table_place = min(table_place, 0xFFFEu);
#elif defined(ORDER_BY_CARD)
    // Where the solid shape visible here came before this one in the game's order it counts as nearest
    gl_FragDepth = gl_FragCoord.z;
    if (settings.drawing_order != kNoDrawingOrder) {
        if (texelFetch(solid_places, ivec2(gl_FragCoord.xy), 0).r >= table_place) {
            gl_FragDepth = 1.0;
        } else if (settings.drawing_order == kDrawingOrder) {
            discard;
        }
    }
#elif defined(DRAWING_ORDER)
    // A see-through 3D shape going by the drawing order shows where the solid shape visible here came before it in
    // the game's order (the same place or a larger one), as on the PS1, and elsewhere only in front of it
    if (settings.drawing_order != kNoDrawingOrder &&
        texelFetch(solid_places, ivec2(gl_FragCoord.xy), 0).r < table_place) {
        if (settings.drawing_order == kDrawingOrder ||
            gl_FragCoord.z < texelFetch(solid_depths, ivec2(gl_FragCoord.xy), 0).r) {
            discard;
        }
    }
#elif defined(BEHIND_3D)
    // The sky behind the 3D shows only where no solid shape left its place. It lies at the farthest depth, so the
    // depth test leaves out pixels where solid shapes drew depths before they are shaded.
    if (texelFetch(solid_places, ivec2(gl_FragCoord.xy), 0).r < table_place) {
        discard;
    }
#endif
#ifdef ON_SURFACE
    vec4 place = surface_point(ivec2(0));
    if (place.w <= 0.0 || any(lessThan(place.xy, vec2(0.0))) || any(greaterThanEqual(place.xy, vec2(1.0))) ||
        place.z < 0.0 || place.z > 1.0) {
        discard;
    }
    // The half of the PS1's first triangle (0, 1, 2) or its second (1, 2, 3), when it leaves out the other
    float left_out = run_float(run_triangle + 22u), diagonal = place.x + place.y;
    if ((left_out == 1.0 && diagonal < 1.0) || (left_out == 2.0 && diagonal > 1.0)) {
        discard;
    }
    // Light from straight above casts the shadow, so a surface that faces sideways more than up takes none
    vec3 lengths = vec3(run_float(run_triangle + 20u), run_float(run_triangle + 21u), 1.0);
    vec3 across = surface_run(place, surface_point(ivec2(1, 0)), surface_point(ivec2(-1, 0)));
    vec3 down = surface_run(place, surface_point(ivec2(0, 1)), surface_point(ivec2(0, -1)));
    vec3 facing = cross(lengths * across, lengths * down);
    if (facing.z * facing.z < dot(facing.xy, facing.xy)) {
        discard;
    }
    // It lands on the first solid surface under the box's top
    if (surface_covered(place.xyz)) {
        discard;
    }
    // The surface's upper side takes it, the side from which the camera and the box's top lie the same way
    vec3 upward = cross(across, down);
    vec3 camera = vec3(run_float(run_triangle + 3u), run_float(run_triangle + 7u), run_float(run_triangle + 11u));
    if (dot(upward, camera - place.xyz) * upward.z >= 0.0) {
        discard;
    }
    // Its color is the steps left to the reach's end, at most full, in whole units counted from the top part's end
    float above = run_float(run_triangle + 23u), reach_below = run_float(run_triangle + 24u);
    float below = max(floor(place.z * (above + reach_below) - above + 0.5), 0.0);
    vec3 shade = vec3(float(min(128, int(reach_below - below) / int(run_float(run_triangle + 25u)))) / 255.0);
#else
    vec3 shade = color.rgb;
#endif
#ifdef DEPTH_ONLY
    // The depth pass only needs to know which pixels the colors leave out, and only a texture's texels leave any out
    if ((flags & (kTexturedShape | kLetter)) != kTexturedShape) {
        return;
    }
#endif
#ifndef PLAIN
    if ((flags & kLetter) != 0u) {
        float border = float((flags >> kBorderShift) & kRangeSteps) / float(kRangeSteps);
        float body = clamp(letter_inside / letter_pixel + 0.5, 0.0, 1.0);
        float edge = clamp((letter_inside + border) / letter_pixel + 0.5, 0.0, 1.0);
        vec3 border_color = unpackUnorm4x8(texture_info).rgb;
        vec3 letter = mix(border_color, shade, edge > 0.0 ? body / edge : 1.0);
        // The share of the pixel the letter covers and its color times that share go out as whole levels, so every
        // card blends the same 8-bit values
        float share = roundEven(edge * 255.0);
        vec3 covered = letter * share;
        out_color = vec4(stored_value(roundEven(covered)), share * (1.0 / 255.0));
        return;
    }
    if ((flags & kBand) != 0u) {
        // A band's pixel takes the share between its two outlines, in whole 255ths as a letter's
        float share = roundEven(
            max(share_inside(texture_measures) + share_inside(texture_measures + 3u) - 1.0, 0.0) * 255.0);
        // The pixels it covers whole are drawn first as any shape's, then the ones it covers in part
        if (settings.texel_filter == kOpaqueTexels ? share != 255.0 : share == 255.0 || share == 0.0) {
            discard;
        }
        if (settings.texel_filter != kOpaqueTexels) {
            vec3 covered = whole_levels(shade * 255.0) * (share * (1.0 / 255.0));
            out_color = vec4(stored_value(roundEven(covered)), share * (1.0 / 255.0));
            return;
        }
    }
#endif
    bool fog = (flags & kFog) != 0u;
    if ((flags & kTexturedShape) == 0u) {
#ifdef FOLLOWS_RUN
        out_color = vec4(stored_value(whole_levels(shade * 255.0)), float(settings.set_mask));
#else
        out_color = vec4(drawn_value(fog ? fogged(shade) : shade), float(settings.set_mask));
#endif
        return;
    }

    uint depth = (texture_info >> kDepthShift) & kDepthBits;

#ifdef ON_SURFACE
    TexelPlace at = texel_at(vec2(run_float(run_triangle + 14u), run_float(run_triangle + 15u)) +
                             place.x * vec2(run_float(run_triangle + 16u), run_float(run_triangle + 17u)) +
                             place.y * vec2(run_float(run_triangle + 18u), run_float(run_triangle + 19u)));
#else
    TexelPlace at;
    if ((flags & kSprite) != 0u) {
        at = sprite_texel();
#ifndef PLAIN
    } else if ((flags & kTextureMeasures) != 0u) {
        ivec2 pixels = target_pixels();
        at = measured_texel(texture_measures & 0x7FFFFFFFu, (texture_measures >> 31) != 0u,
                            ivec2(gl_FragCoord.xy) * target_per() + target_corner() * pixels, pixels, texcoord);
#endif
    } else {
        at = texel_at(texcoord);
    }
    // A coordinate that is one whole number at every corner is that number at every pixel
    if ((flags & kSameAcross) != 0u) {
        at.texel.x = texture_at_corner.x;
        at.within.x = 0;
    }
    if ((flags & kSameDown) != 0u) {
        at.texel.y = texture_at_corner.y;
        at.within.y = 0;
        at.row_part = 0.0;
    }
#endif
    uvec4 texel = uvec4(0u);
    if (depth < kDepth15Bit) {  // 4 or 8 bits per texel, each the number of a color in the palette
        texel = texelFetch(layers, layer_texel(at.texel & 255, at.row_part), 0);
#ifndef PLAIN
    } else {  // 15-bit color straight from the render target at the texture page's place (64-pixel columns, 256-pixel
              // rows)
        ivec2 page = page_place(texture_info);
#ifdef FOLLOWS_RUN
        texel = run_texel(texel_place(page, at), run_triangle - 1u, page, texture_info >> kLayerShift);
#else
        texel = texel_color(texel_place(page, at), page, texture_info >> kLayerShift);
#endif
#endif
    }

    if (texel_value(texel) == 0u) {
        discard;  // the value 0 (black without the mask bit) is see-through on the PS1
    }
    bool semi_transparent = texel.a > 127u;
    if ((settings.texel_filter == kOpaqueTexels && semi_transparent) ||
        (settings.texel_filter == kSeeThroughTexels && !semi_transparent)) {
        discard;
    }
#ifdef DEPTH_ONLY
    return;
#endif
    vec3 rgb = vec3(texel.rgb) * (1.0 / 255.0);
    if ((flags & kTextureAsItIs) == 0u) {
        rgb = min(rgb * shade * (255.0 / 128.0), vec3(1.0));  // a vertex color of 128 leaves the texel as it is
    }
    if (fog) {
        rgb = fogged(rgb);
    }
#ifdef FOLLOWS_RUN
    // What a shape of the run draws over is the frame as it was before the run
    vec3 drawn = stored_value(settings.blend != kOpaque && semi_transparent
                                  ? blended(vec3(read_color(scaled_position()).rgb), rgb * 255.0, settings.blend)
                                  : whole_levels(rgb * 255.0));
#else
    vec3 drawn = drawn_value(rgb);
#endif
    out_color = vec4(drawn, (semi_transparent || settings.set_mask != 0u) ? 1.0 : 0.0);
}
#endif
