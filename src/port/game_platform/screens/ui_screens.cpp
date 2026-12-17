#include "game_platform/screens/ui_screens.h"

#include "game_platform/game_prefix.h"
#include "game_platform/screens/menu_look.h"

#include <cstring>
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "colors.h"
#include "items_page.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "shop_menu.h"
#include "weapon.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace ui_screens {

namespace {

// Runs one of the game's functions that draw an item's sprite into layer 3, and gives the sprite's image, which
// follows its draw mode packet and its tag, color and place
template <class Draw>
uint32_t drawn_icon(Draw draw)
{
    constexpr int kImageWord = 5;
    uint32_t* const packet = g_nextPacket;
    uint32_t& layer = *menu_look::layer(3);
    const uint32_t linked = layer;
    const uint32_t icon = draw() ? packet[kImageWord] : 0;
    g_nextPacket = packet;
    layer = linked;
    return icon;
}

}  // namespace

uint32_t item_icon(int item)
{
    return drawn_icon([item] { return DrawItemIcon(0, 0, short(item), 0) != 0; });
}

uint32_t shop_item_icon(int item)
{
    return drawn_icon([item] {
        DrawShopItemIcon(0, 0, short(item));
        return true;
    });
}

void draw(const uint32_t* mark, uint32_t length)
{
    const uint32_t which = mark[1] & 0xFFFF;
    switch (which >> 8) {
    case kTitle:
        title_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kSubScreen:
        sub_screen_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kMessageBoxes:
        message_box_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kList:
        list_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kWeaponDevelopment:
        weapon_development_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kHud:
        hud_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    case kScreenEffects:
        screen_effects_ui::draw(int(which & 0xFF), mark + 2, length - 1);
        break;
    }
}

std::string describe(const uint32_t* mark, uint32_t length)
{
    const uint32_t which = mark[1] & 0xFFFF;
    switch (which >> 8) {
    case kTitle:
        return title_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kSubScreen:
        return sub_screen_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kMessageBoxes:
        return message_box_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kList:
        return list_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kWeaponDevelopment:
        return weapon_development_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kHud:
        return hud_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    case kScreenEffects:
        return screen_effects_ui::describe(int(which & 0xFF), mark + 2, length - 1);
    }
    return "a screen drawn at every frame from the game's state, of an unknown kind";
}

uint16_t buttons()
{
    return title_ui::buttons() | sub_screen_ui::buttons();
}

void link_mark(int layer, Screen screen, int part, const void* state, size_t size)
{
    const uint32_t words = 1 + uint32_t((size + 3) / 4);
    uint32_t* const packet = g_nextPacket;
    g_nextPacket += 1 + words;
    packet[words] = 0;
    packet[1] = game_display::kUIMark | uint32_t(screen) << 8 | uint32_t(part & 0xFF);
    std::memcpy(packet + 2, state, size);
    uint32_t* const table_place = menu_look::layer(layer);
    setlen(packet, words);
    addPrim(table_place, packet);
}

float hand_sway(const int8_t (&steps)[16], uint16_t counter, float progress)
{
    if (!game_display::ui::frames_between()) {
        return float(steps[(counter >> 1) & 15]);
    }
    const float phase = counter_between(counter, progress) / 2, whole = std::floor(phase), part = phase - whole;
    const int i = int(whole) & 15;
    return float(steps[i]) + float(steps[(i + 1) & 15] - steps[i]) * part;
}

int bar_length(int level, int max_level)
{
    return max_level != 0 ? level * kBarFull / max_level : 0;
}

int grown_length(int length, int before, int growth)
{
    return length - ((length - before) >> growth);
}

MaxLabel max_label(int stat, int level, int max_level, bool unlimited_energy)
{
    if (level != max_level) {
        return MaxLabel::kNone;
    }
    return stat == STAT_ENERGY && unlimited_energy ? MaxLabel::kUnlimited
           : max_level != 0                        ? MaxLabel::kMax
                                                   : MaxLabel::kNone;
}

void draw_rating_bar(float x, float y, float length, int u, int v)
{
    game_display::ui::stretched_sprite(x, y, x + length, y + 8, u, v, 1, 8, 0x7F11, COLOR_NEUTRAL);
    game_display::ui::sprite(x + length, y, u + 8, v, 8, 8, 0x7F11, COLOR_NEUTRAL);
}

void draw_max_label(float x, float y, MaxLabel label, int u, int v)
{
    if (label == MaxLabel::kUnlimited) {
        game_display::ui::sprite(x + 22, y, u, v, 16, 8, 0x7F11, COLOR_NEUTRAL);
    } else if (label == MaxLabel::kMax) {
        game_display::ui::sprite(x + 18, y, u, v + 8, 24, 8, 0x7F11, COLOR_NEUTRAL);
    }
}

}  // namespace ui_screens
