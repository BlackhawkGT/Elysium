#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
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
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"
#include "area_camera.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "icefield_stage.h"
#include "main_state_words.h"
#include "map_streams.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "sound_names.h"

/* 0x800E78C4 */
void UpdateIcefieldA_Area0_Story2To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_icefieldAArea0Npcs, 2);
        if (!IsGameFlagSet(FLAG_ICEFIELD_A_HINT_28_SHOWN)) {
            SetGameFlag(FLAG_ICEFIELD_A_HINT_28_SHOWN);
            SpawnIcefieldMessageTrigger(MESSAGE_ICEFIELD_A_REAVERBOTS_GONE, 1, 1);
        }
        SpawnStageEntities(g_icefieldAArea0MessageTrigger, 1);
        state->step++;
    }
}

/* 0x800E79A4 */
int SpawnIcefieldMessageTrigger(uint16_t message, uint8_t lastStoryProgress, uint8_t dialogue)
{
    SmallEntity *messageTrigger;
    if (dialogue == 0) {
        messageTrigger = CreateSmallEntity();
        if (messageTrigger == 0)
            goto fail;
        messageTrigger->flags = 1;
        messageTrigger->type = 0x1b;
        messageTrigger->variant = 0;
        messageTrigger->extra.gameFlag = -1;
        messageTrigger->spawn.values.spawnValue = message;
        messageTrigger->spawn.settings.spawnSetting3 = lastStoryProgress;
        return 1;
    }
    messageTrigger = CreateSmallEntity();
    if (messageTrigger == 0) {
    fail:
        return 0;
    }
    messageTrigger->flags = 1;
    messageTrigger->type = 0x1d;
    messageTrigger->variant = 0;
    messageTrigger->spawn.values.spawnValue = message;
    messageTrigger->spawn.settings.spawnSetting3 = 1;
    return 1;
}

/* 0x800E7740 */
void UpdateIcefieldA_Area0_Story1(StageEventState *state)
{
    if (state->step != 0)
        return;

    SpawnStageEntities(&g_icefieldASpawns[0], 1);
    if (!IsGameFlagSet(FLAG_ICEFIELD_SNOWSTORM_SHOWN)) {
        SpawnStageEntities(&g_icefieldASpawns[1], 1);
        SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
    }

    if (IsGameFlagSet(FLAG_ICEFIELD_B_MESSAGE_DONE))
        SpawnTriggerGroup(1);
    else
        SpawnTriggerGroup(0);
    if (!IsGameFlagSet(FLAG_ICEFIELD_A_AREA0_FIRST_VISIT)) {
        SetGameFlag(FLAG_ICEFIELD_A_AREA0_FIRST_VISIT);
        if (!IsGameFlagSet(FLAG_ICEFIELD_A_HINT_1E_SHOWN)) {
            SetGameFlag(FLAG_ICEFIELD_A_HINT_1E_SHOWN);
            SpawnIcefieldMessageTrigger(MESSAGE_ICEFIELD_A_ARE_YOU_ALL_RIGHT, 1, 1);
        } else if (!IsGameFlagSet(FLAG_ICEFIELD_A_HINT_23_SHOWN)) {
            SetGameFlag(FLAG_ICEFIELD_A_HINT_23_SHOWN);
            SpawnIcefieldMessageTrigger(MESSAGE_ICEFIELD_A_BLOWN_OFF_COURSE, 1, 1);
        }
    }

    SpawnStageEntities(g_icefieldAArea0Story1MessageTrigger, 1);
    ++state->step;
}

/* 0x800E7848 */
void UpdateIcefieldA_Area1_Story1(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(&g_icefieldASpawns[2], 10);
        if (!IsGameFlagSet(FLAG_ICEFIELD_SNOWSTORM_SHOWN)) {
            SpawnStageEntities(&g_icefieldASpawns[1], 1);
            SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
        }
        ++state->step;
    }
}

/* 0x800E71C8 */
void SetupIcefieldA(void)
{
    unsigned i;
    g_actorTypes = g_icefieldAActorTypes;
    g_modelTypes = g_icefieldAModelTypes;
    g_objectTypes = g_icefieldAObjectTypes;
    g_unitTypes = g_icefieldAUnitTypes;
    g_smallTypes = g_icefieldASmallTypes;
    g_stageSpawnTriggers = g_icefieldASpawnTriggers;
    g_stageSpawnGroups = g_icefieldASpawnGroups;
    g_stageEncounters = &g_icefieldAEncounters;
    g_areaSignals = g_icefieldAAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = g_icefieldACellZones;
    ResetSpawners(0x15);
    g_stageEventScenes = g_icefieldAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_icefieldAVoiceClipsHigh;
    if (g_storyProgress <= 1u) {
        SetupStageAudio(0x1D, AUDIO_MODE_EXTRA_EFFECT_VOICE);
        PlaySoundAlways(SOUND_ICEFIELD_AMBIENCE);
    } else
        SetupStageAudio(0x20, AUDIO_MODE_EXTRA_EFFECT_VOICE);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapForbiddenIsland;
    g_stageMapDrawer = DrawMapForbiddenIsland;
}

/* 0x800E7370 */
void EnterIcefieldA_Area(int mode)
{
    void *resource;
    LoadMapRenderHeader(&g_icefieldAMapTileTextures, g_icefieldAFogLevels,
                        &g_icefieldAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_icefieldABackgroundLayers[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.storyProgress <= 1u)
        resource = g_icefieldAOpeningBackdrops[g_gameplayState.location.bytes.area];
    else
        resource = g_icefieldABackdrops[g_gameplayState.location.bytes.area];
    SetBackgroundGradient(resource);
    SpawnAreaEntities((const struct Descriptor *)g_icefieldAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_icefieldAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareIcefieldA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_icefieldAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
