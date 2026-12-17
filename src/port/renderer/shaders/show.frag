#version 450
// Shows the game's frame in the window, smoothed between its pixels by the card when shown larger, averaged over the
// pixels each window pixel covers when shown smaller, and black outside it. Every window pixel is written once.
// COPIES_ALPHA is for a part of a frame copied smaller into another frame, which takes the mask bits along and blends
// the four nearest pixels itself, with weights counted in whole numbers.

layout(set = 0, binding = 0) uniform sampler2D shown;

layout(push_constant) uniform Settings {
    ivec4 place;   // left, top, width and height of the frame in the window, in window pixels (width 0 for none)
    ivec4 source;  // left, top, width and height of the shown area in the frame, in its pixels
    vec2 per_step; // 1 / (2 * the width) and 1 / (2 * the height)
} settings;

layout(location = 0) out vec4 out_color;

#ifdef COPIES_ALPHA
vec4 frame_pixel(ivec2 at)
{
    return round(texelFetch(shown, at, 0) * 255.0);
}

// A row's color between the pixel at `at` and the one in column `next`, `part` of the way
vec4 blended_across(ivec2 at, int next, bool between, float part)
{
    vec4 first = frame_pixel(at);
    if (!between) {
        return first;
    }
    precise vec4 color = first + (frame_pixel(ivec2(next, at.y)) - first) * part;
    return color;
}
#endif

void main()
{
    ivec2 window = ivec2(gl_FragCoord.xy) - settings.place.xy;
    if (settings.place.z <= 0 || any(lessThan(window, ivec2(0))) || any(greaterThanEqual(window, settings.place.zw))) {
        out_color = vec4(0.0, 0.0, 0.0, 1.0);
        return;
    }
#ifdef COPIES_ALPHA
    // The pixel's middle in the copied area, as a frame pixel's middle and steps of 1 / (2 * the copy's size) past
    // it, kept from reaching past the area's edges
    ivec2 span = 2 * settings.place.zw;
    ivec2 steps = clamp((2 * window + 1) * settings.source.zw - settings.place.zw, ivec2(0),
                        (settings.source.zw - 1) * span);
    // Steps / span rounded down, from a product the remainder corrects
    ivec2 whole = ivec2(vec2(steps) * settings.per_step);
    ivec2 left = steps - whole * span;
    whole += ivec2(greaterThanEqual(left, span)) - ivec2(lessThan(left, ivec2(0)));
    left = steps - whole * span;
    precise vec2 part = vec2(left) * settings.per_step;
    ivec2 at = settings.source.xy + whole;
    ivec2 next = min(at + 1, settings.source.xy + settings.source.zw - 1);
    // A pixel lying on a frame pixel's middle across or down takes nothing of the next one, which is then not read
    precise vec4 levels = blended_across(at, next.x, left.x != 0, part.x);
    if (left.y != 0) {
        vec4 bottom = blended_across(ivec2(at.x, next.y), next.x, left.x != 0, part.x);
        levels = levels + (bottom - levels) * part.y;
    }
    out_color = roundEven(levels) * (1.0 / 255.0);
#else
    vec2 ratio = vec2(settings.source.zw) / vec2(settings.place.zw);
    if (ratio.x > 1.0 || ratio.y > 1.0) {
        // Each frame pixel counts by how much of it the window pixel covers, so steps and thin lines keep their shape
        vec2 low = vec2(window) * ratio, high = low + ratio;
        ivec2 first = ivec2(floor(low)), last = min(ivec2(ceil(high)) - 1, settings.source.zw - 1);
        vec3 sum = vec3(0.0);
        float total = 0.0;
        for (int y = first.y; y <= last.y; ++y) {
            float down = min(high.y, float(y + 1)) - max(low.y, float(y));
            for (int x = first.x; x <= last.x; ++x) {
                float part = (min(high.x, float(x + 1)) - max(low.x, float(x))) * down;
                sum += texelFetch(shown, settings.source.xy + ivec2(x, y), 0).rgb * part;
                total += part;
            }
        }
        out_color = vec4(sum / total, 1.0);
        return;
    }
    // The smoothing never reaches past the shown area's edges
    vec2 at = (gl_FragCoord.xy - vec2(settings.place.xy)) / vec2(settings.place.zw);
    vec2 texel = clamp(vec2(settings.source.xy) + at * vec2(settings.source.zw), vec2(settings.source.xy) + 0.5,
                       vec2(settings.source.xy + settings.source.zw) - 0.5);
    out_color = vec4(texture(shown, texel / vec2(textureSize(shown, 0))).rgb, 1.0);
#endif
}
