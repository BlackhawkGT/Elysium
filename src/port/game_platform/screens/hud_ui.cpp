// The HUD drawn at every frame from the game's state, with the gauges, minimap, mission banner, repair
// counter and races' displays
#include "game_platform/screens/ui_screens.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/game_objects.h"
#include "game_platform/screens/menu_look.h"
#include "platform/portable_math.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cmath>
#include <cstring>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "colors.h"
#include "gauges.h"
#include "frame_counter.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gauge_updates.h"
#include "texture_pages.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif
extern int16_t g_ninoRoofCounterDigitXs[4];
extern int16_t g_ninoRoofCounterLabelQuads[6][4];
}

namespace {

constexpr int kGaugePart = 1;
constexpr int kArrowPart = 2;
constexpr int kBannerPart = 3;
constexpr int kCounterPart = 4;
constexpr int kSpeedPart = 5;
constexpr int kCountdownPart = 6;

void draw_arrow(const uint32_t* words, size_t count);
void draw_banner(const uint32_t* words, size_t count);
void draw_counter(const uint32_t* words, size_t count);
void draw_speed(const uint32_t* words, size_t count);
void draw_countdown(const uint32_t* words, size_t count);

// MegaMan's life, the special weapon's energy and the boss and enemy life bars (DrawGauges)
enum GaugeKind : uint8_t { kLife, kGauge1, kSpecialWeapon, kTopLife, kBottomLife };

struct GaugeState {
    const void* owner = nullptr;
    uint8_t index = 0, kind = 0, frame_style = 0, stack = 0;
    uint8_t empty = 0, brightness = 0;  // the empty life bar blinks
    uint16_t clut = 0;
    uint8_t slide = 0;
    float x = 0;
    int16_t life = 0, drain = 0, max_length = 0;
    int16_t dividers = 0;
    int16_t whole = 0, partial = 0, reserve = 0;  // the special weapon's bars
    uint32_t color = 0;
};

std::array<ui_screens::FrameStates<GaugeState>, GAUGE_COUNT> g_states;

// The game drains a bar a pixel every other frame; a step after a still frame is spread over two frames
class Smoothed {
public:
    float at(int16_t now, float progress)
    {
        const uint32_t frame = game_display::ui::frame();
        if (frame != frame_) {
            const bool next = frame == frame_ + 1;
            const int16_t before = next ? value_ : now;
            const bool rested = next && value_ == previous_;
            start_ = next ? end_ : float(now);
            end_ = rested && std::abs(now - before) == 1 ? (now + before) / 2.0f : float(now);
            previous_ = before;
            value_ = now;
            frame_ = frame;
        }
        return game_display::ui::frames_between() ? ui_screens::between(start_, end_, progress) : float(now);
    }

private:
    float start_ = 0, end_ = 0;
    int16_t value_ = 0, previous_ = 0;
    uint32_t frame_ = 0;
};

struct GaugeLengths {
    const void* owner = nullptr;
    uint8_t kind = 0;
    Smoothed life, drain, whole, partial, reserve;
};
std::array<GaugeLengths, GAUGE_COUNT> g_lengths;

void bar(float left, float top, float right, float bottom, uint32_t color)
{
    if (right > left && bottom > top) {
        game_display::ui::shaded_rectangle(left, top, right, bottom, {color, color, color, color});
    }
}

// As DrawGaugeFrame draws it, which reads a part's dy as a signed byte
void draw_frame(const GaugeState& gauge, float x, float y, float max_length)
{
    namespace ui = game_display::ui;
    const GaugeFrameStyle& style = g_gaugeFrameStyles[gauge.frame_style];
    const GaugeFramePart* part = &g_gaugeFrameParts[style.firstPart];
    ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
    for (int i = 0; i < style.partCount; ++i, ++part) {
        if (part->kind != 0) {
            x += part->dx;
            y -= int8_t(part->dy);
            ui::sprite(x, y, part->u, part->v, part->w, part->h, gauge.clut, COLOR_NEUTRAL);
            continue;
        }
        const float stretched = max_length - style.sub;
        float width = stretched, height = part->h;
        if (style.mode == 0) {
            width = part->w;
            height = stretched;
            x += part->dx;
            y -= height;
        } else if (style.mode == 1) {
            x -= width;
            y += int8_t(part->dy);
        } else {
            x += part->dx;
            y += int8_t(part->dy);
        }
        ui::stretched_sprite(x, y, x + width, y + height, part->u, part->v, part->w, part->h, gauge.clut,
                             COLOR_NEUTRAL);
        if (style.mode == 2) {
            x += width;
        }
    }
}

void frame_extent(const GaugeState& gauge, float& left, float& right)
{
    const GaugeFrameStyle& style = g_gaugeFrameStyles[gauge.frame_style];
    const GaugeFramePart* part = &g_gaugeFrameParts[style.firstPart];
    float x = gauge.x;
    left = right = x;
    for (int i = 0; i < style.partCount; ++i, ++part) {
        float width = float(part->w);
        if (part->kind == 0 && style.mode != 0) {
            width = float(gauge.max_length - style.sub);
            x -= style.mode == 1 ? width : -float(part->dx);
        } else {
            x += part->dx;
        }
        left = std::min(left, x);
        right = std::max(right, x + width);
        if (part->kind == 0 && style.mode == 2) {
            x += width;
        }
    }
}

// The game stops a long gauge sliding out while part of it still shows (the boss bar at x 464)
struct Leaving {
    bool active = false;
    int side = 0;  // 1 the left, 2 the right, as DrawGauges keeps it
    GaugeState state;
};
std::array<Leaving, GAUGE_COUNT> g_leaving;

// It also starts one where part of it shows, so its slide in is stretched to start off the screen
struct Arrival {
    bool active = false;
    float start = 0;  // where the game started it
};
std::array<Arrival, GAUGE_COUNT> g_arrivals;

int side_of(const GaugeState& gauge)
{
    const uint8_t mode = g_gaugeFrameStyles[gauge.frame_style].mode;
    const float middle = gauge.x + (mode == 2 ? gauge.max_length / 2 : mode == 1 ? -(gauge.max_length / 2) : 0);
    return middle < 160 ? 1 : 2;
}

uint32_t scaled_color(uint32_t color, int tenths)
{
    return (color & 0xFF) * tenths / 10 | ((color >> 8) & 0xFF) * tenths / 10 << 8 |
           ((color >> 16) & 0xFF) * tenths / 10 << 16;
}

void draw_gauge(const uint32_t* words, size_t count)
{
    using ui_screens::between;
    GaugeState state;
    if (!ui_screens::read_state(state, words, count)) {
        return;
    }
    if (state.index >= GAUGE_COUNT) {
        return;
    }
    auto& states = g_states[state.index];
    states.take(state);
    const GaugeState& now = states.now();
    const GaugeState& then =
        states.before().owner == now.owner && states.before().kind == now.kind ? states.before() : now;
    const float t = game_display::ui::progress();
    const float x = between(then.x, now.x, t);
    GaugeLengths& lengths = g_lengths[now.index];
    if (lengths.owner != now.owner || lengths.kind != now.kind) {
        lengths = GaugeLengths{now.owner, now.kind};
    }
    const float life = lengths.life.at(now.life, t), drain = lengths.drain.at(now.drain, t);
    const float max_length = between(then.max_length, now.max_length, t);
    switch (now.kind) {
    case kLife: {
        draw_frame(now, x, 228, max_length);
        const float left = x + 13, bottom = 179;
        if (now.empty) {
            const float brightness = then.empty ? between(then.brightness, now.brightness, t) : now.brightness;
            bar(left, bottom - max_length, left + 6, bottom, uint32_t(brightness + 0.5f));
        }
        for (int i = 0; i < now.dividers; ++i) {
            game_display::ui::line(left, float(174 - 5 * i), left + 5, float(174 - 5 * i), 0x606030);
        }
        bar(left, bottom - drain, left + 6, bottom, 0x00528C);
        if (now.life != 0) {
            bar(left, bottom - life, left + 6, bottom, 0x4A8AD6);
            bar(left + 1, bottom - life, left + 5, bottom, 0x63DEFF);
        }
        break;
    }
    case kGauge1:
        draw_frame(now, x, 214, max_length);
        break;
    case kSpecialWeapon: {
        draw_frame(now, x, 228, max_length);
        const float left = x + 6, bottom = 201;
        const float whole = lengths.whole.at(now.whole, t), partial = lengths.partial.at(now.partial, t);
        bar(left, bottom - whole, left + 4, bottom, 0x008000);
        bar(left, bottom - whole, left + 3, bottom, 0x30F020);
        bar(left, bottom - whole - partial, left + 4, bottom - whole, 0x003000);
        bar(left, bottom - whole - partial, left + 3, bottom - whole, 0x10B010);
        const float reserve = lengths.reserve.at(now.reserve, t), right = x + 12;
        bar(right, bottom - reserve, right + 6, bottom, 0xC03010);
        bar(right + 1, bottom - reserve, right + 5, bottom, 0xF08040);
        break;
    }
    case kTopLife: {
        draw_frame(now, x, float(now.stack * 17 + 18), max_length);
        const float top = float(now.stack * 17 + 25), right = x - 16;
        bar(right - drain, top, right, top + 3, (now.color & 0xFFFFFF) >> 1);
        if (now.life > 0) {
            bar(right - life, top, right, top + 3, scaled_color(now.color, 9));
            bar(right - life, top + 1, right, top + 2, now.color & 0xFFFFFF);
        }
        break;
    }
    case kBottomLife: {
        draw_frame(now, x, float((now.stack + 13) * 16), max_length);
        const float top = float(now.stack * 16 + 214), left = x + 4;
        bar(left, top, left + drain, top + 4, (now.color & 0xFFFFFF) >> 1);
        if (now.life > 0) {
            bar(left, top, left + life, top + 4, scaled_color(now.color, 9));
            bar(left, top + 1, left + life, top + 3, now.color & 0xFFFFFF);
        }
        break;
    }
    }
}

}  // namespace

namespace hud_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    if (part == kGaugePart) {
        draw_gauge(state, words);
    } else if (part == kArrowPart) {
        draw_arrow(state, words);
    } else if (part == kBannerPart) {
        draw_banner(state, words);
    } else if (part == kCounterPart) {
        draw_counter(state, words);
    } else if (part == kSpeedPart) {
        draw_speed(state, words);
    } else if (part == kCountdownPart) {
        draw_countdown(state, words);
    }
}

std::string describe(int part, const uint32_t* state, size_t words)
{
    GaugeState gauge;
    if (part != kGaugePart || !ui_screens::read_state(gauge, state, words)) {
        return "a part of the HUD, drawn at every frame";
    }
    char text[160];
    std::snprintf(text, sizeof(text), "gauge %u (kind %u) at x %.1f, drawn at every frame: life %d, drain %d of %d",
                  gauge.index, gauge.kind, gauge.x, gauge.life, gauge.drain, gauge.max_length);
    return text;
}

}  // namespace hud_ui

extern "C" int DrawGaugeUI(const void* game_gauge, int index)
{
    const Gauge& gauge = *static_cast<const Gauge*>(game_gauge);
    GaugeState state;
    state.owner = gauge.owner;
    state.index = uint8_t(index);
    state.kind = gauge.kind;
    state.frame_style = gauge.frameStyle;
    state.stack = gauge.stackIndex;
    state.clut = gauge.clut;
    state.x = gauge.x;
    state.life = int16_t(gauge.lifeLength);
    state.drain = int16_t(gauge.drainLength);
    state.max_length = int16_t(gauge.maxLength);
    state.color = gauge.colorData.color;
    state.slide = gauge.slide;
    if (gauge.kind == kLife) {
        state.empty = gauge.lifeLength == 0;
        const uint32_t step = g_frameCounter & 0x1F;
        state.brightness = uint8_t(step <= 16 ? step * 8 + 127 : 383 - (step << 3));
        state.dividers = int16_t(std::max((int16_t(g_player.maxLife) >> 4) - 1, 0));
    } else if (gauge.kind == kSpecialWeapon) {
        const int energy = g_player.specialWeaponEnergy, cost = g_player.specialWeaponShotCost;
        const int most = g_player.specialWeaponMaxEnergy;
        if (cost > 0 && most > 0) {
            const int partial = energy % cost, whole = energy - partial;
            if (energy == most) {
                state.whole = energy < cost ? 0 : 64;
                state.partial = energy < cost ? 64 : 0;
            } else {
                const int height = ((most >> 1) + (partial << 6)) / most;
                state.partial = int16_t(height == 0 && partial > 0 ? 1 : height);
                state.whole = int16_t(((most >> 1) + (whole << 6)) / most);
            }
        }
        const int reserve = g_player.specialWeaponReserve, most_reserve = g_player.specialWeaponMaxReserve;
        state.reserve = int16_t(most_reserve != 0 ? ((reserve << 6) - 1 + most_reserve) / most_reserve : 64);
    }
    Arrival& arrival = g_arrivals[size_t(index)];
    const float target = g_gaugeSlides[gauge.kind].max;
    if (gauge.slide != GAUGE_SLIDING_IN) {
        arrival.active = false;
    } else {
        if (!arrival.active) {
            arrival = {true, float(gauge.x)};
        }
        GaugeState start = state;
        start.x = arrival.start;
        float left = 0, right = 0;
        frame_extent(start, left, right);
        const float off =
            side_of(start) == 2 ? std::max(0.0f, game_display::kFrameWidth - left) : std::min(0.0f, -right);
        if (off != 0 && arrival.start != target) {
            state.x = target + (gauge.x - target) * (arrival.start + off - target) / (arrival.start - target);
        }
    }
    ui_screens::link_mark(2, ui_screens::kHud, kGaugePart, &state, sizeof(state));
    g_leaving[size_t(index)] = {gauge.slide == GAUGE_SLIDING_OUT, side_of(state), state};
    return 1;
}

extern "C" void DrawLeavingGaugeUI(int index)
{
    g_arrivals[size_t(index)].active = false;
    Leaving& leaving = g_leaving[size_t(index)];
    const Gauge& gauge = g_gauges[index];
    if (!leaving.active || gauge.kind != leaving.state.kind || gauge.x != g_gaugeSlides[gauge.kind].min) {
        leaving.active = false;
        return;
    }
    GaugeState& state = leaving.state;
    state.x -= g_gaugeSlides[state.kind].speed;
    float left = 0, right = 0;
    frame_extent(state, left, right);
    if (leaving.side == 2 ? left >= game_display::kFrameWidth : right <= 0) {
        leaving.active = false;
        return;
    }
    uint32_t* const table_place = menu_look::layer(2);
    BeginScreenSide(table_place, leaving.side);
    ui_screens::link_mark(2, ui_screens::kHud, kGaugePart, &state, sizeof(state));
    EndScreenSide();
}

// Each frame moves the minimap's packets (DrawHud) by its slide, the map's scroll and MegaMan's arrow
namespace {

struct MinimapState {
    void (*drawer)() = nullptr;
    int16_t x = 0;
    uint8_t scrolls = 0, shift = 0;
    int16_t offset[2] = {}, low[2] = {}, high[2] = {};
    int32_t player[2] = {};
    uint32_t placed = 0;  // how many times the game has put MegaMan somewhere at once
    uint16_t area = 0;    // the stage and the area
    uint8_t shifted = 0;  // a walk-through exit moved him this frame
    uint32_t map_first = 0, map_end = 0, arrow_first = 0, arrow_end = 0;  // packet places
    int16_t window_x = 0, window_width = 0;  // the window, as the drawer asks for it
};

MinimapState g_minimap_now;
uint32_t* g_minimap_place = nullptr;
uint32_t g_place_before = 0;
uint32_t* g_part_end = nullptr;

ui_screens::FrameStates<MinimapState> g_minimap;
bool g_in_minimap = false;
float g_minimap_slide = 0;
float g_map_move[2] = {}, g_arrow_move[2] = {};

float whole_scroll(const MinimapState& state, int32_t place, int axis)
{
    const int pixels = int(int16_t(place >> 16)) >> state.shift;
    return float((axis == 0 ? pixels : -pixels) + state.offset[axis]);
}

float exact_scroll(const MinimapState& state, double place, int axis)
{
    const double pixels = place / 65536.0 / double(1 << state.shift);
    return float((axis == 0 ? pixels : -pixels) + state.offset[axis]);
}

bool same_scroll(const MinimapState& now, const MinimapState& then)
{
    if (!now.scrolls || !then.scrolls || now.shift != then.shift || now.placed != then.placed ||
        now.area != then.area || now.shifted) {
        return false;
    }
    for (int axis = 0; axis < 2; ++axis) {
        if (now.offset[axis] != then.offset[axis] || now.low[axis] != then.low[axis] ||
            now.high[axis] != then.high[axis]) {
            return false;
        }
    }
    return true;
}

}  // namespace

namespace hud_ui {

void minimap_marker(const uint32_t* packet, uint32_t length)
{
    g_in_minimap = false;
    MinimapState state;
    if ((packet[1] & 0xFF000000) != game_display::kMinimapBegin ||
        !ui_screens::read_state(state, packet + 2, length - 1)) {
        return;
    }
    g_minimap.take(state);
    const MinimapState& now = g_minimap.now();
    const MinimapState& then = g_minimap.before().drawer == now.drawer ? g_minimap.before() : now;
    g_in_minimap = true;
    g_minimap_slide = 0;
    std::fill(std::begin(g_map_move), std::end(g_map_move), 0.0f);
    std::fill(std::begin(g_arrow_move), std::end(g_arrow_move), 0.0f);
    if (!game_display::ui::frames_between()) {
        return;
    }
    const float t = game_display::ui::progress();
    g_minimap_slide = ui_screens::between(then.x, now.x, t) - now.x;
    if (!now.scrolls) {
        return;
    }
    // Across a walk-through exit or a new map it doesn't move between the frames, but keeps its exact place
    const bool carried = same_scroll(now, then);
    for (int axis = 0; axis < 2; ++axis) {
        const float whole = whole_scroll(now, now.player[axis], axis);
        const double from = carried ? then.player[axis] : now.player[axis], to = now.player[axis];
        const float exact = exact_scroll(now, from + (to - from) * t, axis);
        const float low = now.low[axis], high = now.high[axis];
        const float kept_whole = std::clamp(whole, low, high), kept_exact = std::clamp(exact, low, high);
        g_map_move[axis] = kept_whole - kept_exact;
        g_arrow_move[axis] = (exact - kept_exact) - (whole - kept_whole);
    }
}

void minimap_slide(const uint32_t* packet, float& x, float& y)
{
    if (!g_in_minimap || (packet[1] & 0xFF000000) == game_display::kMinimapEnd) {
        return;
    }
    const MinimapState& now = g_minimap.now();
    const uint32_t at = PacketPlace(packet);
    x = g_minimap_slide;
    y = 0;
    if (at >= now.map_first && at < now.map_end) {
        x += g_map_move[0];
        y += g_map_move[1];
    } else if (at >= now.arrow_first && at < now.arrow_end) {
        x += g_arrow_move[0];
        y += g_arrow_move[1];
    }
}

// SetDrawArea keeps the window's corners in video memory, so while the minimap lies partly left of the screen
// its window ends at the edge
void minimap_window(int x0, int x1, float offset, float& left, float& right)
{
    if (!g_in_minimap) {
        return;
    }
    const MinimapState& now = g_minimap.now();
    const int last = now.window_x + now.window_width - 1;
    if (now.window_width <= 0 || x0 != std::max(int(now.window_x), 0) || x1 != std::max(last, 0)) {
        return;
    }
    const float slid = float(now.window_x) + g_minimap_slide;
    left = std::max(slid, 0.0f) - offset;
    right = std::max(slid + float(now.window_width - 1), 0.0f) + 1 - offset;
}

}  // namespace hud_ui

extern "C" {

void BeginMinimapMotion(uint32_t* table_place, void (*drawer)(), int x)
{
    g_minimap_now = {};
    g_minimap_now.drawer = drawer;
    g_minimap_now.x = int16_t(x);
    g_minimap_place = table_place;
    g_place_before = *table_place;
    g_part_end = nullptr;
}

void MinimapDrawArea(int x, int width)
{
    if (g_minimap_place && g_minimap_now.window_width == 0) {
        g_minimap_now.window_x = int16_t(x);
        g_minimap_now.window_width = int16_t(width);
    }
}

void EndMinimapMotion(void)
{
    if (!g_minimap_place) {
        return;
    }
    uint32_t words[(sizeof(MinimapState) + 3) / 4] = {};
    std::memcpy(words, &g_minimap_now, sizeof(g_minimap_now));
    game_display::wrap_run(g_minimap_place, g_place_before, game_display::kMinimapBegin,
                           game_display::kMinimapEnd, words, std::size(words));
    g_minimap_place = nullptr;
}

void MinimapScroll(int shift, int offset_x, int offset_y, int low_x, int high_x, int low_y, int high_y)
{
    if (!g_minimap_place) {
        return;
    }
    g_minimap_now.scrolls = 1;
    g_minimap_now.shift = uint8_t(shift);
    g_minimap_now.offset[0] = int16_t(offset_x);
    g_minimap_now.offset[1] = int16_t(offset_y);
    g_minimap_now.low[0] = int16_t(low_x);
    g_minimap_now.high[0] = int16_t(high_x);
    g_minimap_now.low[1] = int16_t(low_y);
    g_minimap_now.high[1] = int16_t(high_y);
    g_minimap_now.player[0] = g_player.position.components.x.value;
    g_minimap_now.player[1] = g_player.position.components.z.value;
    g_minimap_now.placed = frame_interpolation::generation_of(&g_player);
    g_minimap_now.area = uint16_t(g_gameplayState.location.bytes.stage << 8 | g_gameplayState.location.bytes.area);
    g_minimap_now.shifted = frame_interpolation::area_shifted();
}

void EndMinimapPart(const void* packet)
{
    if (!g_minimap_place || !g_part_end) {
        return;
    }
    *g_part_end = PacketPlace(packet);
    g_part_end = nullptr;
}

void BeginMinimapPart(const void* packet, int arrow)
{
    if (!g_minimap_place) {
        return;
    }
    EndMinimapPart(packet);
    (arrow ? g_minimap_now.arrow_first : g_minimap_now.map_first) = PacketPlace(packet);
    g_part_end = arrow ? &g_minimap_now.arrow_end : &g_minimap_now.map_end;
}

}  // extern "C"

// MegaMan's arrow on the minimap, where DrawMapPlayerArrow would put its packets, its turn and corners exact
// between frames
namespace {

struct ArrowState {
    int16_t x = 0, y = 0;
    int16_t angle = 0;  // MegaMan's facing less his turn from it, in 4096ths of a turn
};

ui_screens::FrameStates<ArrowState> g_arrow;

void draw_arrow(const uint32_t* words, size_t count)
{
    if (!g_arrow.take_words(words, count)) {
        return;
    }
    const ArrowState& now = g_arrow.now();
    const ArrowState& then = g_arrow.before();
    const float t = game_display::ui::frames_between() ? game_display::ui::progress() : 1.0f;
    const int turned = ((then.angle - now.angle + 2048) & 4095) - 2048;
    const float angle = (float(now.angle) + float(turned) * (1 - t)) * float(portable_math::kGameAngleStep);
    const float c = float(portable_math::cos(angle)), s = float(portable_math::sin(angle));
    const float x = now.x + g_minimap_slide + g_arrow_move[0], y = now.y + g_arrow_move[1];
    constexpr float kCorners[3][2] = {{0, 192}, {-96, -160}, {96, -160}};
    float corners[6];
    for (int i = 0; i < 3; ++i) {
        corners[2 * i] = x + (c * kCorners[i][0] + s * kCorners[i][1]) / 32;
        corners[2 * i + 1] = y + (c * kCorners[i][1] - s * kCorners[i][0]) / 32;
    }
    game_display::ui::outlined_triangle(corners, {0xFFFF3F, 0xFF3F00, 0xFF3F00}, 0x804040);
}

}  // namespace

extern "C" uint32_t* DrawMinimapArrowUI(uint32_t* packet, int x, int y, int angle)
{
    if (!g_minimap_place) {
        return nullptr;
    }
    ArrowState state;
    state.x = int16_t(x);
    state.y = int16_t(y);
    state.angle = int16_t(angle & 4095);
    // 7 words, as long as the game's last arrow packet, since the races' minimap (DrawMinimapStage59To5B)
    // counts back 7 from the end
    constexpr uint32_t kWords = 6;
    static_assert(sizeof(state) <= (kWords - 1) * 4);
    uint32_t* const next = packet + 1 + kWords;
    packet[0] = PACKET_TAG(next, kWords);
    packet[1] = game_display::kUIMark | uint32_t(ui_screens::kHud) << 8 | uint32_t(kArrowPart);
    std::fill(packet + 2, next, 0u);
    std::memcpy(packet + 2, &state, sizeof(state));
    return next;
}

// The mission banner's letters (DrawMissionBanner), each going between its places in the two frames
namespace {

// g_sceneSpriteRecord's letters and their images, laid out as the game has them
struct BannerLetter {
    int16_t x, y, radius, angle;
};
struct BannerImage {
    int16_t x, y, unused[2];
    uint16_t texture;
    uint8_t width, height;
};

constexpr int kLetters = 32;

struct BannerState {
    int16_t count = 0;
    int8_t mode = 0;
    uint8_t see_through[kLetters] = {};  // a letter still moving in is drawn see-through
    uint32_t page = 0;
    int16_t x[kLetters] = {}, y[kLetters] = {};
    uint16_t texture[kLetters] = {};
    uint8_t width[kLetters] = {}, height[kLetters] = {};
};

ui_screens::FrameStates<BannerState> g_banner;

void draw_banner(const uint32_t* words, size_t count)
{
    if (!g_banner.take_words(words, count)) {
        return;
    }
    const BannerState& now = g_banner.now();
    const BannerState& before = g_banner.before();
    const BannerState& then = before.count == now.count && before.mode == now.mode ? before : now;
    const float t = game_display::ui::frames_between() ? game_display::ui::progress() : 1.0f;
    game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | (now.page & 0xFFFF));
    for (int i = 0; i < now.count && i < kLetters; ++i) {
        const float x = ui_screens::between(then.x[i], now.x[i], t), y = ui_screens::between(then.y[i], now.y[i], t);
        game_display::ui::sprite(x, y, now.texture[i] & 0xFF, now.texture[i] >> 8, now.width[i], now.height[i],
                                 now.page >> 16, COLOR_NEUTRAL, now.see_through[i] != 0);
    }
}

}  // namespace

extern "C" int DrawMissionBannerUI(const void* letters, const void* images, int count, int mode, uint32_t page,
                                   int x, int y)
{
    const auto* letter = static_cast<const BannerLetter*>(letters);
    const auto* image = static_cast<const BannerImage*>(images);
    BannerState state;
    state.count = int16_t(std::min(count, kLetters));
    state.mode = int8_t(mode);
    state.page = page;
    for (int i = 0; i < state.count; ++i) {
        state.x[i] = int16_t(letter[i].x + x);
        state.y[i] = int16_t(letter[i].y + y);
        state.see_through[i] = letter[i].radius != 0;
        state.texture[i] = image[i].texture;
        state.width[i] = image[i].width;
        state.height[i] = image[i].height;
    }
    ui_screens::link_mark(1, ui_screens::kHud, kBannerPart, &state, sizeof(state));
    return 1;
}

// The Parabola Gun's repair counter on the Nino roof (CountUpSixDigitCounter), its label and the top 4 of its 6 digits
namespace {

struct CounterState {
    int32_t value = 0;
    uint32_t color = 0;  // blue every few frames while the repairs go slowly or stop
};

void draw_counter(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    CounterState state;
    if (!ui_screens::read_state(state, words, count)) {
        return;
    }
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::texture_page(896, 0));
    for (int i = 0; i < 3; ++i) {
        const int16_t* corners = g_ninoRoofCounterLabelQuads[2 * i];
        const int16_t* texels = g_ninoRoofCounterLabelQuads[2 * i + 1];
        ui::stretched_sprite(corners[0], corners[1], corners[2], corners[3], texels[0], texels[1],
                             float(texels[2] - texels[0]), float(texels[3] - texels[1]), 0x3C38, state.color);
    }
    int remaining = state.value, divisor = 100000;
    for (int i = 0; i < 4; ++i) {
        ui::sprite(g_ninoRoofCounterDigitXs[i], 34, remaining / divisor * 8, 128, 8, 16, 0x3C38, state.color);
        remaining %= divisor;
        divisor /= 10;
    }
}

}  // namespace

extern "C" int DrawRepairCounterUI(int value, uint32_t color)
{
    const CounterState state{value, color};
    ui_screens::link_mark(2, ui_screens::kHud, kCounterPart, &state, sizeof(state));
    return 1;
}

// The races' speedometer (DrawScrollingSprite) and countdown (DrawTintedSprite), each going between its places
// in the two frames
namespace {

struct RaceSprite {
    int16_t x = 0, y = 0;
    int16_t bar = 0;          // the speedometer bar's length in pixels
    uint32_t image = 0;     // the countdown's texel (u, v) and palette, as the sprite command has them
    uint32_t generation = 0;  // of the game's sprite
};

ui_screens::FrameStates<RaceSprite> g_speed, g_countdown;

constexpr uint32_t kRaceDrawingMode = game_display::kDrawingMode | ps1_gpu::kDrawOnDisplay | ps1_gpu::kDither |
                                      ps1_gpu::kAddBlend | ps1_gpu::texture_page(384, 256);

// Where a race sprite lies in this frame, unless the game made it anew
void race_place(const ui_screens::FrameStates<RaceSprite>& states, float& x, float& y)
{
    const RaceSprite& now = states.now();
    const RaceSprite& then = states.before().generation == now.generation ? states.before() : now;
    const float t = game_display::ui::frames_between() ? game_display::ui::progress() : 1.0f;
    x = ui_screens::between(then.x, now.x, t);
    y = ui_screens::between(then.y, now.y, t);
}

void draw_speed(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    if (!g_speed.take_words(words, count)) {
        return;
    }
    float x, y;
    race_place(g_speed, x, y);
    const float t = ui::frames_between() ? ui::progress() : 1.0f;
    const float bar = ui_screens::between(g_speed.before().bar, g_speed.now().bar, t);
    ui::drawing_mode(kRaceDrawingMode);
    ui::sprite(x, y, 0, 88, 112, 40, 0x7DC8, COLOR_NEUTRAL);
    if (bar > 0) {
        ui::stretched_sprite(x + 8, y + 2, x + 8 + bar, y + 34, 0, 128, bar, 32, 0x7D48, COLOR_NEUTRAL);
    }
}

void draw_countdown(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    if (!g_countdown.take_words(words, count)) {
        return;
    }
    float x, y;
    race_place(g_countdown, x, y);
    const uint32_t image = g_countdown.now().image;
    ui::drawing_mode(kRaceDrawingMode);
    ui::sprite(x, y, int(image & 0xFF), int((image >> 8) & 0xFF), 96, 40, image >> 16, COLOR_NEUTRAL);
}

}  // namespace

extern "C" int DrawRaceSpeedUI(const void* sprite, int x, int y, int bar)
{
    const RaceSprite state{int16_t(x), int16_t(y), int16_t(std::max(bar, 0)), 0,
                           frame_interpolation::generation_of(sprite)};
    ui_screens::link_mark(2, ui_screens::kHud, kSpeedPart, &state, sizeof(state));
    return 1;
}

extern "C" int DrawRaceCountdownUI(const void* sprite, int x, int y, uint32_t image)
{
    const RaceSprite state{int16_t(x), int16_t(y), 0, image, frame_interpolation::generation_of(sprite)};
    ui_screens::link_mark(2, ui_screens::kHud, kCountdownPart, &state, sizeof(state));
    return 1;
}
