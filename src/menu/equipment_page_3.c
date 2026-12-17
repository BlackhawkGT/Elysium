#include "frame_counter.h"
#include "message_ids.h"
#include "ps1_libc.h"
#include "angles.h"
#include "controller.h"
#include "equipment_menu.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_data.h"
#include "menus.h"
#include "player.h"
#include "player_struct.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "sub_screen_tables.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "draw_env.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "message_data.h"
#include "menu_drawing.h"
#include "player_functions.h"
#include "scene_data.h"
#include "player_animation_weapon_tables.h"
#include "weapon.h"
#include "texture_pages.h"
#include "colors.h"
#include "item_life_menu.h"

/* 0x801DAE5C */
void SwitchHandAndSpecialWeapon(SubScreenMenu *menu)
{
    char choice;
    switch (menu->navigation.menu.subStep) {
        case 0:
            ResetMenuCursor(menu);
            menu->choicesSliding = 0;
            choice = g_equipmentPagePlayer->specialWeaponAllowed;
            menu->navigation.menu.subStep = 1;
            menu->savedCursor = choice;
            menu->cursor = choice;
            break;
        case 1:
            menu->listTop = 0;
            menu->listCursor = 0;
            MoveMenuCursor(menu, 3);
            if (menu->cursor == 0) {
                g_equipmentPagePlayer->specialWeaponAllowed = 0;
            } else {
                g_equipmentPagePlayer->specialWeaponAllowed = 1;
            }
            if ((g_controller0Pressed & CONFIRM_BUTTON) != 0)
                menu->navigation.menu.subStep = 2;
            break;
        case 2:
            SelectSpecialWeaponMode(g_equipmentPagePlayer->specialWeaponMode);
            ReturnToPreviousMenu(menu, 3);
            break;
        case 10:
            if (GetMessageBoxStatus(1) == 0) {
                menu->navigation.menu.subStep++;
            }
            break;
        case 11:
            menu->navigation.menu.subStep = 2;
            break;
    }
    DrawCurrentEquipment(menu, 128, 54, 2, 0x10701);
    DrawRatingBars(menu, 128, 114, g_equipmentPagePlayer->equippedSpecialWeapon,
                   RATING_BARS_SPECIAL_WEAPON | RATING_BARS_WEAPON_LEVELS);
    menu->cursor = menu->savedCursor;
}

/* 0x801DBCD0 */
void RunSortOrderMenu(SubScreenMenu *menu)
{
    short partCount;
    uint8_t firstValue;
    uint8_t secondValue;
    partCount = 0;
    firstValue = 1;
    secondValue = 0;
    switch (menu->navigation.menu.subStep) {
        case 0:
            ResetMenuCursor(menu);
            menu->navigation.menu.subStep = 1;
            break;
        case 1:
            MoveListCursor(menu);
            MoveMenuCursor(menu, 3);
            if (menu->confirmed == 1) {
                menu->navigation.menu.subStep = g_sortMenuSteps[menu->cursor];
                menu->navigation.menu.innerStep = 0;
            }
            break;
        case 2:
            ReturnToPreviousMenu(menu, 3);
            break;
        case 4:
        case 5:
        case 6:
        case 7: {
            short i;
            uint8_t swap;
            uint8_t *firstStats;
            uint8_t *secondStats;

            MoveMenuCursor(menu, 3);
            for (i = 0; i < 32; i++) {
                if (g_equipmentPagePlayer->ownedBusterParts[i] == 0) {
                    break;
                }
                partCount++;
            }
            for (; partCount >= 2; partCount--) {
                for (i = 0; i < partCount - 1; i++) {
                    firstStats = g_busterPartRatings[g_equipmentPagePlayer->ownedBusterParts[i]];
                    switch (menu->navigation.menu.subStep) {
                        case 4:
                            firstValue = firstStats[0];
                            break;
                        case 5:
                            firstValue = firstStats[1];
                            break;
                        case 6:
                            firstValue = firstStats[2];
                            break;
                        case 7:
                            firstValue = firstStats[3];
                            break;
                    }
                    secondStats = g_busterPartRatings[g_equipmentPagePlayer->ownedBusterParts[i + 1]];
                    switch (menu->navigation.menu.subStep) {
                        case 4:
                            secondValue = secondStats[0];
                            break;
                        case 5:
                            secondValue = secondStats[1];
                            break;
                        case 6:
                            secondValue = secondStats[2];
                            break;
                        case 7:
                            secondValue = secondStats[3];
                            break;
                    }
                    if (firstValue < secondValue) {
                        swap = g_equipmentPagePlayer->ownedBusterParts[i + 1];
                        g_equipmentPagePlayer->ownedBusterParts[i + 1] = g_equipmentPagePlayer->ownedBusterParts[i];
                        g_equipmentPagePlayer->ownedBusterParts[i] = swap;
                    }
                }
            }
            menu->navigation.menu.subStep = 1;
            break;
        }
    }
    DrawMenuChoices(menu, g_englishVersion ? g_sortOrderChoices : g_sortOrderChoicesJapanese, -1);
    DrawPartsList(menu, 128, 66, 6, 2, PARTS_LIST_CURSOR);
    DrawRatingBars(menu, 16, 122, g_menuList[menu->listCursor + menu->listTop], RATING_BARS_BUSTER_PART);
    menu->cursor = menu->savedCursor;
}

/* 0x801DD9D4 */
void DrawCurrentEquipment(SubScreenMenu *menu, short x, short y, short lineCount, uint32_t flags)
{
    short itemIds[4];
    uint8_t textColors[4];
    short itemCount;
    uint8_t layout;
    short i;
    uint8_t kind;
    uint8_t pulse;
    uint8_t brightness;
    IconPlacement *positions;
    uint32_t *packet;
    uint32_t *ot;

    layout = 0;
    memset(textColors, 0, sizeof(textColors));
    itemCount = 0;
    if (lineCount > 0) {
        if (flags & 0x80000000) {
            DrawMenuWindow(menu, x, y, 288, (lineCount + 1) / 2 * 16 + 8, 1);
        } else {
            DrawMenuWindow(menu, x, y, 176, lineCount * 16 + 8, 1);
        }
        kind = flags & 0xf;
        if (kind == 1) {
            layout = 4;
        } else {
            switch (kind) {
                case 3:
                    layout = 2;
                    break;
            }
            if ((flags & 0x700) != 0x700) {
                layout++;
            }
        }
        positions = &(g_englishVersion ? g_currentEquipmentTitleSprites : g_currentEquipmentTitleSpritesJapanese)[layout];
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[4];
        GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_TAG(packet + 2, 1);
        GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += 2;
        GPU_PACKET_FIELD(packet, SPRT, tag) = (*ot & 0xFFFFFF) | 0x4000000;
        GPU_PACKET_FIELD(packet, SPRT, r0) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
        GPU_PACKET_FIELD(packet, SPRT, x0) = ((uint32_t)(y - 3) << 16) | ((x + 8) & 0xFFFF);
        GPU_PACKET_FIELD(packet, SPRT, u0) = positions->v << 8 | EQUIPMENT_TITLE_PALETTE_BITS << 8 | positions->u;
        GPU_PACKET_FIELD(packet, SPRT, w) = (positions->w & 0xFFFF) | 0x80000;
        packet += 5;
        *ot = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
        switch (kind) {
            case 1:
                itemCount = 2;
                layout = 0;
                itemIds[0] = 0;
                if (g_equipmentPagePlayer->equippedSpecialWeapon != 0) {
                    itemIds[1] = g_equipmentPagePlayer->equippedSpecialWeapon;
                } else {
                    itemIds[1] = 0;
                }
                if (g_equipmentPagePlayer->specialWeaponAllowed != 0) {
                    textColors[0] |= 8;
                } else {
                    textColors[1] |= 8;
                }
                break;
            case 3:
                itemCount = 3;
                layout = 2;
                if ((signed char)g_equipmentPagePlayer->helmet != 0) {
                    itemIds[0] = (signed char)g_equipmentPagePlayer->helmet + 0x38;
                } else {
                    itemIds[0] = 0x102;
                }
                if (g_equipmentPagePlayer->armor != 0) {
                    itemIds[1] = g_equipmentPagePlayer->armor + 0x3c;
                } else {
                    itemIds[1] = 0x103;
                }
                if (g_equipmentPagePlayer->shoes != 0) {
                    itemIds[2] = g_equipmentPagePlayer->shoes + 0x48;
                } else {
                    itemIds[2] = 0x104;
                }
                break;
            case 2:
                if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ADAPTER_PLUG) == 0) {
                    itemCount = 2;
                    layout = 5;
                } else {
                    itemCount = 3;
                    layout = 7;
                }
                for (i = 0; i < itemCount; i++) {
                    if ((signed char)g_equipmentPagePlayer->busterParts[i] != 0) {
                        itemIds[i] = (signed char)g_equipmentPagePlayer->busterParts[i] + 0x14;
                    } else {
                        itemIds[i] = 0x101;
                    }
                }
                if (flags & 0x80000000) {
                    layout += 5;
                    if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_ADAPTER_PLUG) != 0) {
                        itemCount = 4;
                        itemIds[3] = ITEM_ADAPTER_PLUG;
                    }
                }
                break;
        }
        positions = &g_currentEquipmentIconSpots[layout];
        if (DrawCurrentEquipmentUI(menu, x, y, flags, itemCount, itemIds, textColors, positions)) { /* native UI */
            if ((flags & 0x700) == 0x700 && (flags & 0x10000) && itemIds[menu->cursor] >= 0) {
                OpenMessageBox(3, g_itemDescriptions,
                               itemIds[menu->cursor] >= 0x380 ? itemIds[menu->cursor] - 0x380 : itemIds[menu->cursor]);
            }
            return;
        } /* end of native UI */
        if ((flags & 0x700) == 0x700) {
            for (i = 0; i < itemCount; i++) {
                short xx, yy;

                xx = x + positions[i].u + 16;
                yy = y + positions[i].v + 2;
                if (itemIds[i] >= 0) {
                    ParseMessageScriptSegment((textColors[i] << 19) | ((yy & 0x1FF) << 10) | (xx & 0x3FF),
                                              (uint8_t *)g_itemNames,
                                              itemIds[i] >= 0x380 ? itemIds[i] - 0x380 : itemIds[i], 0x10);
                }
            }
            packet = g_nextPacket;
            ot = &g_currentDrawBuffer->orderingTable[4];
            for (i = 0; i < itemCount; i++) {
                short xx, yy;

                xx = x + positions[i].u;
                yy = y + positions[i].v;
                if (!(textColors[i] & 8)) {
                    GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = PACKET_LINK(packet + 2) | 0x1000000;
                    GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
                    GPU_PACKET_FIELD(packet + 2, SPRT, tag) = PACKET_LINK(packet + 6) | 0x3000000;
                    GPU_PACKET_FIELD(packet + 2, SPRT, r0) = 0x7c808080;
                    GPU_PACKET_FIELD(packet + 2, SPRT, x0) = (uint32_t)yy << 16 | (uint16_t)xx;
                    GPU_PACKET_FIELD(packet + 2, SPRT, u0) = g_itemIconTextures[positions[i].w];
                    packet += 6;
                }
            }
            if (flags & 0x10000) {
                short xx, yy;

                xx = x + positions[menu->cursor].u + 15;
                yy = y + positions[menu->cursor].v + 1;
                pulse = g_frameCounter >> 1 & 0x1f;
                if (pulse <= 16) {
                    brightness = pulse * 8 + 127;
                } else {
                    brightness = ~((pulse - 16) * 8);
                }
                GPU_PACKET_FIELD(packet, TILE, tag) = PACKET_LINK(packet + 4) | 0x3000000;
                GPU_PACKET_FIELD(packet, TILE, r0) = brightness | 0x60000000;
                GPU_PACKET_FIELD(packet, TILE, x0) = (uint32_t)yy << 16 | (uint16_t)xx;
                GPU_PACKET_FIELD(packet, TILE, w) = 0xE007A;
                packet += 4;
                if (itemIds[menu->cursor] >= 0) {
                    OpenMessageBox(3, g_itemDescriptions,
                                   itemIds[menu->cursor] >= 0x380 ? itemIds[menu->cursor] - 0x380
                                                                  : itemIds[menu->cursor]);
                }
            }
            GPU_PACKET_FIELD(packet, DR_TPAGE, tag) = (*ot & 0xFFFFFF) | 0x1000000;
            GPU_PACKET_FIELD(packet, DR_TPAGE, code) = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
            *ot = PACKET_LINK(g_nextPacket);
            packet += 2;
            g_nextPacket = packet;
            return;
        }
        for (i = 0; i < itemCount; i++) {
            if ((flags >> i) & 0x100) {
                break;
            }
        }
        if (i != itemCount) {
            short xx, yy;

            xx = x + 24;
            yy = y + 6;
            if (itemIds[i] >= 0) {
                ParseMessageScriptSegment((textColors[i] << 19) | ((yy & 0x1FF) << 10) | (xx & 0x3FF),
                                          (uint8_t *)g_itemNames, itemIds[i] >= 0x380 ? itemIds[i] - 0x380 : itemIds[i],
                                          0x10);
            }
            packet = g_nextPacket;
            ot = &g_currentDrawBuffer->orderingTable[4];
            packet[0] = PACKET_LINK(packet + 2) | 0x1000000;
            packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
            packet[2] = (*ot & 0xffffff) | 0x3000000;
            packet[3] = 0x7c808080;
            xx = x + 8;
            yy = y + 4;
            packet[4] = (uint32_t)yy << 16 | (xx & 0xffff);
            packet[5] = g_itemIconTextures[positions[i].w];
            *ot = PACKET_LINK(g_nextPacket);
            packet += 6;
            g_nextPacket = packet;
        }
    }
}

/* 0x801DD030 */
void DrawRatingBars(SubScreenMenu *menu, short x, short y, short weapon, uint32_t flags)
{
    signed char barLengths[5];
    signed char levels[5];
    signed char maxLevels[5];
    uint8_t *stats = 0;
    uint32_t *packet;
    uint32_t *ot;
    short i;
    short barCount;
    short barLength;
    short barDifference;
    short barX;
    short barY;
    signed char infiniteEnergy;
    uint32_t color;
    uint8_t barU, barV, capU, capV;
    RatingBarLabelSprite *sprite;
    short sx, sy;
    int infiniteEnergyBadgeOffset;
    short barRight, barBottom;

    color = COLOR_NEUTRAL;
    infiniteEnergy = 0;
    if (flags & RATING_BARS_SPECIAL_WEAPON) {
        ShowSpecialWeaponModel(menu, (uint8_t)weapon);
        DrawMenuWindow(menu, x, y, 176, 56, 1);
        barCount = 5;
        maxLevels[0] = g_weaponMaxLevels[weapon - WEAPON_CRUSHER].attack;
        maxLevels[1] = g_weaponMaxLevels[weapon - WEAPON_CRUSHER].energy;
        maxLevels[2] = g_weaponMaxLevels[weapon - WEAPON_CRUSHER].range;
        x += 64;
        maxLevels[3] = g_weaponMaxLevels[weapon - WEAPON_CRUSHER].rapid;
        maxLevels[4] = g_weaponMaxLevels[weapon - WEAPON_CRUSHER].special;
        infiniteEnergy = GetWeaponEnergy(g_equipmentPagePlayer, weapon) == 0x7fff;
    } else {
        DrawMenuWindow(menu, x, y, 104, 48, 1);
        barCount = 4;
        for (i = 0; i < 5; i++) {
            maxLevels[i] = 7;
        }
    }
    x += 4;
    if ((flags & 0xf) == RATING_BARS_BUSTER_PART) {
        stats = g_busterPartRatings[weapon];
    } else if (weapon != 0) {
        stats = g_equipmentPagePlayer->weaponLevels[weapon];
    }
    if (stats != 0) {
        packet = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[4];
        GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 2) | 0x1000000;
        ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += 2;
        levels[0] = stats[0];
        levels[1] = stats[1];
        levels[2] = stats[2];
        levels[3] = stats[3];
        levels[4] = stats[4];
        for (i = 0; i < 5; i++) {
            if (maxLevels[i] != 0) {
                barLengths[i] = (levels[i] * 56) / maxLevels[i];
            } else {
                barLengths[i] = 0;
            }
        }
        if (infiniteEnergy)
            barLengths[1] = 56;
        if (menu->barGrowth != 0) {
            menu->barGrowth++;
        }
        for (i = 0; i < 5; i++) {
            if (menu->barLengths[i] != barLengths[i]) {
                for (i = 0; i < 5; i++) {
                    menu->oldBarLengths[i] = menu->barLengths[i];
                    menu->barLengths[i] = barLengths[i];
                }
                menu->barGrowth = 1;
                break;
            }
        }
        if (menu->barGrowth >= 3) {
            menu->barGrowth = 0;
            for (i = 0; i < 5; i++) {
                menu->oldBarLengths[i] = menu->barLengths[i];
            }
        }
        if (DrawRatingBarsUI(menu, x, y, barCount, flags, (const char *)levels, (const char *)maxLevels, /* native UI */
                             infiniteEnergy)) /* native UI */
            return; /* native UI */
        barX = x + 32;
        barY = y + 8;
        for (i = 0; i < barCount; i++) {
            infiniteEnergyBadgeOffset = 22;
            barDifference = menu->barLengths[i] - menu->oldBarLengths[i];
            barLength = menu->barLengths[i] - (barDifference >> menu->barGrowth);
            if (flags & RATING_BARS_SAVED_BUSTER) {
                barU = 176;
                barV = 80;
                capU = 184;
                capV = 80;
            } else {
                barU = 176;
                barV = 64;
                capU = 184;
                capV = 64;
            }
            GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 10) | 0x9000000;
            GPU_PACKET_FIELD(packet, P_TAG, r0) = color | 0x2c000000;
            ((POLY_FT4 *)packet)->clut = 0x7f11;
            ((POLY_FT4 *)packet)->tpage = SUB_SCREEN_TEXTURE_PAGE;
            ((POLY_FT4 *)packet)->x0 = barX;
            ((POLY_FT4 *)packet)->y0 = barY;
            ((POLY_FT4 *)packet)->x1 = barX + barLength;
            ((POLY_FT4 *)packet)->y1 = barY;
            ((POLY_FT4 *)packet)->x2 = barX;
            ((POLY_FT4 *)packet)->y2 = barY + 8;
            ((POLY_FT4 *)packet)->x3 = barX + barLength;
            ((POLY_FT4 *)packet)->y3 = barY + 8;
            ((POLY_FT4 *)packet)->u0 = barU;
            ((POLY_FT4 *)packet)->v0 = barV;
            ((POLY_FT4 *)packet)->u1 = barU + 1;
            ((POLY_FT4 *)packet)->v1 = barV;
            ((POLY_FT4 *)packet)->u2 = barU;
            ((POLY_FT4 *)packet)->v2 = barV + 8;
            ((POLY_FT4 *)packet)->u3 = barU + 1;
            ((POLY_FT4 *)packet)->v3 = barV + 8;
            packet += GPU_PACKET_WORDS(POLY_FT4);
            GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 5) | 0x4000000;
            GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
            GPU_PACKET_FIELD(packet, SPRT, x0) = (barY << 16) | ((barX + barLength) & 0xffff);
            GPU_PACKET_FIELD(packet, SPRT, u0) = (capV << 8) | 0x7f110000 | capU;
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(8, 8);
            packet += GPU_PACKET_WORDS(SPRT);
            if (!(flags & RATING_BARS_SAVED_BUSTER) && levels[i] == maxLevels[i]) {
                if (i == 1 && infiniteEnergy) {
                    GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 5) | 0x4000000;
                    GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
                    GPU_PACKET_FIELD(packet, SPRT, x0) = (barY << 16) | ((barX + infiniteEnergyBadgeOffset) & 0xffff);
                    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f117090;
                    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(16, 8);
                    packet += GPU_PACKET_WORDS(SPRT);
                } else if (maxLevels[i] != 0) {
                    GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 5) | 0x4000000;
                    GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
                    GPU_PACKET_FIELD(packet, SPRT, x0) = (barY << 16) | ((barX + 18) & 0xffff);
                    GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f117890;
                    GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(24, 8);
                    packet += GPU_PACKET_WORDS(SPRT);
                }
            }
            barY += 8;
        }
        if (flags & RATING_BARS_SAVED_BUSTER) {
            levels[0] = menu->savedBusterStats[0];
            levels[1] = menu->savedBusterStats[1];
            levels[2] = menu->savedBusterStats[2];
            levels[3] = menu->savedBusterStats[3];
            barY = y + 8;
            for (i = 0; i < 4; i++) {
                if (maxLevels[i] != 0) {
                    barLength = (levels[i] * 56) / maxLevels[i];
                } else {
                    barLength = 0;
                }
                GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 10) | 0x9000000;
                GPU_PACKET_FIELD(packet, P_TAG, r0) = color | 0x2c000000;
                ((POLY_FT4 *)packet)->clut = 0x7f11;
                ((POLY_FT4 *)packet)->tpage = SUB_SCREEN_TEXTURE_PAGE;
                barRight = barX + barLength;
                barBottom = barY + 8;
                /* Any split of the corner stores around this block compiles the same here. */
                do {
                    ((POLY_FT4 *)packet)->x0 = barX;
                    ((POLY_FT4 *)packet)->y0 = barY;
                    ((POLY_FT4 *)packet)->x1 = barRight;
                    ((POLY_FT4 *)packet)->y1 = barY;
                    ((POLY_FT4 *)packet)->x2 = barX;
                    ((POLY_FT4 *)packet)->y2 = barBottom;
                    ((POLY_FT4 *)packet)->x3 = barRight;
                    ((POLY_FT4 *)packet)->y3 = barBottom;
                } while (0);
                ((POLY_FT4 *)packet)->u0 = 176;
                ((POLY_FT4 *)packet)->v0 = 72;
                ((POLY_FT4 *)packet)->u1 = 177;
                ((POLY_FT4 *)packet)->v1 = 72;
                ((POLY_FT4 *)packet)->u2 = 176;
                ((POLY_FT4 *)packet)->v2 = 80;
                ((POLY_FT4 *)packet)->u3 = 177;
                ((POLY_FT4 *)packet)->v3 = 80;
                packet += GPU_PACKET_WORDS(POLY_FT4);
                GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 5) | 0x4000000;
                GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
                GPU_PACKET_FIELD(packet, SPRT, x0) = (barY << 16) | ((barX + barLength) & 0xffff);
                GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f1148b8;
                GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(8, 8);
                packet += GPU_PACKET_WORDS(SPRT);
                barY += 8;
            }
        }
        if (flags & RATING_BARS_SPECIAL_WEAPON) {
            sx = x - 58;
            sy = y + 4;
            sprite = g_ratingBarLabelSprites;
            for (i = 0; i < 9; i++, sprite++) {
                GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(packet + 5) | 0x4000000;
                GPU_PACKET_FIELD(packet, P_TAG, r0) = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
                GPU_PACKET_FIELD(packet, SPRT, x0) = ((sy + sprite->y) << 16) | (sx + sprite->x);
                GPU_PACKET_FIELD(packet, SPRT, u0) = sprite->uv;
                GPU_PACKET_FIELD(packet, SPRT, w) = sprite->wh;
                packet += GPU_PACKET_WORDS(SPRT);
            }
            GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(PACKET_AT(*ot & 0xffffff)) | 0x4000000;
            GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
            GPU_PACKET_FIELD(packet, SPRT, x0) = ((short)(y + 8) << 16) | (x & 0xffff);
            GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f114090;
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(32, 40);
            packet += GPU_PACKET_WORDS(SPRT);
        } else {
            GPU_PACKET_FIELD(packet, P_TAG, tag) = PACKET_LINK(PACKET_AT(*ot & 0xffffff)) | 0x4000000;
            GPU_PACKET_FIELD(packet, P_TAG, r0) = color | GPU_SPRITE_COLOR;
            GPU_PACKET_FIELD(packet, SPRT, x0) = ((short)(y + 8) << 16) | (x & 0xffff);
            GPU_PACKET_FIELD(packet, SPRT, u0) = 0x7f114090;
            GPU_PACKET_FIELD(packet, SPRT, w) = GPU_WH(32, 32);
            packet += GPU_PACKET_WORDS(SPRT);
        }
        *ot = PACKET_LINK(g_nextPacket);
        g_nextPacket = packet;
    } else {
        OpenMessageBox(2, g_specialWeaponStatusMessages, MESSAGE_SPECIAL_WEAPON_LIFT_CONTROLS);
        for (i = 0; i < 5; i++) {
            menu->barLengths[i] = 0;
            menu->oldBarLengths[i] = 0;
        }
    }
}
