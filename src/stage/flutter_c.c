#include "angles.h"
#include "area_camera.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_descriptor_creation.h"
#include "entity_pool_allocation_views.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_map.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"

/* 0x800E75CC */
void UpdateFlutterC_Bathroom(void)
{
    if (IsGameFlagSet(FLAG_ROLL_IN_BATHROOM)) {
        StartEventScene(EVENT_SCENE_FLUTTER_70);
        return;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E729C */
void UpdateFlutterC(void)
{
    Handler *areaScripts;
    if (IsGameFlagSet(FLAG_FLUTTER_FIRE_DAMAGE_UNREPAIRED)) {
        SetGameFlag(FLAG_DOOR_LOCKED(7));
        SetGameFlag(FLAG_DOOR_LOCKED(9));
    } else {
        ClearGameFlag(FLAG_DOOR_LOCKED(7));
        ClearGameFlag(FLAG_DOOR_LOCKED(9));
    }
    areaScripts = g_flutterCAreaScripts;
    areaScripts[g_currentArea]();
}

/* 0x800E7510 */
void UpdateFlutterC_Kitchen(void)
{
    StageEventState *state = &g_stageEventState;
    if (state->subStep == 0) {
        if (!IsGameFlagSet(FLAG_FLUTTER_HAS_REFRIGERATOR)) {
            SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        }
        state->subStep++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7018 */
void SetupFlutterC(void)
{
    g_actorTypes = g_flutterCActorTypes;
    g_modelTypes = g_flutterCModelTypes;
    g_objectTypes = g_flutterCObjectTypes;
    g_unitTypes = g_flutterCUnitTypes;
    g_smallTypes = g_flutterCSmallTypes;
    g_stageSpawnTriggers = g_flutterCSpawnTriggers;
    g_stageSpawnGroups = g_flutterCSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_flutterCEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_FLUTTER, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapFlutter;
}

/* 0x800E73A4 */
void UpdateFlutterC_LivingRoom(void)
{
    Model *model;
    int cellIndex;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (g_stageEventSubstep == 0) {
        if (IsGameFlagSet(FLAG_FLUTTER_GETS_NEWSPAPER)) {
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 1;
                ((ModelAllocationData *)model)->initialization.typeWord = 1;
                model->spawn.owner = 0;
                model->position.components.x.value = -WORLD_UNITS(216);
                model->position.components.y.value = -WORLD_UNITS(48);
                model->position.components.z.value = -WORLD_UNITS(136);
                model->rotation.heading = 0;
                model->rotation.roll = 0;
                model->rotation.pitch = 0;
            }
        }
        if (!IsGameFlagSet(FLAG_FLUTTER_HAS_NEW_TV)) {
            cellIndex = g_mapCellCountX * (64 - g_mapCellMinZ) + 63;
            cellIndex -= g_mapCellMinX;
            SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
        }
        g_stageEventSubstep = 1;
    }
    if (IsGameFlagSet(FLAG_ROLL_IN_BATHROOM) && IsGameFlagSet(FLAG_FLUTTER_BATHROOM_SCENE_SEEN)) {
        ClearGameFlag(FLAG_ROLL_IN_BATHROOM);
        BeginDialogueWithEntity(&g_playerEntity, 0x20000, 0, -1);
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        if ((signed char)g_areaTransition.doorId == 0xb && IsGameFlagSet(FLAG_ROLL_IN_BATHROOM)) {
            StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
            StartEventScene(EVENT_SCENE_STAGE_SCENE);
            return;
        }
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7108 */
void EnterFlutterC_Area(int mode)
{
    LoadMapRenderHeader(&g_flutterCMapTileTextures, g_flutterCFogLevels,
                        &g_flutterCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_flutterCBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_flutterCBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_flutterCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_flutterCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareFlutterArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_flutterCAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E7314 */
void FlutterC_CheckEventSceneRequest(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7344 */
void FlutterC_CheckEventSceneRequest2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7374 */
void FlutterC_CheckEventSceneRequest3(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}
