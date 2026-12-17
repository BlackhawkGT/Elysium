#include "background_layer_data.h"
#include "area_transition.h"
#include "dialogue_event.h"
#include "player.h"
#include "callbacks.h"
#include "entity.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "world_functions.h"
#include "abandoned_mine.h"
#include "trigger_spawner.h"
#include "stage_shared_values.h"
#include "manda_ruins_stage.h"
#include "scene_data.h"
#include "sound_names.h"
#include "main_resource_update_values.h"
#include "main_resource_updates.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E7574 */
void UpdateAbandonedMineArea0_Story0(StageEventState *state)
{
    int index;

    if (state->step == 0) {
        if (!IsGameFlagSet(FLAG_ABANDONED_MINE_ENTERED)) {
            SetGameFlag(FLAG_ABANDONED_MINE_AREA0_VISITED);
            SetGameFlag(FLAG_ABANDONED_MINE_ENTERED);
            SpawnStageEntities(g_abandonedMineArea0StartEntities, 2);
        }
        ClearGameFlag(FLAG_ROLL_KNOCKED_OUT_IN_THIS_STORY_PART);
        for (index = 0; index < 32; ++index)
            ClearGameFlag(index + FLAG_ALL_DOORS_LOCKED);
        state->step = 1;
    }
}

/* 0x800E7498 */
void UpdateAbandonedMineArea8(StageEventState *state)
{
    uint8_t step = state->step;

    switch (step) {
        case 0:
            if (IsGameFlagSet(FLAG_ABANDONED_MINE_HOVERJETS_CHEST_OPENED)) {
                SpawnTriggerGroup(8);
                state->step = 2;
                return;
            }
            break;
        case 1:
            if (!IsGameFlagSet(FLAG_ABANDONED_MINE_HOVERJETS_CHEST_OPENED) || g_dialogueEvent.active != 0)
                return;
            SpawnTriggerGroup(7);
            break;
        default:
            return;
    }
    ++state->step;
}

/* 0x800E7738 */
void UpdateAbandonedMineArea11_Story0(StageEventState *state)
{
    if (state->step == 0) {
        FadeAudioChannelsToLevel(AUDIO_CHANNELS_ALL_STREAMS, 163, 0, 0);
        if (IsGameFlagSet(FLAG_ABANDONED_MINE_AREA12_FIGHT_WON)) {
            if (!IsGameFlagSet(FLAG_ABANDONED_MINE_SCENE_54_SEEN)) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                SetGameFlag(FLAG_ABANDONED_MINE_SCENE_54_SEEN);
                StartEventScene(EVENT_SCENE_ABANDONED_MINE_54);
                state->step = 1;
                return;
            }
        } else if (!IsGameFlagSet(FLAG_ABANDONED_MINE_SCENE_51_SEEN)) {
            ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
            ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
            SetGameFlag(FLAG_ABANDONED_MINE_SCENE_51_SEEN);
            StartEventScene(EVENT_SCENE_ABANDONED_MINE_51);
            state->step = 1;
            return;
        } else {
            SpawnStageEntities(g_abandonedMineArea11Entities, 3);
        }
        state->step = 1;
    }
}

/* 0x800E780C */
void UpdateAbandonedMineArea12(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (IsGameFlagSet(FLAG_ABANDONED_MINE_AREA12_FIGHT_WON)) {
                state->step = 2;
                return;
            }
            if (IsGameFlagSet(FLAG_ABANDONED_MINE_AREA12_FIGHT_STARTED)) {
                state->step = 1;
                return;
            }
            ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
            ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
            SetGameFlag(FLAG_ABANDONED_MINE_AREA12_FIGHT_STARTED);
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            StartEventScene(EVENT_SCENE_ABANDONED_MINE_52);
            ++state->step;
            break;

        case 1:
            if (g_stageSharedValues.abandonedMine.area12Opponent != 0 &&
                ((EntityBody *)g_stageSharedValues.abandonedMine.area12Opponent)->life < 0) {
                StartEventScene(EVENT_SCENE_ABANDONED_MINE_53);
                SetGameFlag(FLAG_ABANDONED_MINE_AREA12_FIGHT_WON);
                ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
                state->step = 2;
                return;
            }
            break;
    }
}

/* 0x800E7604 */
void UpdateAbandonedMineArea1(StageEventState *state)
{
    Player *player = &g_player;
    switch (state->step) {
        case 0:
            g_stageSharedValues.abandonedMine.area1Character = 0;
            break;
        case 1:
            if (g_eventSceneFlags != 0) {
                return;
            }
            if (IsGameFlagSet(FLAG_ABANDONED_MINE_SCENE_50_SEEN)) {
                g_stageSharedValues.abandonedMine.area1Character = SpawnStageEntity(g_abandonedMineArea1LaterEntity);
                /* Scene 50 was already seen, so skip the step that waits to start it. */
                ++state->step;
            } else if (!IsGameFlagSet(FLAG_ABANDONED_MINE_AREA1_FIRST_VISIT)) {
                g_stageSharedValues.abandonedMine.area1Character =
                    SpawnStageEntity(g_abandonedMineArea1FirstVisitEntity);
                SetGameFlag(FLAG_ABANDONED_MINE_AREA1_FIRST_VISIT);
            } else {
                g_stageSharedValues.abandonedMine.area1Character = SpawnStageEntity(g_abandonedMineArea1ReturnEntity);
            }
            break;
        case 2:
            if (player->position.components.x.parts.units < 3072) {
                return;
            }
            SetGameFlag(FLAG_ABANDONED_MINE_SCENE_50_SEEN);
            StartEventScene(EVENT_SCENE_ABANDONED_MINE_50);
            break;
        default:
            return;
    }
    ++state->step;
}

/* 0x800E71B8 */
void SetupAbandonedMine(void)
{
    g_actorTypes = g_abandonedMineActorTypes;
    g_modelTypes = g_abandonedMineModelTypes;
    g_objectTypes = g_abandonedMineObjectTypes;
    g_unitTypes = g_abandonedMineUnitTypes;
    g_smallTypes = g_abandonedMineSmallTypes;
    g_stageSpawnTriggers = g_abandonedMineSpawnTriggers;
    g_stageSpawnGroups = g_abandonedMineSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_abandonedMineAreaSignals;
    g_stagePaletteFades = g_abandonedMinePaletteFades;
    g_cellZones = 0;
    ResetSpawners(1);
    g_stageEventScenes = g_abandonedMineEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_ABANDONED_MINE, 1);
    g_stageMapDrawer = DrawMapAbandonedMine;
    g_minimapDrawer = DrawMinimapAbandonedMine;
}

/* 0x800E7530 */
void UpdateAbandonedMineArea10(StageEventState *state)
{
    if (state->step == 0) {
        RestoreAudioChannelLevels(AUDIO_CHANNELS_ALL_STREAMS, 163, 0);
        state->step = 1;
    }
}

/* 0x800E793C */
void UpdateAbandonedMineArea11_Story1To20(StageEventState *state)
{
    if (state->step == 0) {
        FadeAudioChannelsToLevel(AUDIO_CHANNELS_ALL_STREAMS, 163, 0, 0);
        state->step = 1;
    }
}

/* 0x800E78E8 */
void UpdateAbandonedMineArea0_Story1To20(StageEventState *state)
{
    int i;
    if (state->step == 0) {
        for (i = 0; i < 32; ++i)
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED + i);
        state->step = 1;
    }
}

extern MapTileTextures g_abandonedMineMapTileTextures;
extern uint32_t g_abandonedMineAreaFogLevels[];
extern MapRenderSettings g_abandonedMineAreaDrawSettings[];
extern BackgroundLayerSettings **g_abandonedMineBackgroundLayers[];
extern uint32_t *g_abandonedMineBackdrops[];
extern EntitySpawn *g_abandonedMineAreaEntities[];
extern AreaCamera g_abandonedMineAreaCameras[];
extern AreaDoor *g_abandonedMineAreaDoors[];

/* 0x800E72C0 */
void EnterAbandonedMineArea(int mode)
{
    LoadMapRenderHeader(&g_abandonedMineMapTileTextures, g_abandonedMineAreaFogLevels,
                        &g_abandonedMineAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_abandonedMineBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_abandonedMineBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_abandonedMineAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_abandonedMineAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_abandonedMineAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
