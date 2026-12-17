// The weapon development stat panel (WeaponDevelopmentMenu_DrawWeaponStats) and the preview of the weapon's
// model (DrawWeaponPreviewInset)
#include "game_platform/screens/ui_screens.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/game_prefix.h"

#include <cstdio>
#include <cstring>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "colors.h"
#include "menus.h"
#include "texture_pages.h"
#include "weapon.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

constexpr int kStatsPart = 1;
constexpr int kPreviewPart = 2;
constexpr int kBevelPart = 3;

struct StatsState {
    const void* menu = nullptr;
    int16_t x = 0, y = 0;
    uint8_t weapon = 0;
    int8_t preview_stat = -1;
    int16_t lengths[STAT_COUNT] = {};
    int16_t preview_length = 0;  // the previewed stat at its present level
    ui_screens::MaxLabel max_labels[STAT_COUNT] = {};
};

struct PreviewState {
    int16_t x = 0, y = 0;
};

struct BevelState {
    int16_t x = 0, y = 0, width = 0, height = 0;
};

ui_screens::FrameStates<StatsState> g_stats;

void draw_stats(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    if (!g_stats.take_words(words, count)) {
        return;
    }
    const StatsState& now = g_stats.now();
    const StatsState& then = g_stats.before().menu == now.menu && g_stats.before().weapon == now.weapon
                                 ? g_stats.before()
                                 : now;
    const float t = ui::progress();
    const float labels_x = float(now.x + 64), bars_x = labels_x + 32;
    ui::drawing_mode(game_display::kDrawingMode | INTERFACE_TEXTURE_PAGE);
    if (!now.weapon) {
        ui::sprite(labels_x, float(now.y + 8), 208, 128, 32, 40, 0x7F11, 0x505050);
    } else {
        for (int i = 0; i < STAT_COUNT; ++i) {
            const float y = float(now.y + 8 + i * 8);
            const bool previewed = i == now.preview_stat;
            const int row = previewed ? 184 : 168;
            const float length = ui_screens::between(float(then.lengths[i]), float(now.lengths[i]), t);
            ui_screens::draw_rating_bar(bars_x, y, length, 240, row);
            if (previewed) {
                ui_screens::draw_rating_bar(bars_x, y, float(now.preview_length), 240, 176);
            }
            ui_screens::draw_max_label(bars_x, y, now.max_labels[i], 208, 168);
            const uint32_t label = now.preview_stat >= 0 && !previewed ? 0x505050 : COLOR_NEUTRAL;
            ui::sprite(labels_x, y, 208, 128 + i * 8, 32, 8, 0x7F11, label);
        }
    }
    const float sx = labels_x - 58, sy = float(now.y + 4);
    const uint32_t blue[4] = {0x504028, 0x504028, 0x504028, 0x504028};
    ui::shaded_rectangle(sx, sy, sx + 48, sy + 48, blue);
}

void draw_preview(const uint32_t* words, size_t count)
{
    namespace ui = game_display::ui;
    PreviewState state;
    if (!ui_screens::read_state(state, words, count)) {
        return;
    }
    ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::k15BitColors | ps1_gpu::texture_page(768, 0));
    ui::sprite(state.x, state.y, 0, 128, 48, 48, 0x7F11, COLOR_NEUTRAL);
}

}  // namespace

namespace weapon_development_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    if (part == kStatsPart) {
        draw_stats(state, words);
    } else if (part == kPreviewPart) {
        draw_preview(state, words);
    } else if (BevelState bevel; part == kBevelPart && ui_screens::read_state(bevel, state, words)) {
        message_box_ui::draw_bevel_box(bevel.x, bevel.y, bevel.width, bevel.height);
    }
}

std::string describe(int part, const uint32_t*, size_t)
{
    return part == kStatsPart     ? "a weapon development stat panel, drawn at every frame"
           : part == kPreviewPart ? "a weapon development preview, drawn at every frame"
                                  : "a window (DrawBevelBox), drawn at every frame";
}

}  // namespace weapon_development_ui

extern "C" int DrawWeaponStatsUI(const void* menu, int x, int y, int weapon, const char* current, const char* maxima,
                                 int preview_stat, int unlimited_energy)
{
    const WeaponDevelopmentMenu& list = *static_cast<const WeaponDevelopmentMenu*>(menu);
    StatsState state;
    state.menu = menu;
    state.x = static_cast<int16_t>(x);
    state.y = static_cast<int16_t>(y);
    state.weapon = weapon >= 0;
    if (weapon >= 0) {
        state.preview_stat = static_cast<int8_t>(preview_stat);
        for (int i = 0; i < STAT_COUNT; ++i) {
            state.lengths[i] = static_cast<int16_t>(
                ui_screens::grown_length(list.statBars[i], list.previousStatBars[i], list.barGrowth));
            state.max_labels[i] = ui_screens::max_label(i, current[i], maxima[i], unlimited_energy != 0);
        }
        if (preview_stat >= 0) {
            state.preview_length = static_cast<int16_t>(unlimited_energy && preview_stat == STAT_ENERGY
                                                            ? ui_screens::kBarFull
                                                            : ui_screens::bar_length(current[preview_stat],
                                                                                     maxima[preview_stat]));
        }
    }
    ui_screens::link_mark(3, ui_screens::kWeaponDevelopment, kStatsPart, &state, sizeof(state));
    return 1;
}

extern "C" int DrawBevelBoxUI(int x, int y, int width, int height)
{
    BevelState state;
    state.x = static_cast<int16_t>(x);
    state.y = static_cast<int16_t>(y);
    state.width = static_cast<int16_t>(width);
    state.height = static_cast<int16_t>(height);
    ui_screens::link_mark(3, ui_screens::kWeaponDevelopment, kBevelPart, &state, sizeof(state));
    return 1;
}

extern "C" int DrawWeaponPreviewUI(int x, int y)
{
    PreviewState state;
    state.x = static_cast<int16_t>(x);
    state.y = static_cast<int16_t>(y);
    ui_screens::link_mark(2, ui_screens::kWeaponDevelopment, kPreviewPart, &state, sizeof(state));
    return 1;
}
