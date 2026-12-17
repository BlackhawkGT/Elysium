#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "scene_data.h"
#include "stage_39.h"
#include "sound_names.h"

/* 0x800E72D8 */
void UpdateStage39(void)
{
    if (g_stageEventStep == 0) {
        if (g_gameplayState.storyProgress == 0 && g_gameplayState.location.bytes.area == 0) {
            StartEventScene(EVENT_SCENE_STAGE39_05);
        } else if (g_gameplayState.storyProgress == 17 && g_gameplayState.location.bytes.area == 1) {
            SetGameFlag(FLAG_STAGE39_SCENE_68_SEEN);
            StartEventScene(EVENT_SCENE_STAGE39_68);
        }
        g_stageEventStep = 1;
    }
}

/* 0x800E708C */
void SetupStage39(void)
{
    g_actorTypes = g_stage39ActorTypes;
    g_modelTypes = g_stage39ModelTypes;
    g_objectTypes = g_stage39EmptyObjectTypes;
    g_unitTypes = g_stage39UnitTypes;
    g_smallTypes = g_emptySmallTypes;
    g_stageSpawnTriggers = g_stage39SpawnTriggers;
    g_stageSpawnGroups = g_stage39SpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_emptyEventScenes;
    g_stageVoiceClips = g_stageVoiceClipList;
    g_stageVoiceClipsHigh = g_emptyVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
}

/* 0x800E7178 */
void EnterStage39Area(int mode)
{
    LoadMapRenderHeader(&g_stage39MapTileTextures, g_stage39FogLevels,
                        &g_stage39AreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_stage39BackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_stage39Backdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_stage39AreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_stage39AreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_stage39AreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_areaZones = 0;
}
