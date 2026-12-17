#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "controller.h"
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
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_data.h"
#include "message_functions.h"
#include "model_animation.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "event_scene_views.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sub_screen_state.h"
#include "units.h"
#include "weapon.h"
#include "world_units.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "kimotoma_stage_loading.h"
#include "stage_loading.h"
#include "sound_names.h"
#include "main_resource_bits.h"
#include "main_resource_update_values.h"
#include "trigger_spawner.h"


/* 0x800E7A70 */
void UpdateKimotomaB_Area0(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        if (IsGameFlagSet(0x5B4) != 0) {
            SetStageFlag(STAGE_FLAG_KIMOTOMA_B_AREA0_SERVBOT_GONE);
        }
        SpawnCountingGroup(0);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED) != 0) {
        if (IsStageFlagSet(STAGE_FLAG_KIMOTOMA_B_AREA0_SERVBOT_GONE) != 0) {
            SetGameFlag(0x5B4);
        }
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7EDC */
void UpdateKimotomaB_Area2_Story12(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7F50 */
void UpdateKimotomaB_Area3_Story12(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7FC4 */
void UpdateKimotomaB_Area4_Story12(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        FadeAudioChannelsToLevel(4, 546, 0, 0);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7714 */
void SetupKimotomaB(void)
{
    int mode;
    g_actorTypes = g_kimotomaBActorTypes;
    g_modelTypes = g_kimotomaBModelTypes;
    g_objectTypes = g_kimotomaBObjectTypes;
    g_unitTypes = g_kimotomaBUnitTypes;
    g_smallTypes = g_kimotomaBSmallTypes;
    g_stageSpawnTriggers = g_kimotomaBSpawnTriggers;
    g_stageSpawnGroups = g_kimotomaBSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(4);
    g_stageWalkRoutes = g_kimotomaBWalkRoutes;
    g_stageEventScenes = g_kimotomaBEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_kimotomaBVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    if (g_currentArea == 1)
        mode = !IsGameFlagSet(FLAG_KIMOTOMA_B_AREA1_ENEMIES_DEFEATED) ? 1 : 2;
    else
        mode = 0;
    SetStageAudioParameters(0x31, 0xFE, 2, mode);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

/* 0x800E7854 */
void EnterKimotomaB_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaBMapTileTextures, g_kimotomaBFogLevels,
                        &g_kimotomaBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(g_gameplayState.location.bytes.area < 2u);
    if (g_gameplayState.location.bytes.area < 2u)
        g_minimapDrawer = DrawMinimapOutdoor;
    else
        g_minimapDrawer = 0;
}
