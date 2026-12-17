#include "frame_counter.h"
#include "message_ids.h"
#include "ps1_libgpu.h"
#include "game_functions.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "colors.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "weapon_development_scene.h"
#include "flutter_weapon_stats.h"
#include "gpu_primitives.h"
#include "main_draw_commands.h"
#include "menu_drawing_data.h"
#include "draw_env.h"
#include "libgpu.h"
#include "sub_screen_page.h"
#include "map_window_drawing.h"
#include "gameplay_state.h"
#include "flutter_event_74_steps.h"
#include "save_state_views.h"
#include "texture_pages.h"

/* 0x800EB314 */
void WeaponDevelopmentMenu_RunUpgradePage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    g_weaponDevelopmentMenuUpgradeSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 56, 3, 0);
}

/* 0x800EABE4 */
void WeaponDevelopmentMenu_PickOffer(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    int result;
    switch (menu->progress.menu.pageStep) {
        case 0:
            if (menu->preview != 0) {
                RemoveActor(menu->preview);
                menu->preview = 0;
            }
            ResetMessageBox(0, 0);
            ResetMessageBox(4, 0);
            menu->offerMessage = -1;
            switch (g_upgradeCostLevel) {
                case 0:
                    if (IsGameFlagSet(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_0) == 0) {
                        menu->offerMessage = 0x1a;
                    }
                    break;
                case 1:
                    if (IsGameFlagSet(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_1) == 0) {
                        if (IsGameFlagSet(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_0) != 0) {
                            menu->offerMessage = 0x1b;
                        } else {
                            if (IsGameFlagSet(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_2) != 0) {
                                menu->offerMessage = 0x1c;
                            } else {
                                menu->offerMessage = 0;
                            }
                        }
                    }
                    break;
                case 2:
                    if (IsGameFlagSet(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_2) == 0) {
                        menu->offerMessage = 0x1d;
                    }
                    break;
            }
            if (menu->offerMessage < 0) {
                menu->progress.menu.pageStep = 3;
                return;
            }
            ClearGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_0);
            ClearGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_1);
            ClearGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_2);
            switch (g_upgradeCostLevel) {
                case 0:
                    SetGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_0);
                    break;
                case 1:
                    SetGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_1);
                    break;
                case 2:
                    SetGameFlag(FLAG_ROLL_EXPLAINED_PRICE_LEVEL_2);
                    break;
            }
            if (menu->offerMessage != 0) {
                menu->progress.menu.pageStep++;
                return;
            }
            menu->progress.menu.pageStep = 3;
            return;
        case 1:
            result = OpenMessageBox(4, g_weaponDevelopmentMessages, menu->offerMessage);
            if (result == -1) {
                return;
            }
            menu->progress.menu.pageStep++;
        case 2:
            if (GetMessageBoxStatus(4) == 0) {
                menu->progress.menu.pageStep++;
            }
            return;
        case 3:
            result = OpenMessageBox(0, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_GREETING);
            if (result == -1) {
                return;
            }
            menu->progress.menu.pageStep++;
        case 4:
            result = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_MAIN_MENU);
            if (result == -1) {
                return;
            }
            menu->progress.menu.pageStep++;
        case 5:
            if (GetMessageBoxStatus(4) == 0) {
                switch (g_messageGlobalFlagsUpper16 & 0xf) {
                    case 0:
                        menu->progress.steps = 1;
                        ResetMessageBox(0, 0);
                        return;
                    case 1:
                        menu->progress.steps = 2;
                        ResetMessageBox(0, 0);
                        return;
                    case 2:
                        menu->progress.steps = 3;
                        ResetMessageBox(0, 0);
                        return;
                    case 3:
                    case 4:
                        EVENT_START_STEP(scene, 2);
                }
                ResetMessageBox(0, 0);
            }
            break;
    }
}

/* 0x800EE790 */
void FlutterWeaponDevelopmentEvent_SpawnActor(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cuePhase == 0) {
        SpawnEventEntity(g_flutterWeaponDevelopmentSpawn);
        player->controlLock = 0x40;
        player->flags &= ~ENTITY_VISIBLE;
        scene->cuePhase++;
    }
    if ((signed char)g_screenFadeDirection == 0) {
        scene->cuePhase = 0;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EBBC8 */
void WeaponDevelopmentMenu_RunCombinePage(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    short item;
    uint32_t messageBoxStatus;
    g_weaponDevelopmentMenuCombineSteps[menu->progress.menu.pageStep](scene, menu);
    WeaponDevelopmentMenu_DrawItemList(menu, 16, 64, 6, 1);
    messageBoxStatus = GetMessageBoxStatus(1);
    if ((messageBoxStatus & 4) != 0 && menu->rows.bytes.cursorRow != 0xff && (item = menu->combineItem) >= 0) {
        OpenMessageBox(2, g_itemDescriptions,
                       item >= ITEM_FLAG_BASE ? (short)(menu->combineItem - ITEM_FLAG_BASE) : item);
    }
}

/* 0x800EDE50 */
void WeaponDevelopmentMenu_ShowWeaponModel(WeaponDevelopmentMenu *menu, uint8_t weapon)
{
    Actor *preview;
    Camera *camera = &g_cameraState;
    int x, y, z;
    if (weapon != menu->previewModel) {
        preview = menu->preview;
        if (preview != 0 && (signed char)preview->flags != 0) {
            RemoveActor(preview);
        }
        preview = 0;
        if (weapon != 0) {
            preview = CreateActor();
            if (preview != 0) {
                preview->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                preview->type = 0x65;
                preview->variant = weapon - 1;
                preview->position.components.x.value = 0;
                preview->position.components.y.value = 0;
                preview->position.components.z.value = 0;
                preview->rotation.pitch = 512;
                preview->rotation.heading = (camera->rotation.angles.yaw + ANGLE_90) & ANGLE_MASK;
                preview->rotation.roll = 0;
            }
        }
        menu->previewModel = weapon;
        menu->preview = preview;
    }
    if ((weapon != 0) && (menu->preview != 0)) {
        LongVector rotated;
        x = g_weaponPreviewPositions[weapon].x * 16;
        y = g_weaponPreviewPositions[weapon].y * 16;
        z = g_weaponPreviewPositions[weapon].z * 16;
        rotated = RotateVectorYXZ((EntityRotation *)&camera->rotation, x, y, z);
        menu->preview->position.components.x.parts.units = (rotated.x >> 16) + camera->position.x;
        menu->preview->position.components.y.parts.units = (rotated.y >> 16) + camera->position.y;
        menu->preview->position.components.z.parts.units = (rotated.z >> 16) + camera->position.z;
    }
}

/* 0x800EE37C */
void StartFlutterWeaponDevelopmentEvent(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    WeaponDevelopmentMenu *menu = &g_flutterWeaponDevelopmentMenu;
    signed char *transitionState;
    switch (scene->phase) {
        case 0:
            ResetAllMessageBoxes(1);
            SetMessageGlobalModeFlags(3);
            player->controlLock = 0;
            player->invincible = 0;
            g_dialogueEvent.active = 0;
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            ZeroWordRange(menu, LAST_WORD(menu->preview));
            menu->previewModel = -1;
            menu->preview = 0;
            menu->savedSpecialWeapon = player->equippedSpecialWeapon;
            menu->savedPlayerPosition[0] = player->position.components.x.parts.units;
            menu->savedPlayerPosition[1] = player->position.components.y.parts.units;
            menu->savedPlayerPosition[2] = player->position.components.z.parts.units;
            menu->savedPlayerHeading = player->rotation.heading;
            g_stageEntities.body->spawn.settings.spawnSetting2 |= 0x80;
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() != 0) {
                break;
            }
            transition->state = 1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 4;
            transition->area = 2;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 256;
            transition->angle = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            scene->phase++;
        case 2:
            transitionState = &transition->state;
            if (*transitionState == 2) {
                (*transitionState)++;
                scene->phase++;
            }
            break;
        case 3:
            if (transition->state == 0) {
                StartScreenFade(FADE_WIPE_FROM_LEFT, 0);
                BeginEventSceneTimeline(g_flutterWeaponDevelopmentCameraScript, g_flutterWeaponDevelopmentTimeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F3A14 */
WeaponDevelopmentMenuStep g_weaponDevelopmentMenuUpgradeSteps[3] = { WeaponDevelopmentMenu_BrowseUpgrades,
                                                                     WeaponDevelopmentMenu_ChooseUpgradeLevel,
                                                                     WeaponDevelopmentMenu_BuyUpgrade };

/* JP 0x800EB19C; US 0x800EB074 */
void WeaponDevelopmentMenu_ReadChoice(EventScene *scene, WeaponDevelopmentMenu *menu)
{
    uint32_t choice;
    int openResult;
    int savedWeapon;
    switch (menu->progress.menu.phases.bytes.phase) {
        case 0:
            ResetMessageBox(4, 0);
            menu->progress.menu.phases.bytes.phase++;
        case 1:
            g_messageBoxes[4].itemValue = menu->weaponItem;
            openResult = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CONFIRM);
            if (openResult == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 2:
            if (GetMessageBoxStatus(4) == 0) {
                choice = g_messageGlobalFlagsUpper16 & 0xf;
                if (choice == 0) {
                    menu->progress.menu.phases.bytes.phase = 10;
                    return;
                }
                if (choice <= 2) {
                    menu->progress.menu.pageStep = 0;
                    menu->progress.menu.phases.bytes.phase = 3;
                    return;
                }
            }
            break;
        case 10:
            ResetMessageBox(4, 0);
            savedWeapon = (char)menu->weaponItem - 0x80;
            menu->savedSpecialWeapon = savedWeapon;
            menu->progress.menu.phases.bytes.phase++;
        case 11:
            openResult = OpenMessageBox(4, g_weaponDevelopmentMessages, MESSAGE_WEAPON_DEVELOPMENT_CHANGE_DONE);
            if (openResult == -1)
                break;
            menu->progress.menu.phases.bytes.phase++;
        case 12:
            if (GetMessageBoxStatus(4) == 0) {
                ResetMessageBox(0, 0);
                ResetMessageBox(1, 0);
                menu->progress.steps = 0;
            }
            break;
    }
}

/* 0x800ED5C8 */
void DrawBevelBox(int x, int y, int w, int h, int z)
{
    uint32_t *ot;
    ScreenPoint corners[9];
    MessageBorderColors borderColors;
    uint32_t *packet;
    uint32_t i;
    uint32_t j;
    if (DrawBevelBoxUI(x, y, w, h)) /* native UI */
        return; /* native UI */
    borderColors = g_bevelBoxBorderColors;
    corners[8].x = x + (w >> 1);
    corners[8].y = y + (h >> 1);
    corners[0].x = corners[7].x = x;
    corners[1].x = corners[6].x = x + 2;
    corners[2].x = corners[5].x = x + w - 2;
    corners[3].x = corners[4].x = x + w;
    corners[0].y = corners[3].y = y + 2;
    corners[1].y = corners[2].y = y;
    corners[4].y = corners[7].y = y + h - 2;
    corners[5].y = corners[6].y = y + h;
    ot = &g_currentDrawBuffer->orderingTable[3];
    packet = g_nextPacket;
    SetDrawArea((DR_AREA *)packet, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 1, 0);
    packet += 2;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 8; i++) {
            packet[0] = PACKET_TAG(packet + 7, 6);
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 0) = 0x32301818;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = 0x301818;
            PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0xc0808;
            PRIM_XY((POLY_G3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((POLY_G3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((POLY_G3 *)packet, 2) = *(uint32_t *)&corners[8];
            packet += 7;
        }
    }
    corners[0].x--;
    corners[1].x--;
    corners[6].x--;
    corners[7].x--;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 8; i += 2) {
            packet[0] = PACKET_TAG(packet + 6, 5);
            PRIM_RGBC((LINE_F3 *)packet) = borderColors.colors[j] | 0x48000000;
            PRIM_XY((LINE_F3 *)packet, 0) = *(uint32_t *)&corners[i];
            PRIM_XY((LINE_F3 *)packet, 1) = *(uint32_t *)&corners[(i + 1) & 7];
            PRIM_XY((LINE_F3 *)packet, 2) = *(uint32_t *)&corners[(i + 2) & 7];
            ((LINE_F3 *)packet)->pad = 0x55555555;
            packet += 6;
        }
        corners[0].x--;
        corners[7].x--;
        corners[3].x++;
        corners[4].x++;
        corners[1].y--;
        corners[2].y--;
        corners[5].y++;
        corners[6].y++;
    }
    *(packet - 6) = *ot | 0x5000000;
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}

/* 0x800EE1D8 */
void WeaponDevelopment_RedrawLastFrame(void)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    uint32_t *packet;
    uint32_t *ot;
    short pageY;

    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    *packet = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
    ((DR_MODE *)packet)->code[0] = 0xe6000001;
    ((DR_MODE *)packet)->code[1] = 0;
    packet += GPU_PACKET_WORDS(DR_MODE);
    pageY = g_screenModeDrawAreas[g_screenMode][1 - g_drawBufferIndex].rectangle.y & 0x100;
    ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE((pageY >> 4) | 0x100, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(0, 0);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0);
    PRIM_WH((SPRT *)packet) = GPU_WH(256, 240);
    packet += GPU_PACKET_WORDS(SPRT);
    ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_TPAGE), 1);
    ((DR_TPAGE *)packet)->code[0] = GPU_DRAW_MODE((pageY >> 4) | 0x104, 0, 0);
    packet += GPU_PACKET_WORDS(DR_TPAGE);
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
    PRIM_RGBC((SPRT *)packet) = 0x64808080;
    PRIM_XY((SPRT *)packet, 0) = GPU_XY(256, 0);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0);
    PRIM_WH((SPRT *)packet) = GPU_WH(64, 240);
    packet += GPU_PACKET_WORDS(SPRT);
    ((DR_MODE *)packet)->tag = *ot | 0x2000000;
    ((DR_MODE *)packet)->code[0] = 0xe6000000;
    ((DR_MODE *)packet)->code[1] = 0;
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(DR_MODE);
    g_nextPacket = packet;
}

/* 0x800EC700 */
void WeaponDevelopmentMenu_DrawItemList(WeaponDevelopmentMenu *menu, int left, int top, int visibleRows,
                                        int onCombinePage)
{
    int y;
    int x;
    uint8_t shade;
    ScreenRect rect;
    uint32_t *pkt;
    uint32_t *ot;
    int shownRows;
    int i;
    int k;
    int item;
    if (DrawWeaponListUI(menu, g_weaponDevelopmentItems, left, top, visibleRows, g_menuCursorSway)) { /* native UI */
        DrawBevelBox(left, top, 0xa8, visibleRows * 16 + 8, 0);
        return;
    } /* end of native UI */
    shade = 0;
    x = left + 12;
    y = top + 4;
    if (menu->movement.bytes.scrollSlide != 0) {
        if (menu->movement.bytes.scrollSlide >= 0 ? menu->movement.bytes.scrollSlide < 3
                                                  : -menu->movement.bytes.scrollSlide < 3) {
            if (menu->movement.bytes.scrollSlide > 0) {
                switch (menu->movement.bytes.scrollSlide % 3) {
                    case 1:
                        y -= 10;
                        break;
                    case 2:
                        y -= 5;
                        break;
                }
            } else {
                switch (-menu->movement.bytes.scrollSlide % 3) {
                    case 1:
                        y -= 5;
                        break;
                    case 2:
                        y -= 10;
                        break;
                }
            }
        }
    }
    pkt = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    SetDrawArea((DR_AREA *)pkt, &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle);
    pkt[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(pkt);
    shownRows = visibleRows;
    if (menu->counts.bytes.itemCount <= shownRows) {
        shownRows = menu->counts.bytes.itemCount;
    }
    if (menu->progress.menu.pageStep != 0) {
        shade |= 8;
    }
    for (i = 0; i < shownRows + 1; i++) {
        k = (signed char)menu->rows.bytes.topRow + i;
        if (menu->movement.bytes.scrollSlide < 0) {
            k--;
        }
        item = g_weaponDevelopmentItems[k];
        if (item >= 0) {
            ParseMessageScriptSegment((shade << 19) | ((y & 0x1FF) << 10) | ((x + 15) & 0x3FF),
                                      (unsigned char *)g_itemNames,
                                      item >= ITEM_FLAG_BASE ? item - ITEM_FLAG_BASE : item, 0x10);
        }
        y += 16;
    }
    pkt = g_nextPacket;
    g_nextPacket += 3;
    ot = &g_currentDrawBuffer->orderingTable[3];
    rect.x = left;
    rect.y = top + 3 + g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle.y;
    rect.w = 146;
    rect.h = shownRows << 4;
    SetDrawArea((DR_AREA *)pkt, &rect);
    pkt[0] = *ot | 0x2000000;
    *ot = PACKET_ADDRESS(pkt);
    if (menu->rows.bytes.cursorRow != 0xff) {
        if (menu->progress.menu.pageStep == 0) {
            x = x + g_menuCursorSway[(g_frameCounter >> 1) % 16] - 1;
            shade = 0x80;
        } else {
            x--;
            shade = 0x50;
        }
        y = top + 4 + menu->rows.bytes.cursorRow * 16;
        pkt = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[3];
        GPU_PACKET_FIELD(pkt, DR_TPAGE, tag) = PACKET_TAG(pkt + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(pkt, DR_TPAGE, code) = GPU_DRAW_MODE(0x1f, 1, 0);
        pkt += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(pkt, SPRT, tag) = *ot | 0x04000000;
        GPU_PACKET_FIELD(pkt, SPRT, r0) = GPU_SPRITE_COLOR | shade << 16 | shade << 8 | shade;
        GPU_PACKET_FIELD(pkt, SPRT, x0) = PACK_XY(x, y);
        GPU_PACKET_FIELD(pkt, SPRT, u0) = GPU_UV_CLUT(0xc0, 0x90, 0x7f3c);
        GPU_PACKET_FIELD(pkt, SPRT, w) = GPU_WH(12, 12);
        *ot = PACKET_ADDRESS(g_nextPacket);
        pkt += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = pkt;
    }
    DrawMenuListScrollBar(menu, left + 154, top);
    DrawBevelBox(left, top, 168, visibleRows * 16 + 8, 0);
}

/* 0x800ECB84 */
void WeaponDevelopmentMenu_DrawWeaponStats(WeaponDevelopmentMenu *menu, short x, short y, short idx, int flags)
{
    Player *player = &g_player;
    signed char barLengths[STAT_COUNT];
    signed char levels[STAT_COUNT];
    signed char maxLevels[STAT_COUNT];
    uint8_t *currentLevels;
    uint32_t *pk;
    uint32_t *ot;
    short i;
    short barCount;
    short previewStat;
    short barLength;
    short barDifference;
    short x0;
    short rowY;
    short insetX;
    short insetY;
    short labelX;
    short top;
    uint32_t color;
    signed char unlimitedEnergy;
    signed char maxLevel;
    uint8_t barTextureColumn;
    uint8_t barTextureRow;
    uint8_t capTextureColumn;
    uint8_t capTextureRow;

    currentLevels = 0;
    unlimitedEnergy = 0;
    labelX = x + 64;
    top = y;
    previewStat = flags & 0xf;
    if (idx >= ITEM_FLAG_BASE && idx < 0x394) {
        idx -= ITEM_FLAG_BASE;
        WeaponDevelopmentMenu_ShowWeaponModel(menu, idx);
        barCount = STAT_COUNT;
        maxLevels[STAT_ATTACK] = g_weaponMaxLevels[idx - WEAPON_CRUSHER].attack;
        maxLevels[STAT_ENERGY] = g_weaponMaxLevels[idx - WEAPON_CRUSHER].energy;
        maxLevels[STAT_RANGE] = g_weaponMaxLevels[idx - WEAPON_CRUSHER].range;
        maxLevels[STAT_RAPID] = g_weaponMaxLevels[idx - WEAPON_CRUSHER].rapid;
        maxLevels[STAT_SPECIAL] = g_weaponMaxLevels[idx - WEAPON_CRUSHER].special;
        /* An energy of 0x7FFF means the weapon never runs out. */
        if (GetWeaponEnergy(player, idx) == 0x7fff) {
            unlimitedEnergy = 1;
        }
        if (idx != 0) {
            currentLevels = player->weaponLevels[idx];
        }
        levels[0] = currentLevels[0];
        levels[1] = currentLevels[1];
        levels[2] = currentLevels[2];
        levels[3] = currentLevels[3];
        levels[4] = currentLevels[4];
        if (flags & WEAPON_STATS_PREVIEW) {
            levels[previewStat]++;
            if (levels[previewStat] > maxLevels[previewStat]) {
                levels[previewStat] = maxLevels[previewStat];
            }
        }
        /* A full bar is 56 pixels long. */
        for (i = 0; i < STAT_COUNT; i++) {
            maxLevel = maxLevels[i];
            if (maxLevel != 0) {
                barLengths[i] = levels[i] * 56 / maxLevel;
            } else {
                barLengths[i] = 0;
            }
        }
        if (unlimitedEnergy) {
            barLengths[STAT_ENERGY] = 56;
        }
        if (menu->barGrowth != 0) {
            menu->barGrowth++;
        }
        for (i = 0; i < STAT_COUNT; i++) {
            if (menu->statBars[i] != barLengths[i]) {
                break;
            }
        }
        if (i != STAT_COUNT) {
            for (i = 0; i < STAT_COUNT; i++) {
                menu->previousStatBars[i] = menu->statBars[i];
                menu->statBars[i] = barLengths[i];
            }
            menu->barGrowth = 1;
        }
        if (menu->barGrowth >= 3) {
            menu->barGrowth = 0;
            for (i = 0; i < STAT_COUNT; i++) {
                menu->previousStatBars[i] = menu->statBars[i];
            }
        }
        if (DrawWeaponStatsUI(menu, x, y, idx, (const char *)currentLevels, (const char *)maxLevels, /* native UI */
                              (flags & WEAPON_STATS_PREVIEW) ? previewStat : -1, unlimitedEnergy)) { /* native UI */
            DrawWeaponPreviewInset((uint8_t *)menu, labelX, top, 0);
            DrawBevelBox(x, y, 0xa8, 0x37, 0);
            return;
        } /* end of native UI */
        pk = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[3];
        GPU_PACKET_FIELD(pk, DR_TPAGE, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(pk, DR_TPAGE, code) = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
        pk += GPU_PACKET_WORDS(DR_TPAGE);
        x0 = labelX + 32;
        rowY = top + 8;
        for (i = 0; i < barCount; i++) {
            color = COLOR_NEUTRAL;
            barDifference = menu->statBars[i] - menu->previousStatBars[i];
            barLength = menu->statBars[i] - (barDifference >> menu->barGrowth);
            if ((flags & WEAPON_STATS_PREVIEW) && i == previewStat) {
                barTextureColumn = 0xf0;
                barTextureRow = 0xb8;
                capTextureColumn = 0xf8;
                capTextureRow = 0xb8;
            } else {
                barTextureColumn = 0xf0;
                barTextureRow = 0xa8;
                capTextureColumn = 0xf8;
                capTextureRow = 0xa8;
            }
            GPU_PACKET_FIELD(pk, POLY_FT4, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(POLY_FT4), 9);
            GPU_PACKET_FIELD(pk, POLY_FT4, r0) = color | 0x2c000000;
            ((POLY_FT4 *)pk)->clut = 0x7f11;
            ((POLY_FT4 *)pk)->tpage = INTERFACE_TEXTURE_PAGE;
            setXYWH((POLY_FT4 *)pk, x0, rowY, barLength, 8);
            setUVWH((POLY_FT4 *)pk, barTextureColumn, barTextureRow, 1, 8);
            pk += GPU_PACKET_WORDS(POLY_FT4);
            GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
            GPU_PACKET_FIELD(pk, SPRT, r0) = color & 0x2ffffff | GPU_SPRITE_COLOR;
            GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(x0 + barLength, rowY);
            GPU_PACKET_FIELD(pk, SPRT, u0) = capTextureRow << 8 | 0x7f110000 | capTextureColumn;
            GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(8, 8);
            pk += GPU_PACKET_WORDS(SPRT);
            if ((flags & WEAPON_STATS_PREVIEW) && i == previewStat) {
                switch (previewStat) {
                    case STAT_ATTACK:
                        levels[STAT_ATTACK] = currentLevels[STAT_ATTACK];
                        break;
                    case STAT_ENERGY:
                        levels[STAT_ENERGY] = currentLevels[STAT_ENERGY];
                        break;
                    case STAT_RANGE:
                        levels[STAT_RANGE] = currentLevels[STAT_RANGE];
                        break;
                    case STAT_RAPID:
                        levels[STAT_RAPID] = currentLevels[STAT_RAPID];
                        break;
                    case STAT_SPECIAL:
                        levels[STAT_SPECIAL] = currentLevels[STAT_SPECIAL];
                        break;
                }
                if (maxLevels[i] != 0) {
                    barLength = (levels[i] * 56) / maxLevels[i];
                } else {
                    barLength = 0;
                }
                if (unlimitedEnergy && previewStat == STAT_ENERGY) {
                    barLength = 56;
                }
                GPU_PACKET_FIELD(pk, POLY_FT4, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(POLY_FT4), 9);
                GPU_PACKET_FIELD(pk, POLY_FT4, r0) = color | 0x2c000000;
                ((POLY_FT4 *)pk)->clut = 0x7f11;
                ((POLY_FT4 *)pk)->tpage = INTERFACE_TEXTURE_PAGE;
                setXYWH((POLY_FT4 *)pk, x0, rowY, barLength, 8);
                setUVWH((POLY_FT4 *)pk, 0xf0, 0xb0, 1, 8);
                pk += GPU_PACKET_WORDS(POLY_FT4);
                GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
                GPU_PACKET_FIELD(pk, SPRT, r0) = color & 0x2ffffff | GPU_SPRITE_COLOR;
                GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(x0 + barLength, rowY);
                GPU_PACKET_FIELD(pk, SPRT, u0) = GPU_UV_CLUT(0xf8, 0xb0, 0x7f11);
                GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(8, 8);
                pk += GPU_PACKET_WORDS(SPRT);
            }
            if (levels[i] == maxLevels[i]) {
                if (i == STAT_ENERGY && unlimitedEnergy) {
                    GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
                    GPU_PACKET_FIELD(pk, SPRT, r0) = color & 0x2ffffff | GPU_SPRITE_COLOR;
                    GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(x0 + 22, rowY);
                    GPU_PACKET_FIELD(pk, SPRT, u0) = GPU_UV_CLUT(0xd0, 0xa8, 0x7f11);
                    GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(16, 8);
                    pk += GPU_PACKET_WORDS(SPRT);
                } else if (maxLevels[i] != 0) {
                    GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
                    GPU_PACKET_FIELD(pk, SPRT, r0) = color & 0x2ffffff | GPU_SPRITE_COLOR;
                    GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(x0 + 18, rowY);
                    GPU_PACKET_FIELD(pk, SPRT, u0) = GPU_UV_CLUT(0xd0, 0xb0, 0x7f11);
                    GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(24, 8);
                    pk += GPU_PACKET_WORDS(SPRT);
                }
            }
            if ((flags & WEAPON_STATS_PREVIEW) && i != previewStat) {
                color = 0x505050;
            }
            GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
            GPU_PACKET_FIELD(pk, SPRT, r0) = color & 0x2ffffff | GPU_SPRITE_COLOR;
            GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(labelX, rowY);
            GPU_PACKET_FIELD(pk, SPRT, u0) = ((i * 8 + 0x80) & 0xff) << 8 | 0x7f1100d0;
            GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(32, 8);
            pk += GPU_PACKET_WORDS(SPRT);
            rowY += 8;
        }
        insetX = labelX - 58;
        insetY = top + 4;
        /* The next line overwrites this tag. */
        GPU_PACKET_FIELD(pk, POLY_F4, tag) = PACKET_TAG(pk + 7, 5);
        GPU_PACKET_FIELD(pk, POLY_F4, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        GPU_PACKET_FIELD(pk, POLY_F4, r0) = 0x28504028;
        setXYWH((POLY_F4 *)pk, insetX, insetY, 48, 48);
        *ot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = pk + 7;
        DrawWeaponPreviewInset((uint8_t *)menu, labelX, top, 0);
    } else {
        if (DrawWeaponStatsUI(menu, x, y, -1, 0, 0, -1, 0)) { /* native UI */
            DrawBevelBox(x, y, 0xa8, 0x37, 0);
            return;
        } /* end of native UI */
        pk = g_nextPacket;
        ot = &g_currentDrawBuffer->orderingTable[3];
        GPU_PACKET_FIELD(pk, DR_TPAGE, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(DR_TPAGE), 1);
        GPU_PACKET_FIELD(pk, DR_TPAGE, code) = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
        pk += GPU_PACKET_WORDS(DR_TPAGE);
        GPU_PACKET_FIELD(pk, SPRT, tag) = PACKET_TAG(pk + GPU_PACKET_WORDS(SPRT), 4);
        GPU_PACKET_FIELD(pk, SPRT, r0) = 0x64505050;
        GPU_PACKET_FIELD(pk, SPRT, x0) = PACK_XY(labelX, y + 8);
        GPU_PACKET_FIELD(pk, SPRT, u0) = GPU_UV_CLUT(0xd0, 0x80, 0x7f11);
        GPU_PACKET_FIELD(pk, SPRT, w) = GPU_WH(32, 40);
        pk += GPU_PACKET_WORDS(SPRT);
        insetX = labelX - 58;
        insetY = y + 4;
        /* The next line overwrites this tag. */
        GPU_PACKET_FIELD(pk, POLY_F4, tag) = PACKET_TAG(pk + 7, 5);
        GPU_PACKET_FIELD(pk, POLY_F4, tag) = PACKET_TAG(PACKET_AT(*ot & 0xffffff), 5);
        GPU_PACKET_FIELD(pk, POLY_F4, r0) = 0x28504028;
        setXYWH((POLY_F4 *)pk, insetX, insetY, 48, 48);
        *ot = PACKET_ADDRESS(g_nextPacket);
        g_nextPacket = pk + 7;
    }
    DrawBevelBox(x, y, 168, 55, 0);
}

/* 0x800F2E0C */
void DrawMenuListScrollBar(WeaponDevelopmentMenu *list, short x, short y)
{
    uint32_t *packet;
    uint32_t *ot;
    short itemCount;
    short clampedCount;
    short visibleRows;
    int trackLength;
    int y1;
    int thumbLength;
    int scrolling;

    itemCount = list->counts.bytes.itemCount;
    clampedCount = list->counts.bytes.itemCount < 0 ? 0 : list->counts.bytes.itemCount;
    visibleRows = list->counts.bytes.visibleRows;
    y1 = y;
    trackLength = (visibleRows - 2) * 16 + 8;
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[3];
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
    packet += 2;
    packet[0] = PACKET_TAG(packet + 5, 4);
    packet[1] = 0x64808080;
    packet[2] = (y1 << 16) | (x & 0xffff);
    packet[3] = 0x7f5380f0;
    packet[4] = 0x100008;
    packet += 5;
    y1 += 16;
    packet[0] = PACKET_TAG(packet + 10, 9);
    packet[1] = 0x2c808080;
    setClut((POLY_FT4 *)packet, 304, 509);
    setTPage((POLY_FT4 *)packet, 0, 0, 832, 0);
    setXYWH((POLY_FT4 *)packet, x, y1, 8, trackLength);
    setUVWH((POLY_FT4 *)packet, 0xf0, 0x90, 8, 1);
    packet += 10;
    packet[0] = PACKET_TAG(packet + 5, 4);
    packet[1] = 0x64808080;
    packet[2] = ((y1 + trackLength) << 16) | (x & 0xffff);
    packet[3] = 0x7f5398f0;
    packet[4] = 0x100008;
    packet += 5;
    scrolling = list->movement.bytes.cursorSlide + list->movement.bytes.scrollSlide;
    if (scrolling != 0) {
        if (scrolling < 0) {
            y1 = y + 8;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y1 << 16) | (x & 0xffff);
            packet[3] = 0x7f5380f8;
            packet[4] = 0x80008;
            packet += 5;
        } else {
            y1 = y + 16 + trackLength;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = 0x64808080;
            packet[2] = (y1 << 16) | (x & 0xffff);
            packet[3] = 0x7f5388f8;
            packet[4] = 0x80008;
            packet += 5;
        }
    }
    y1 = y + 16;
    if (itemCount <= 0) {
        thumbLength = 0;
    } else if (visibleRows < clampedCount) {
        thumbLength = (trackLength * visibleRows + (clampedCount - 1)) / clampedCount;
        y1 += trackLength * (signed char)list->rows.bytes.topRow / clampedCount;
    } else {
        thumbLength = trackLength;
    }
    packet[0] = *ot | 0x9000000;
    packet[1] = 0x2c808080;
    setClut((POLY_FT4 *)packet, 304, 509);
    setTPage((POLY_FT4 *)packet, 0, 0, 832, 0);
    setXYWH((POLY_FT4 *)packet, x, y1, 7, thumbLength);
    setUVWH((POLY_FT4 *)packet, 0xf8, 0x90, 7, 1);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += 10;
    g_nextPacket = packet;
}

/* 0x800EDCBC */
/* The price of the next level of a weapon stat from g_weaponUpgradeCosts, or -1 when the stat is already at its
   maximum. Upgrade cost level 0 takes 10% off the price and level 2 adds 10%. The price is capped at 9,999,999
   zenny. */
int GetWeaponUpgradeCost(const void *unused, int weapon, int stat)
{
    int cost;
    signed char level;
    signed char maxLevel;
    Player *player = &g_player;
    uint8_t *levels = player->weaponLevels[weapon];
    WeaponMaximumLevels *maximum = &g_weaponMaxLevels[weapon - WEAPON_CRUSHER];

    switch (stat) {
        case STAT_ATTACK:
            level = levels[STAT_ATTACK];
            maxLevel = maximum->attack;
            break;
        case STAT_ENERGY:
            level = levels[STAT_ENERGY];
            maxLevel = maximum->energy;
            break;
        case STAT_RANGE:
            level = levels[STAT_RANGE];
            maxLevel = maximum->range;
            break;
        case STAT_RAPID:
            level = levels[STAT_RAPID];
            maxLevel = maximum->rapid;
            break;
        default:
            level = levels[STAT_SPECIAL];
            maxLevel = maximum->special;
            break;
    }
    if (level >= maxLevel) {
        return -1;
    }
    cost = g_weaponUpgradeCosts[weapon][level].costs[stat];
    switch (g_gameplayState.upgradeCostLevel) {
        case 0:
            cost -= cost / 10;
        case 1:
            break;
        case 2:
            cost += cost / 10;
            break;
    }
    if (cost >= 10000000) {
        cost = 9999999;
    }
    return cost;
}

extern WeaponDevelopmentMenuStep g_weaponDevelopmentMenuPages[];

/* 0x800EABA4 */
void FlutterWeaponDevelopmentEvent_RunMenu(EventScene *scene)
{
    uint8_t page = g_flutterWeaponDevelopmentMenu.progress.menu.page;
    g_weaponDevelopmentMenuPages[page](scene, &g_flutterWeaponDevelopmentMenu);
}
