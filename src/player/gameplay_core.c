#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocation_views.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_dialogue_files.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "game_task_loop.h"
#include "game_work_buffers.h"
#include "gameplay_active.h"
#include "gameplay_menu_overlay.h"
#include "gameplay_render_list.h"
#include "gameplay_soft_reset.h"
#include "gameplay_state.h"
#include "gameplay_transition.h"
#include "gameplay_transition_calls.h"
#include "gameplay_update.h"
#include "gauges.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_controller_decode.h"
#include "main_controllers.h"
#include "main_disc.h"
#include "main_draw_commands.h"
#include "main_flow_functions.h"
#include "main_flow_word_view.h"
#include "main_functions.h"
#include "main_resource_state.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_task_dispatch.h"
#include "main_task_switch.h"
#include "main_video.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "map_piece_drawing.h"
#include "menu_backdrop.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_flags.h"
#include "message_functions.h"
#include "message_ids.h"
#include "message_window.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "race_state.h"
#include "random.h"
#include "recorded_input.h"
#include "render_functions.h"
#include "save_data_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "scene_spawn_state.h"
#include "screen_fade_state.h"
#include "shop_tables.h"
#include "ps1_libgpu.h"
#include "stage_data.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_page_data.h"
#include "sub_screen_state.h"
#include "texture_pages.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_map.h"
#include "world_map_views.h"
#include "world_units.h"

/* 0x800B01E0 */
void UpdateGameplayFrame(void)
{
    SwitchToFastMemoryStack();
    SOUND_OWNER(SOUND_OWNER_SCENE, RunEventScene()); /* sound range */
    UpdateSpawners();
    ApplyMapPieceHits();
    UpdateSmallEntities();
    SOUND_OWNER(SOUND_OWNER_MEGAMAN, UpdatePlayerInputState()); /* sound range */
    UpdateActors();
    UpdateObjects();
    UpdateUnits();
    UpdateModels();
    ResolveCollisionContacts();
    SOUND_OWNER(SOUND_OWNER_MEGAMAN, UpdatePlayerMotionAndCollision()); /* sound range */
    UpdateEffects();
    SnapshotAndUpdateCameraState();
    UpdateLateUnits();
    UpdateLateModels();
    UpdateLateSmallEntities();
    UpdateHud();
    FinishAutoNav();
    SetUnlockFlagsFromProgress();
    ProcessHitSpheres();
    ClearInitialSceneCommandState();
    RestoreStack();
}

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
                            QueueDiscSeekFromSector(0x38, g_subScreenPageData[SUB_SCREEN_INITIAL_DATA].sectorOffset);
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

/* 0x800B09C8 */
void RestorePlayerTransientState(void)
{
    PlayerTransientStateData *state = (PlayerTransientStateData *)&g_player;
    Player *player = &state->player;
    SavedPlayerState *saved = &g_savedPlayerState;

    player->status = 0;
    player->statusTimers[0] = 0;
    player->statusTimers[1] = 0;
    player->statusTimers[2] = 0;
    player->statusTimers[3] = 0;
    player->invincible = 0;
    player->invincibleTimer = 0;
    player->maxLife = saved->maxLife;
    player->currentSpecialWeapon = saved->specialWeapon;
    player->equippedSpecialWeapon = saved->equippedSpecialWeapon;
    player->helmet = saved->helmet;
    player->shoes = saved->shoes;
    player->armor = saved->armor;
    player->armorStrength = saved->strengthLevel;
    state->ratings.values = saved->ratings;
}

/* 0x800AE730 */
void GameplayTaskLoop(void)
{
    GameplayState *gameplay = &g_gameplayState;

    for (;;) {
        if (gameplay->stateData.bytes.state > 0) {
            UpdateRecordedInputPlayback();
        }
        g_gameplayStates[gameplay->stateData.bytes.state](gameplay);
        FreeRemovedEntities();
        UpdateGameplayTaskControl();
        WaitTaskFrames(1);
    }
}

/* 0x800B03BC */
void ApplySceneSpawnState(GameplayState *gameplay)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    if ((signed char)transition->placement == 0) {
        player->wasAirborne = 0;
        player->airborne = 0;
        player->position.components.x.value = player->previousPosition.x.value = transition->posX << 16;
        player->position.components.y.value = player->previousPosition.y.value = transition->posY << 16;
        player->position.components.z.value = player->previousPosition.z.value = transition->posZ << 16;
        player->rotation.heading = player->previousRotation.heading = *(uint16_t *)&transition->angle;
        if ((player->status & PLAYER_STATUS_EFFECTS_SHOWN) != 0) {
            player->status = player->status & PLAYER_STATUSES | PLAYER_EFFECTS_CONTINUE;
        } else {
            player->status &= PLAYER_STATUSES;
        }
        gameplay->location.bytes.stage = transition->stage;
        gameplay->location.bytes.area = transition->area;
        if (gameplay->storyProgress != gameplay->sceneCommandCounter) {
            ClearGameFlagGroup(FLAG_GROUP_STORY_PART);
            gameplay->storyProgress = gameplay->sceneCommandCounter;
        }
    }
}

/* 0x800B006C */
void GameplayStateDefeated(GameplayState *gameplay)
{
    int result;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            ResetAllMessageBoxes(1);
            gameplay->stateData.bytes.phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                result = IsGameFlagSet(FLAG_IN_DIGGER_TEST);
                if (result != 0) {
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    gameplay->stateData.bytes.phase++;
                } else {
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                }
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL, 182, 0);
                gameplay->stateData.bytes.phase++;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                StopAllSound();
                MAIN_FLOW_WORD_DATA(&g_mainFlowState)->words.stateAndPhase = 5;
                g_mainFlowState.gameOverFromEvent = 0;
                RestartCurrentTask(MainFlowTaskLoop);
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                SetupReturnFromDiggerTest();
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            break;
        default:
            return;
    }
    ResetPlayerInputMotionFlags();
    UpdateGameplayFrame();
    BuildGameplayRenderList();
}

/* 0x800B0804 */
void UpdateGameplayTaskControl(void)
{
    int isGameFlagSet;
    if (g_gameplayState.stateData.bytes.state >= 3 && g_gameplayState.stateData.bytes.state <= 7) {
        isGameFlagSet = IsGameFlagSet(FLAG_PAUSE_AND_RESET_DISABLED);
        if (isGameFlagSet == 0) {
            if ((g_controller0.held & (PAD_SELECT | PAD_START)) == (PAD_SELECT | PAD_START)) {
                g_gameplayState.reset.halves.softResetHoldTime += (short)g_ticksPerFrame;
                if (g_gameplayState.reset.halves.softResetHoldTime > 120 && g_screenFadeDirection == 0) {
                    g_ticksPerFrame = 2;
                    StopAllSound();
                    /* Cancels the disc requests before returning to the title. */
                    g_discRequestFlags &= ~(DISC_SEEKING | DISC_DRIVE_BUSY);
                    SetPendingDiscFileSeek(-1);
                    PauseDisc();
                    ClearDiscRequestQueue();
                    ResetAllMessageBoxes(1);
                    SetControllerRepeatRates(15, 1);
                    StartScreenFade(FADE_SPINNING_WIPE, 0);
                    g_mainFlowStateAll = 2;
                    RestartCurrentTask(MainFlowTaskLoop);
                    return;
                }
            } else {
                g_gameplayState.reset.halves.softResetHoldTime = 0;
            }
        }
    }
}

/* 0x800AF6F8 */
void GameplayStateSubScreen(GameplayState *gameplay)
{
    uint8_t *stash;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                MoveImage2(&g_subScreenVramMoveRect, 0, 256);
                SetPrimPacketBank(1);
                gameplay->stateData.bytes.phase++;
            }
            break;
        case 1:
            g_subScreenSavedActorTypes = g_actorTypes;
            g_subScreenSavedClearBackground = g_drawClearBackground;
            g_drawClearBackground = 1;
            SetDrawBuffersClear();
            stash = (g_mapBufferIndex ? g_mapFileBuffer0 : g_mapFileBuffer1);
            StoreImage2(g_subScreenSavedVramRect, (unsigned long *)stash);
            StoreImage2(g_subScreenSavedVramStripRect, (unsigned long *)(stash + 0x18000));
            stash += 0x22000;
            StopMessageVoices();
            CopyWords(g_messageBoxes, stash,
                      (unsigned)(sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT / sizeof(uint32_t)));
            g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
            g_pausedMessageFlags = g_messageGlobalFlags;
            g_messageGlobalFlags = 0;
            g_waitingMessageBoxes = 0;
            CopyWords(&g_cameraState, stash + sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT,
                      (unsigned)(sizeof(Camera) / sizeof(uint32_t)));
            ResetAllMessageBoxes(1);
            ResetBothControllersTapsAndRepeats();
            OpenSubScreen();
            FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
            gameplay->stateData.bytes.phase++;
            break;
        case 2:
            if (UpdateSubScreen() != 0) {
                gameplay->stateData.bytes.phase++;
            }
            DrawEffectPackets();
            break;
        case 3:
            g_actorTypes = g_subScreenSavedActorTypes;
            g_drawClearBackground = g_subScreenSavedClearBackground;
            SetDrawBuffersClear();
            SetPrimPacketBank(0);
            gameplay->stateData.bytes.phase++;
            break;
        case 4:
            stash = (g_mapBufferIndex ? g_mapFileBuffer0 : g_mapFileBuffer1);
            LoadImage(g_subScreenSavedVramRect, (unsigned long *)stash);
            LoadImage(g_subScreenSavedVramStripRect, (unsigned long *)(stash + 0x18000));
            stash += 0x22000;
            CopyWords(stash, g_messageBoxes,
                      (unsigned)(sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT / sizeof(uint32_t)));
            MessageBoxesJumped(); /* native UI */
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            stash += sizeof(MessageWindow) * MESSAGE_WINDOW_COUNT;
            CopyWords(stash, &g_cameraState, (unsigned)(sizeof(Camera) / sizeof(uint32_t)));
            FICameraCut(); /* frame interpolation */
            DrawSync(0);
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 1;
            break;
    }
    AdvanceGameplayTimers();
}

/* 0x800AE840 */
void GameplayStateLoadStage(GameplayState *gameplay)
{
    int ready;
    uint32_t seed;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            ready = EnsurePresentationMode(2);
            if (ready != 0) {
                QueueStageFiles(gameplay->location.bytes.stage);
                gameplay->stateData.bytes.phase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                return;
            }
            gameplay->stateData.bytes.phase++;
        case 2:
            ready = EnsurePresentationMode(2);
            if (ready != 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                ApplySceneSpawnState(gameplay);
                gameplay->stateData.bytes.phase++;
                return;
            }
            break;
        case 3:
            if (g_screenMode != 0) {
                if (g_screenFadeDirection != 0) {
                    return;
                }
                if (g_drawBufferIndex == 0) {
                    return;
                }
                SetScreenMode(0);
            }
            g_modelBufferIndex ^= 1;
            g_mapBufferIndex ^= 1;
            RefreshSceneDatSelection();
            QueueSceneDatForMode(gameplay->location.bytes.stage);
            gameplay->stateData.bytes.phase++;
            return;
        case 4:
            if (g_screenFadeDirection == 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 &&
                (ready = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS), ready != 0)) {
                FinishAudioResourceTransfers();
                ResetHud();
                BeginRecordedInputPlayback();
                if (*(signed char *)&g_areaTransition.placement < 0) {
                    SetDrawBufferScreenPosition(g_drawBuffers);
                    SetDrawBufferScreenPosition(g_drawBuffers + 1);
                }
/* The Japanese version reseeds on every transition, the US version only in game mode 2. */
#if !MML2_REGION_JP
                if (g_gameplayState.gameMode == 2) {
#endif
                    seed = g_frameCounter;
                    g_randomSeed = (seed << 16 | seed << 1) + (seed << 16 | (int)seed >> 31) + 1 ^ RANDOM_SEED_XOR;
#if !MML2_REGION_JP
                }
#endif
                InitializeSceneMapState();
                SetPrimPacketBank(0);
                gameplay->stateData.bytes.state = 2;
                gameplay->stateData.bytes.phase = 1;
            }
    }
}

/* 0x800AFD24 */
void GameplayStateQuitRace(GameplayState *gameplay)
{
    int messageBoxStatus;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
                } else {
                    StoreImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
                }
                MoveImage2(&g_raceVramMoveRect, 320, 0);
                ResetAllMessageBoxes(1);
                DrawPausedScreenBackdrop(0);
                FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
                gameplay->stateData.bytes.phase = 1;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
            }
            return;
        case 1:
            DrawPausedScreenBackdrop(0);
            OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_QUIT_RACE_ASK);
            gameplay->stateData.bytes.phase = 2;
            return;
        case 2:
            DrawPausedScreenBackdrop(0);
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1)
                    gameplay->stateData.bytes.phase = 3;
                else
                    gameplay->stateData.bytes.phase = 5;
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            gameplay->stateData.bytes.phase = 4;
            return;
        case 4:
            DrawPausedScreenBackdrop(0);
            if (g_screenFadeDirection != 0) {
                return;
            }
            BeginQuitRaceTransition();
        case 5:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_raceSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
            } else {
                LoadImage2(&g_raceSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
            }
            if (gameplay->stateData.bytes.phase == 4) {
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 8;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
                gameplay->stateData.bytes.state = 3;
                gameplay->stateData.bytes.phase = 2;
            }
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
    }
}

/* 0x800AF1E8 */
void GameplayStateMenuOverlay(GameplayState *gameplay)
{
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer0);
                } else {
                    StoreImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer1);
                }
                MoveImage2(&g_frameBufferRect, 320, 0);
                ResetAllMessageBoxes(1);
                DrawPausedScreenBackdrop(1);
                OpenMessageBox(4, g_systemMessages, MESSAGE_SYSTEM_PAUSE);
                FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
                gameplay->stateData.bytes.phase = 2;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
            }
            return;
        case 1:
            OpenMessageBox(4, g_systemMessages, MESSAGE_SYSTEM_PAUSE);
            gameplay->stateData.bytes.phase = 2;
        case 2:
            DrawPausedScreenBackdrop(1);
#if !MML2_REGION_JP
            /* Shows a warning while no controller is connected. */
            if (GetMessageBoxStatus(3) == 0) {
                if (g_controller0.type == 0xff) {
                    OpenMessageBox(3, g_systemMessages, MESSAGE_SYSTEM_NO_CONTROLLER);
                } else {
                    ResetMessageBox(3, 1);
                }
            } else if (g_controller0.type != 0xff) {
                ResetMessageBox(3, 1);
            }
#endif
            if ((g_controller0.pressed & PAD_START) != 0) {
                ResetMessageBox(0, 0);
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            if ((g_controller0.pressed & PAD_SELECT) != 0) {
                ResetMessageBox(4, 1);
                OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_CONTINUE_OR_QUIT);
                gameplay->stateData.bytes.phase = 5;
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            if (GetMessageBoxStatus(0) == 0) {
                gameplay->stateData.bytes.phase = 4;
                return;
            }
            break;
        case 4:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_pauseSavedVramLeftRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer0);
            } else {
                LoadImage2(&g_pauseSavedVramRightRect, (unsigned long *)g_modelFileBuffer1);
            }
            ResetPlayerInputMotionFlags();
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 2;
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
            return;
        case 5:
            DrawPausedScreenBackdrop(0);
            if ((g_controller0.pressed & PAD_START) != 0) {
                ResetAllMessageBoxes(0);
                gameplay->stateData.bytes.phase = 3;
                return;
            }
            if (GetMessageBoxStatus(0) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1) {
                    g_controller0.held |= (PAD_SELECT | PAD_START);
                    gameplay->reset.halves.softResetHoldTime = 121;
                    return;
                }
                gameplay->stateData.bytes.phase = 1;
            }
            break;
    }
}

/* 0x800AF9D0 */
void GameplayStateQuitDiggerTest(GameplayState *gameplay)
{
    Player *player = &g_player;
    switch (gameplay->stateData.bytes.phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StopMessageVoices();
                if (g_mapBufferIndex != 0) {
                    StoreImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                    memcpy(g_mapBuffer0MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                } else {
                    StoreImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                    memcpy(g_mapBuffer1MessageBoxBackup, g_messageBoxes, sizeof(g_messageBoxes));
                }
                g_pausedWaitingMessageBoxes = g_waitingMessageBoxes;
                g_pausedMessageFlags = g_messageGlobalFlags;
                g_messageGlobalFlags = 0;
                g_waitingMessageBoxes = 0;
                if (g_modelBufferIndex != 0) {
                    StoreImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
                } else {
                    StoreImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
                }
                MoveImage2(&g_diggerTestVramMoveRect, 320, 0);
                ResetAllMessageBoxes(1);
                DrawPausedScreenBackdrop(0);
                FadeAudioChannelsToLevel(0x20, 1092, 0, 0);
                gameplay->stateData.bytes.phase = 1;
            } else {
                ResetPlayerInputMotionFlags();
                UpdateGameplayFrame();
                BuildGameplayRenderList();
            }
            return;
        case 1:
            DrawPausedScreenBackdrop(0);
            OpenMessageBox(0, g_systemMessages, MESSAGE_SYSTEM_QUIT_DIGGER_TEST_ASK);
            gameplay->stateData.bytes.phase = 2;
            return;
        case 2:
            DrawPausedScreenBackdrop(0);
            if (GetMessageBoxStatus(0) == 0) {
                if ((g_messageGlobalFlags & MESSAGE_CHOICE_MASK(0)) == 1) {
                    gameplay->stateData.bytes.phase = 3;
                } else {
                    gameplay->stateData.bytes.phase = 4;
                }
                return;
            }
            break;
        case 3:
            DrawPausedScreenBackdrop(0);
            if (g_drawBufferIndex == 0) {
                return;
            }
            StartScreenFade(FADE_CLOSING_CIRCLE_TO_BLACK, 0);
            SetupReturnFromDiggerTest();
            SetGameFlag(FLAG_QUIT_DIGGER_TEST);
            player->controlLock |= PLAYER_CONTROLS_LOCKED;
            player->talking = 1;
            player->flags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER_WITH_LAYERS, POOLS_REMOVE);
        case 4:
            if (g_mapBufferIndex != 0) {
                LoadImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer0);
                memcpy(g_messageBoxes, g_mapBuffer0MessageBoxBackup, sizeof(g_messageBoxes));
            } else {
                LoadImage2(&g_diggerTestSavedVramRect, (unsigned long *)g_mapFileBuffer1);
                memcpy(g_messageBoxes, g_mapBuffer1MessageBoxBackup, sizeof(g_messageBoxes));
            }
            g_messageGlobalFlags = g_pausedMessageFlags;
            g_waitingMessageBoxes = g_pausedWaitingMessageBoxes;
            if (g_modelBufferIndex != 0) {
                LoadImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer0);
            } else {
                LoadImage2(&g_diggerTestSavedVramStripRect, (unsigned long *)&g_raceVramStripBuffer1);
            }
            ResetPlayerInputMotionFlags();
            UpdateGameplayFrame();
            BuildGameplayRenderList();
            gameplay->stateData.bytes.state = 3;
            gameplay->stateData.bytes.phase = 2;
            RestoreAudioChannelLevels(0x20, 1092, 0);
            g_keepLoopingSounds = 0;
    }
}
