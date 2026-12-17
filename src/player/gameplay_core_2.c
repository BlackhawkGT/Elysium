#include "frame_counter.h"
#include "main_functions.h"
#include "game_task_loop.h"
#include "save_data_functions.h"
#include "game_player_animation.h"
#include "player_struct.h"
#include "angles.h"
#include "weapon.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gauges.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "gameplay_transition.h"
#include "menu_backdrop.h"
#include "game_dialogue_files.h"
#include "gameplay_active.h"
#include "stage_event_reset.h"
#include "gameplay_render_list.h"
#include "packet_tags.h"
#include "recorded_input.h"
#include "gameplay_transition_calls.h"
#include "main_controller_decode.h"
#include "gpu_primitives.h"
#include "texture_pages.h"
#include "game_player_status.h"
#include "game_work_buffers.h"
#include "main_resource_state.h"
#include "main_video_task.h"
#include "map_piece_drawing.h"
#include "main_draw_commands.h"

/* 0x800B0A54 */
void SetupReturnFromDiggerTest(void)
{
    AreaTransition *transition = &g_areaTransition;
    int fromRuminoa;
    transition->state = 2;
    transition->placement = 0;
    transition->doorId = 0;
    transition->doorParam = 0;
    transition->fadeIn = 0xff;
    transition->fadeOut = 2;
    fromRuminoa = IsGameFlagSet(FLAG_DIGGER_TEST_FROM_RUMINOA);
    if (fromRuminoa != 0) {
        transition->stage = 0x1b;
        transition->area = 1;
        transition->posX = 64;
        transition->posY = 0;
        transition->posZ = 64;
        transition->angle = ANGLE_225;
        RestorePlayerTransientState();
        return;
    }
    transition->stage = 0xb;
    transition->area = 1;
    transition->posX = -256;
    transition->posY = 0;
    transition->posZ = 128;
    transition->angle = ANGLE_90;
    RestorePlayerTransientState();
}

/* 0x800B0AF8 */
void StashPlayerEquipment(void)
{
    Player *player = &g_player;
    uint8_t helmet = player->helmet;
    uint8_t shoes = player->shoes;
    uint8_t armor = player->armor;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    player->helmet = 0;
    player->shoes = 1;
    player->armor = 0;
    g_savedPlayerState.helmet = helmet;
    g_savedPlayerState.shoes = shoes;
    g_savedPlayerState.armor = armor;
}

/* 0x800B0B48 */
void RestorePlayerEquipment(void)
{
    Player *player = &g_player;
    uint8_t helmet = g_savedPlayerState.helmet;
    uint8_t shoes = g_savedPlayerState.shoes;
    uint8_t armor = g_savedPlayerState.armor;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    player->helmet = helmet;
    player->shoes = shoes;
    player->armor = armor;
}

/* 0x800B090C */
void SavePlayerTransientState(void)
{
    PlayerTransientStateData *state = (PlayerTransientStateData *)&g_player;
    Player *player = &state->player;
    SavedPlayerState *saved = &g_savedPlayerState;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    saved->maxLife = player->maxLife;
    saved->specialWeapon = player->currentSpecialWeapon;
    saved->equippedSpecialWeapon = player->equippedSpecialWeapon;
    saved->helmet = player->helmet;
    saved->shoes = player->shoes;
    saved->armor = player->armor;
    saved->strengthLevel = player->armorStrength;
    saved->ratings = state->ratings.values;
    player->maxLife = 80;
    player->life = 80;
    player->helmet = 1;
    player->currentSpecialWeapon = 0;
    player->equippedSpecialWeapon = 0;
    player->shoes = 0;
    player->armor = 2;
    player->armorStrength = 0;
    player->weaponLevels[WEAPON_MEGA_BUSTER][STAT_ATTACK] = 2;
    player->weaponLevels[WEAPON_MEGA_BUSTER][STAT_ENERGY] = 0;
    player->weaponLevels[WEAPON_MEGA_BUSTER][STAT_RANGE] = 0;
    player->weaponLevels[WEAPON_MEGA_BUSTER][STAT_RAPID] = 2;
}

/* 0x800B0B88 */
/* The saved return position is left as it is. */
void BeginQuitRaceTransition(void)
{
    unsigned stage;
    unsigned area;
    AreaTransition *transition = &g_areaTransition;

    transition->state = 2;
    transition->placement = 0;
    transition->doorId = 0;
    transition->doorParam = 0;
    stage = g_gameplayState.location.bytes.stage;
    area = g_gameplayState.location.bytes.area;
    transition->fadeIn = 255;
    transition->fadeOut = 2;
    transition->stage = stage;
    transition->area = area;
}

/* 0x800B07A0 */
void AdvanceGameplayTimers(void)
{
    /* Both timers stop just short of 100 hours at 60 ticks a second. */
    g_playTime = (uint32_t)g_playTime + g_ticksPerFrame;
    if ((uint32_t)g_playTime > 21599999) {
        g_playTime = 21599999;
    }
    g_gameplayState.secondPlayTime += g_ticksPerFrame;
    if (g_gameplayState.secondPlayTime > 21599999) {
        g_gameplayState.secondPlayTime = 21599999;
    }
}

/* 0x800AEA74 */
void GameplayStateEnterArea(GameplayState *gameplay)
{
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_screenFadeDirection != 0) {
                return;
            }
            if (g_drawBufferIndex == 0) {
                return;
            }
            ApplySceneSpawnState(gameplay);
            SetPrimPacketBank(0);
            break;
        case 1:
            break;
        default:
            return;
    }
    LoadCurrentArea(0);
    SnapshotAndUpdateCameraState();
    ClearMapPieceHits();
    HideMissionBanner();
    ResetSecondaryFlowState();
    gameplay->stateData.stateAndPhase = 3;
}

/* Draws the saved screen with sprites and adds a message backdrop. */
/* 0x800AF5A4 */
void DrawPausedScreenBackdrop(int messageBackdrop)
{
    MenuBackdropPacket *packet;
    MenuBackdropPacket *first;
    DrawBuffer *drawBuffer;
    unsigned int column;
    packet = (MenuBackdropPacket *)g_nextPacket;
    column = 0;
    first = packet;
    do {
        unsigned int textureX = column << 7;
        packet->drawMode.code[0] = 0xe1000340 | (((textureX >> 1) + 320 & 0x3ff) >> 6);
        packet->drawMode.code[1] = 0;
        packet->drawMode.tag = PACKET_TAG(packet + 1, 2);
        packet++;
        PRIM_XY(&packet->sprite, 0) = column << 6;
        PRIM_UV(&packet->sprite) = 0;
        PRIM_WH(&packet->sprite) = GPU_WH(64, 240);
        PRIM_RGBC(&packet->sprite) = 0x64404040;
        packet->sprite.tag = PACKET_TAG(packet + 1, 4);
        packet++;
        column++;
    } while (column < 5);
    if (messageBackdrop) {
        if ((signed char)g_gameplayState.messageRubyEnabled != 0) {
            packet->tile.xy = GPU_XY(48, 163);
            packet->tile.wh = GPU_WH(224, 58);
        } else {
            packet->tile.xy = GPU_XY(48, 166);
            packet->tile.wh = GPU_WH(224, 46);
        }
        packet->tile.color = 0x62303030;
        packet->tile.tag = PACKET_TAG(packet + 1, 3);
        packet++;
    }
    drawBuffer = g_currentDrawBuffer;
    g_nextPacket = (uint32_t *)packet;
    if (messageBackdrop) { /* widescreen */
        packet--;
        packet->tile.tag = (packet->tile.tag & 0xff000000) | (drawBuffer->orderingTable[7] & 0xffffff);
        drawBuffer->orderingTable[7] = (drawBuffer->orderingTable[7] & 0xff000000) | PACKET_ADDRESS(packet);
    } /* end of widescreen */
    BeginScreenOverlay(&drawBuffer->orderingTable[7]); /* widescreen */
    packet[-1].sprite.tag = (packet[-1].sprite.tag & 0xff000000) | (drawBuffer->orderingTable[7] & 0xffffff);
    drawBuffer->orderingTable[7] = (drawBuffer->orderingTable[7] & 0xff000000) | PACKET_ADDRESS(first);
    EndScreenOverlay(); /* widescreen */
}

/* 0x800AE7A8 */
void GameplayStateInitialize(GameplayState *gameplay)
{
    int restore = gameplay->loadingSavedGame;

    gameplay->unusedStartupWord = 0;
    gameplay->reset.word = 0;
    ResetEntityPools(1);
    ResetCollisionQueues();
    ResetSceneGeometryPacketArena();
    InitializeCameraState();
    LoadGameProgress(restore);
    LoadGameFlags(restore);
    ResetAutoNav(restore);
    LoadVisitedMapCells(restore);
    AudioSequenceNoop(restore);
    SetDifficulty(gameplay->difficulty);
    InitializePlayerState(restore);
    gameplay->stateData.stateAndPhase = 1;
}

/* 0x800AEB1C */
void GameplayStateActive(GameplayState *gameplay)
{
    ShortVector shift;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    EventScene *scene = &g_eventScene;
    ScreenFadeState *fade = &g_screenFadeState;

    NEXT_RANDOM2();
    ResetPlayerInputMotionFlags();
    UpdateDialogue();
    UpdateStageEvents();
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (fade->direction == 0) {
                if (transition->fadeOut == 0xFF) {
                    gameplay->stateData.bytes.phase += 2;
                } else {
                    StartScreenFade(transition->fadeOut, 0);
                    gameplay->stateData.bytes.phase++;
                }
            }
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            break;
        case 1:
            if (fade->direction == 0) {
                gameplay->stateData.bytes.phase++;
            }
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            break;
        case 2:
            if (transition->state != 0) {
                if (transition->state == -1) {
                    if (scene->flags == 0) {
                        shift.y = 0;
                        shift.x = transition->posX - player->position.components.x.parts.units;
                        shift.z = transition->posZ - player->position.components.z.parts.units;
                        FIAreaShift(shift.x, shift.z); /* frame interpolation */
                        ControlEntityPools(POOLS_BACKGROUND_LAYERS, POOLS_REMOVE);
                        RemoveEntitiesAndShiftRest(0xFFC, &shift);
                        player->lockOnAimPoint.x += shift.x;
                        player->lockOnAimPoint.z += shift.z;
                        player->nearbyAimPoint.x += shift.x;
                        player->nearbyAimPoint.z += shift.z;
                    } else {
                        RemoveEntitiesAndShiftRest(0x7B4, 0);
                    }
                    ForgetAllReleasedSpawns();
                    player->position.components.x.parts.units = player->previousPosition.x.parts.units =
                        transition->posX;
                    player->position.components.y.parts.units = player->previousPosition.y.parts.units =
                        transition->posY;
                    player->position.components.z.parts.units = player->previousPosition.z.parts.units =
                        transition->posZ;
                    g_lightPatternScrollX -= transition->doorX;
                    g_lightPatternScrollZ -= transition->doorZ;
                    gameplay->location.bytes.area = transition->area;
                    if (gameplay->storyProgress != gameplay->sceneCommandCounter) {
                        ClearGameFlagGroup(FLAG_GROUP_STORY_PART);
                        gameplay->storyProgress = gameplay->sceneCommandCounter;
                    }
                    LoadCurrentArea(-1);
                    ClearMapPieceHits();
                    transition->state = 0;
                } else {
                    gameplay->stateData.bytes.phase++;
                }
            }
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            /* State 3, phase 2. */
            if (gameplay->stateData.stateAndPhase == 0x203 && gameplay->gameMode == 3 && transition->state == 0 &&
                scene->flags == 0 && fade->direction == 0 && player->life >= 0 &&
                IsGameFlagSet(FLAG_PAUSE_AND_RESET_DISABLED) == 0) {
                if (g_controller0Pressed & PAD_SELECT) {
                    if (g_dialogueEvent.active == 0 && (player->controlLock & PLAYER_CONTROLS_LOCKED) == 0 &&
                        IsGameFlagSet(FLAG_SELECT_MENU_DISABLED) == 0) {
                        if (IsGameFlagSet(FLAG_IN_DIGGER_TEST) != 0) {
                            *(uint32_t *)gameplay = 6;
                        } else if (IsGameFlagSet(FLAG_IN_RACE) != 0) {
                            *(uint32_t *)gameplay = 7;
                        } else {
                            *(uint32_t *)gameplay = 5;
                            g_keepLoopingSounds = 1;
                            QueueDiscSeekFromSector(0x38, g_subScreenFileSectorOffset);
                        }
                        break;
                    }
                }
                if ((g_controller0.pressed & PAD_START) != 0 || g_controller0.type == 0xFF) {
                    if (IsGameFlagSet(FLAG_START_PAUSE_DISABLED) == 0) {
                        *(uint32_t *)gameplay = 4;
                        g_keepLoopingSounds = 1;
                    }
                }
            }
            QueueMissingDiscFileRequest();
            break;
        case 3:
            if (g_drawBufferIndex != 0) {
                if (gameplay->location.bytes.stage != transition->stage) {
                    SetPrimPacketBank(1);
                }
                gameplay->stateData.bytes.phase++;
            }
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            break;
        case 4:
            if (gameplay->location.bytes.stage != transition->stage) {
                StopSoundEffectsForStageChange();
                QueueStageFiles(transition->stage);
            }
            gameplay->stateData.bytes.phase++;
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            break;
        case 5:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                if (gameplay->location.bytes.stage != transition->stage) {
                    QueueStageDiscSeek(1);
                }
                switch (transition->state) {
                    case 1:
                        transition->state = 2;
                        gameplay->stateData.bytes.phase++;
                        break;
                    case 2:
                        transition->state = 3;
                        gameplay->stateData.bytes.phase += 2;
                        break;
                    case 3:
                        gameplay->stateData.bytes.phase++;
                        break;
                }
            }
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            break;
        case 6:
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            if (transition->state == 3) {
                if (transition->fadeIn == 0xFF) {
                    transition->state = 0;
                    gameplay->stateData.bytes.phase = 2;
                    RestartSpawners();
                    if (gameplay->location.bytes.area != transition->area) {
                        ApplySceneSpawnState(gameplay);
                        RunEventScene();
                        ClearInitialSceneCommandState();
                        LoadCurrentArea(1);
                        ClearMapPieceHits();
                    } else {
                        ApplySceneSpawnState(gameplay);
                    }
                } else {
                    if (transition->fadeIn < 0x20) {
                        gameplay->stateData.bytes.phase++;
                    } else {
                        gameplay->stateData.bytes.phase += 2;
                    }
                    StartScreenFade(transition->fadeIn, 0);
                }
            }
            break;
        case 7:
            if (fade->direction != 0) {
                UpdateGameplayFrame();
                BuildGameplayRenderList();
                break;
            }
            RestartSpawners();
            gameplay->stateData.bytes.phase++;
        case 8:
            transition->state = 0;
            RunEventScene();
            ClearInitialSceneCommandState();
            if (IsGameFlagSet(FLAG_RESET_PLAYER_AFTER_SCENE) != 0) {
                ResetPlayerTransientState();
            }
            if (IsGameFlagSet(FLAG_QUIT_DIGGER_TEST) != 0) {
                player->controlLock = 0;
                player->talking = 0;
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            }
            if (gameplay->location.bytes.stage != transition->stage) {
                gameplay->stateData.bytes.state = 1;
                gameplay->stateData.bytes.phase = 2;
            } else {
                gameplay->stateData.bytes.state = 2;
                gameplay->stateData.bytes.phase = 0;
            }
            break;
    }
    AdvanceGameplayTimers();
}

/* 0x800B02B0 */
void BuildGameplayRenderList(void)
{
    if (g_screenWipeActive == 0) {
        SwitchToFastMemoryStack();
        DrawMissionBanner();
        DrawHud();
        FI_OBJECT_TURN(&g_player.lockOnIndex, TURN_WITHOUT_PLACE, DrawLockOnReticle()); /* frame interpolation */
        FI_OBJECT_TURN(&g_player, TURN_PLACE_FIXED, DrawAutoNavArrow()); /* frame interpolation */
        DrawMapGeometry();
        DrawPulsingShapes();
        DrawEffectPackets();
        DrawShadows();
        DrawBackgroundLayers();
        DrawBackgroundGradient();
        RestoreStack();
        DrawPlayer();
        DrawEntities();
        addPrims(&g_currentDrawBuffer->orderingTable[4], SceneOrderingTable(g_drawBufferIndex) + SceneDepths() - 1, /* farther view */
                 SceneOrderingTable(g_drawBufferIndex)); /* farther view */
        return;
    }
    ResetSceneGeometryPacketArena();
}

/* 0x800B04B8 */
void BeginRecordedInputPlayback(void)
{
    int i;

    if (g_gameplayState.gameMode == 2) {
        for (i = 0; i < GAUGE_COUNT; i++) {
            GAUGE_DATA(&g_gauges[i])->signedFlags.flags &= ~GAUGE_DRAW;
        }
        g_demoSavedControllerType = g_controller0Type;
        g_playbackSavedButtonLayout = g_buttonLayout;
        g_playbackSavedAnalogButtonLayout = g_analogButtonLayout;
#if !MML2_REGION_JP
        g_playbackSavedInvertLook = g_invertLookSetting;
        g_playbackSavedSpecialAutoLockOn = g_specialWeaponAutoLockOn;
        g_playbackSavedMainAutoLockOn = g_mainWeaponAutoLockOn;
#endif
        if (g_mapBufferIndex != 0) {
            g_demoInput = g_mapFileBuffer1 - 0x24000;
        } else {
            g_demoInput = g_mapFileBuffer1;
        }
        g_demoInputCursor = g_demoInput + 2;
        g_frameCounter = *(uint16_t *)g_demoInputCursor;
        g_demoInputCursor += 2;
        g_controller0Type = *g_demoInputCursor;
        g_demoInputCursor += 2;
        g_buttonLayout = 0;
        g_analogButtonLayout = 0;
#if !MML2_REGION_JP
        g_invertLookSetting = 0;
        g_specialWeaponAutoLockOn = 0;
        g_mainWeaponAutoLockOn = 0;
#endif
    }
}

/* 0x800B05A0 */
void UpdateRecordedInputPlayback(void)
{
    uint32_t *packet;
    uint32_t *firstPacket;
    if (g_gameplayState.stateData.bytes.state > 1 && g_gameplayState.gameMode == 2) {
        if (g_demoInputCursor - g_demoInput < *(uint16_t *)g_demoInput &&
            (g_controller0.held & (PAD_START | CONFIRM_BUTTON | CANCEL_BUTTON)) == 0) {
            g_controller0.type = g_demoInput[4];
            g_controller0.held = *(uint16_t *)g_demoInputCursor;
            g_demoInputCursor += 2;
            g_controller0.pressed = *(uint16_t *)g_demoInputCursor;
            g_demoInputCursor += 2;
            g_controller0.released = *(uint16_t *)g_demoInputCursor;
            g_demoInputCursor += 2;
            ((MainControllerDecodeData *)&g_controller0)->words.axes.halfwords.sticks = *(uint16_t *)g_demoInputCursor;
            g_demoInputCursor += 2;
            ((MainControllerDecodeData *)&g_controller0)->words.axes.halfwords.directions =
                *(uint16_t *)g_demoInputCursor;
            g_demoInputCursor += 2;
        } else {
#if !MML2_REGION_JP
            g_controller0.held = PAD_SELECT | PAD_START;
            /* The decoded stick and direction halfwords (MainControllerDecodeData axes). */
            *(uint16_t *)&g_controller0.stickX = 0;
            *(uint16_t *)&g_controller0.dpadX = 0;
            g_controller0.pressed = 0;
            g_controller0.released = 0;
#endif
            g_controller0.type = g_demoSavedControllerType;
            g_gameplayState.buttonSettings.values.buttonLayout = g_playbackSavedButtonLayout;
            g_gameplayState.buttonSettings.values.analogButtonLayout = g_playbackSavedAnalogButtonLayout;
#if !MML2_REGION_JP
            g_gameplayState.buttonSettings.values.invertLook = g_playbackSavedInvertLook;
            g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn = g_playbackSavedSpecialAutoLockOn;
            g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn = g_playbackSavedMainAutoLockOn;
#else
            g_controller0.held |= PAD_SELECT | PAD_START;
#endif
            g_gameplayState.reset.halves.softResetHoldTime = 121;
        }
        packet = g_nextPacket;
        firstPacket = packet;
        ((DR_MODE *)packet)->code[1] = 0;
        ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 1, 0);
        ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
        packet += GPU_PACKET_WORDS(DR_MODE);
        PRIM_XY((SPRT *)packet, 0) = 0xb800c8;
        PRIM_UV((SPRT *)packet) = 0x7e50c030;
        PRIM_WH((SPRT *)packet) = 0x280060;
        PRIM_RGBC((SPRT *)packet) = 0x66808080;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), 4);
        packet += GPU_PACKET_WORDS(SPRT);
        g_nextPacket = packet;
        addPrims(&g_currentDrawBuffer->orderingTable[2], firstPacket, packet - GPU_PACKET_WORDS(SPRT));
    }
}
