#include "background_layer_data.h"
#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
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
#include "player_turn.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "ps1_libc.h"
#include "units.h"
#include "world_units.h"
#include "yosyonke_gallery.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E742C */
void UpdateStage54(void)
{
    StageEventState *state = &g_stageEventState;
    switch (state->step) {
        case 2:
            break;
        case 0:
            if (!IsGameFlagSet(FLAG_STAGE54_SCENE_6F_SEEN)) {
                SetGameFlag(FLAG_STAGE54_SCENE_6F_SEEN);
                StartEventScene(EVENT_SCENE_STAGE54_6F);
                break;
            }
            state->step++;
        case 1:
            if (!IsGameFlagSet(FLAG_STAGE54_SCENE_76_SEEN)) {
                SetGameFlag(FLAG_STAGE54_SCENE_76_SEEN);
                StartEventScene(EVENT_SCENE_STAGE54_76);
            } else {
                state->step++;
            }
            break;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

extern ActorFunc *g_stage54ActorTypes[];
extern ModelFunc *g_stage54ModelTypes[];
extern GroupSpawn *g_stage54SpawnGroups[];
extern SpawnTrigger *g_stage54SpawnTriggers[];
extern UnitFunc g_stage54UnitTypes[];

/* 0x800E71E0 */
void SetupStage54(void)
{
    g_actorTypes = g_stage54ActorTypes;
    g_modelTypes = g_stage54ModelTypes;
    g_objectTypes = g_stage54EmptyObjectTypes;
    g_unitTypes = g_stage54UnitTypes;
    g_smallTypes = g_stage54EmptySmallTypes;
    g_stageSpawnTriggers = g_stage54SpawnTriggers;
    g_stageSpawnGroups = g_stage54SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_stage54EventScenes;
    g_stageVoiceClips = g_stage54StageVoiceClipList;
    g_stageVoiceClipsHigh = g_stage54EmptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

extern MapTileTextures g_stage54MapTileTextures;
extern uint32_t g_stage54FogLevels[];
extern MapRenderSettings g_stage54AreaDrawSettings[];
extern BackgroundLayerSettings **g_stage54BackgroundLayers[];
extern uint32_t *g_stage54Backdrops[];
extern EntitySpawn *g_stage54AreaEntities[];
extern AreaCamera g_stage54AreaCameras[];
extern AreaDoor *g_stage54AreaDoors[];

/* 0x800E72CC */
void EnterStage54Area(int mode)
{
    LoadMapRenderHeader(&g_stage54MapTileTextures, g_stage54FogLevels,
                        &g_stage54AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage54BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage54Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage54AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage54AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_stage54AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
