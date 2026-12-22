#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_runtime_state.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_gallery.h"

extern EntitySpawn g_yosyonkeGalleryArea1Actors[3];
extern EntitySpawn g_yosyonkeGalleryArea1Units[6];

/* 0x800E7294 */
void SetupYosyonkeGallery(void)
{
    g_actorTypes = g_yosyonkeGalleryActorTypes;
    g_modelTypes = g_yosyonkeGalleryModelTypes;
    g_objectTypes = g_yosyonkeGalleryObjectTypes;
    g_unitTypes = g_yosyonkeGalleryUnitTypes;
    g_smallTypes = g_yosyonkeGallerySmallTypes;
    g_stageSpawnTriggers = g_yosyonkeGallerySpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeGallerySpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_yosyonkeGalleryEventScenes;
    g_stageVoiceClips = g_yosyonkeGalleryVoiceClips;
    g_stageVoiceClipsHigh = g_yosyonkeGalleryVoiceClipsHigh;
    if (g_currentArea == 1)
        SetupStageAudio(MUSIC_YOSYONKE_GALLERY, 0);
    else
        SetupStageAudio(MUSIC_NONE, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapCalinca;
    g_stageSharedValues.screenFlash = 0;
}

/* 0x800E75C8 */
void UpdateYosyonkeGallery(void)
{
    StageAreaUpdate **areaEvents = g_yosyonkeGalleryAreaUpdates;
    GameplayState *state = &g_gameplayState;
    unsigned progress = state->storyProgress;
    unsigned area = state->location.bytes.area;
    areaEvents[progress][area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
        return;
    }
    if (g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_YOSYONKE_GALLERY_SCENE_REQUESTED)) {
        ClearGameFlag(FLAG_YOSYONKE_GALLERY_SCENE_REQUESTED);
        StartEventScene(EVENT_SCENE_CALINCA_27);
        return;
    }
    UpdateYosyonkeGalleryStory(&g_stageEventEntityTable.event);
    FlashYosyonkeGalleryScreen();
}

/* 0x800E7898 */
void UpdateYosyonkeGalleryStory(StageEventState *eventState)
{
    uint8_t state = eventState->subPhase;
    unsigned newDifficulty;

    switch (state) {
        case 0:
            if (IsGameFlagSet(FLAG_IN_DIGGER_TEST)) {
                AdjustEntityLife(&g_player, (int16_t)g_player.maxLife + 1);
                BeginDialogueAtPosition(0, 0, 0, 0, MESSAGE_YOSYONKE_GALLERY_DIGGER_TEST_FAILED);
                ClearGameFlag(FLAG_IN_DIGGER_TEST);
                eventState->subPhase = 2;
                return;
            }
            ++eventState->subPhase;
            break;

        case 1:
            if (IsGameFlagSet(FLAG_IN_DIGGER_TEST) && g_dialogueEvent.active == 0) {
                SavePlayerTransientState();
                ClearGameFlag(FLAG_DIGGER_TEST_BEGUN);
                BeginDialogueAtPosition(0, 0, 0xB, 0, MESSAGE_YOSYONKE_GALLERY_GO_TO_DIGGER_TEST);
                return;
            }
            break;

        case 2:
            if (g_dialogueEvent.active == 0) {
                ClearGameFlag(FLAG_QUIT_DIGGER_TEST);
                if (IsGameFlagSet(FLAG_DIGGER_TEST_PASSED)) {
                    ++g_gameplayState.difficulty;
                    SetDifficulty(g_gameplayState.difficulty);
                    newDifficulty = g_gameplayState.difficulty;
                    switch (newDifficulty) {
                        case 2:
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_B_LICENSE);
                            SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE);
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE);
                            AdjustReputation(3000);
                            break;
                        case 3:
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_B_LICENSE);
                            ClearGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_A_LICENSE);
                            SetGameFlag(ITEM_FLAG_BASE + ITEM_CLASS_S_LICENSE);
                            AdjustReputation(8000);
                            break;
                    }
                }
                eventState->subPhase = 1;
                return;
            }
            break;
    }
}

/* 0x800E7A60 */
void FlashYosyonkeGalleryScreen(void)
{
    uint32_t level;
    uint32_t color;
    uint32_t colorByte;
    if (IsGameFlagSet(FLAG_YOSYONKE_GALLERY_SCREEN_FLASH_REQUESTED)) {
        g_stageSharedValues.screenFlash = 16;
        ClearGameFlag(FLAG_YOSYONKE_GALLERY_SCREEN_FLASH_REQUESTED);
    }
    if (g_stageSharedValues.screenFlash != 0) {
        g_stageSharedValues.screenFlash--;
        level = g_stageSharedValues.screenFlash << 4;
        color = level * 0xff;
        colorByte = color >> 8;
        EmitTexturedScreenPrimitive((color >> 9) | ((colorByte & 0xfe) << 7) | (colorByte << 16) | 0x22000000);
    }
}

/* 0x800E73B0 */
void EnterYosyonkeGalleryArea(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeGalleryMapTileTextures,
                        g_yosyonkeGalleryAreaFogLevels + g_gameplayState.location.bytes.area * 32,
                        &g_yosyonkeGalleryAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_yosyonkeGalleryBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeGalleryBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeGalleryAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeGalleryAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareYosyonkeGalleryArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeGalleryAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area != 0 ? 0 : DrawMinimapOutdoor;
}

/* 0x800E7514 */
void PrepareYosyonkeGalleryArea(void)
{
    unsigned int cellIndex;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_yosyonkeGalleryAutoNavAreas, g_yosyonkeGalleryAutoNavExits);
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress >= 16) {
        cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 63;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}

/* 0x800E7688 */
void UpdateYosyonkeGalleryArea0_Story0To1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea0Actors, 1);
        state->step++;
    }
}

/* 0x800E76D4 */
void UpdateYosyonkeGalleryArea1_Story0To1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea1Actors, 3);
        SpawnStageEntities(g_yosyonkeGalleryArea1Units, 6);
        state->step++;
    }
    UpdateYosyonkeGalleryStory(state);
}

/* 0x800E7738 */
void UpdateYosyonkeGalleryArea0_Story2To15(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea0Actors, 2);
        state->step++;
    }
}

/* 0x800E7784 */
void UpdateYosyonkeGalleryArea1_Story2To15(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea1Actors, 3);
        SpawnStageEntities(g_yosyonkeGalleryArea1Units, 6);
        state->step++;
    }
    UpdateYosyonkeGalleryStory(state);
}

/* 0x800E77E8 */
void UpdateYosyonkeGalleryArea0_Story16To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea0Actors, 2);
        state->step++;
    }
}

extern EntitySpawn g_yosyonkeGalleryArea1Story16To20Entities[7];

/* 0x800E7834 */
void UpdateYosyonkeGalleryArea1_Story16To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeGalleryArea1Actors, 3);
        SpawnStageEntities(g_yosyonkeGalleryArea1Story16To20Entities, 7);
        state->step++;
    }
    UpdateYosyonkeGalleryStory(state);
}
