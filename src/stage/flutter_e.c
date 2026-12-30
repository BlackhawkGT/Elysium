#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "flutter_map.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_runtime_state.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "player_views.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* clang-format off */
/* 0x800EF1F0 */
EntitySpawn g_flutterEDeckFires[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 0, 0, { 0, 8, 1, 0 }, -189, 0, 768, 0 }, /* fire on the Flutter */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 1, 8, 1, 0 }, -271, 0, -72, 0 }, /* fire on the Flutter */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 2, 8, 1, 0 }, -667, 0, 781, 0 }, /* fire on the Flutter */
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 0, 0, { 3, 8, 1, 0 },  342, 0, 864, 0 }, /* fire on the Flutter */
};
/* clang-format on */

/* clang-format off */
/* 0x800EF344 */
EntitySpawn g_flutterELivingRoomExtraFire[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 1, 0, 0, { 32, 10, 0, 0 }, 383, -152, -272, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF240 */
EntitySpawn g_flutterELivingRoomFires[13] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 0, 8, 1, 0 },  -112, -128,  384, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 0, 0, { 1, 8, 0, 0 },   432,    0,  432, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 2, 8, 1, 0 },    96,    0,  704, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 3, 8, 1, 0 },   336,    0,  640, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 4, 8, 1, 0 },  -408,    0,  152, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 0, 0, { 5, 8, 0, 0 },   408,  -96,  120, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 6, 8, 1, 0 },   416,    0,  264, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 7, 8, 1, 0 },  -304,    0,  432, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 8, 8, 1, 0 },  -384,    0, -168, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 9, 8, 1, 0 },  -112,  -32,  152, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 0, 0, { 10, 8, 0, 0 },   80,  -32,  152, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 1, 0, { 11, 8, 1, 0 }, -416,  -32,  512, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 2, 0, { 12, 8, 2, 0 },  368,    0, -160, 0 },
};
/* clang-format on */

/* 0x800E7B20 */
int ShowFlutterFireMessage(uint16_t message)
{
    SmallEntity *hint = CreateSmallEntity();
    if (hint) {
        SetGameFlag(0x681);
        hint->flags = 1;
        hint->type = 0x1b;
        hint->variant = 0;
        hint->extra.gameFlag = -1;
        hint->spawn.values.spawnValue = message;
        hint->spawn.settings.spawnSetting3 = 0;
        return 1;
    }
    return 0;
}

/* 0x800E71F4 */
void SetupFlutterE(void)
{
    g_actorTypes = g_flutterEActorTypes;
    g_modelTypes = g_flutterEModelTypes;
    g_objectTypes = g_flutterEObjectTypes;
    g_unitTypes = g_flutterEUnitTypes;
    g_smallTypes = g_flutterESmallTypes;
    g_stageSpawnTriggers = g_flutterESpawnTriggers;
    g_stageSpawnGroups = g_flutterESpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_flutterEEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_flutterEVoiceClipsHigh;
    SetupStageAudio(MUSIC_FLUTTER_FIRE_2, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapFlutter;
}

/* 0x800E72EC */
void EnterFlutterE_Area(int mode)
{
    LoadMapRenderHeader(&g_flutterEMapTileTextures, g_flutterEFogLevels,
                        &g_flutterEAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_flutterEBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_flutterEBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_flutterEAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_flutterEAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_flutterEAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(2);
}

/* 0x800E7B88 */
int TickTimerUntilDialogueEnds(uint16_t *counter, unsigned limit)
{
    if (*counter >= limit || g_playerLife == 0) {
        if (g_dialogueEvent.active == 0)
            return 1;
    } else {
        ++*counter;
    }
    return 0;
}

/* 0x800E744C */
void UpdateFlutterE(void)
{
    g_flutterFireCounters = &g_stageSharedValues.flutterFire;
    g_flutterEAreaScripts[g_gameplayState.location.bytes.area](&g_stageEventState);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7698 */
void UpdateFlutterE_LivingRoom(StageEventState *state)
{
    uint8_t step;
    int timedOut;
    FlutterFireState *counters;
    step = state->step;
    switch (step) {
        case 0:
            g_flutterFireCounters->firesBurning = 0;
            g_flutterFireCounters->extraFireTrigger = 0;
            g_flutterFireCounters->idleTimer = 0;
            g_flutterFireCounters->dataFlags = 0;
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SpawnStageEntities(g_flutterELivingRoomFires, 13);
            g_flutterFireCounters->firesBurning = 13;
            state->step++;
        case 1:
            if (g_flutterFireCounters->extraFireTrigger != 0) {
                SpawnStageEntities(g_flutterELivingRoomExtraFire, 1);
                g_flutterFireCounters->firesBurning++;
                state->step++;
            }
            timedOut = TickTimerUntilDialogueEnds(&g_flutterFireCounters->livingRoomTimer, 3600);
            if (timedOut != 0) {
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                return;
            }
            counters = g_flutterFireCounters;
            if (counters->livingRoomTimer == 2700) {
                counters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_SPRINKLERS_SOON);
                return;
            }
            timedOut = CheckFlutterIdleTimeout(state);
            if (timedOut == 0) {
                return;
            }
            ShowFlutterFireMessage(MESSAGE_FLUTTER_E_USE_FIRE_EXTINGUISHER);
            return;
        case 2:
            timedOut = TickTimerUntilDialogueEnds(&g_flutterFireCounters->livingRoomTimer, 3600);
            if (timedOut != 0) {
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                return;
            }
            counters = g_flutterFireCounters;
            if (counters->livingRoomTimer == 2700) {
                counters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_SPRINKLERS_SOON);
                return;
            }
            timedOut = CheckFlutterIdleTimeout(state);
            if (timedOut != 0) {
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_USE_FIRE_EXTINGUISHER);
                return;
            }
            if (g_flutterFireCounters->firesBurning != 0) {
                return;
            }
            ClearGameFlag(FLAG_DOOR_LOCKED(3));
            state->step++;
            break;
    }
}

/* 0x800E74B0 */
void UpdateFlutterE_Deck(StageEventState *state)
{
    switch (state->step) {
        case 0:
            ZeroWordRange(g_stageSharedValues.words, g_stageSharedValues.words + 15);
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SetGameFlag(FLAG_DOOR_LOCKED(5));
            SpawnStageEntities(g_flutterEDeckFires, 4);
            g_flutterFireCounters->firesBurning = 4;
            BeginDialogueAtPosition(0, 0, 1, 0, MESSAGE_FLUTTER_E_FIRE_EXTINGUISHER_ASK);
            state->step += 2;
            return;
        case 2:
            if (g_dialogueEvent.active == 0) {
                /* The Japanese banner sits 8 pixels lower. */
                ShowMissionBanner(84, g_englishVersion ? 40 : 48, 1);
                BeginDialogueAtPosition(0, 0, 9, 0, MESSAGE_FLUTTER_E_MISSION);
                state->step++;
                return;
            }
            break;
        case 3:
            if (g_dialogueEvent.active == 0) {
                HideMissionBanner();
                g_playerControlLock = 0;
                state->step++;
                return;
            }
            break;
        case 4:
            if (TickTimerUntilDialogueEnds(&g_flutterFireCounters->deckTimer, 1800) != 0) {
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                return;
            }
            if (g_flutterFireCounters->deckTimer == 1350) {
                g_flutterFireCounters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_SPRINKLERS_SOON);
                return;
            }
            if (CheckFlutterIdleTimeout(state) != 0) {
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_USE_FIRE_EXTINGUISHER);
                return;
            }
            if (g_flutterFireCounters->firesBurning != 0) {
                return;
            }
            ClearGameFlag(FLAG_DOOR_LOCKED(1));

        case 1:
            state->step++;
    }
}

/* 0x800E78A4 */
void UpdateFlutterE_Kitchen(StageEventState *state)
{
    switch (state->step) {
        case 3:
            return;
        case 0:
            g_flutterFireCounters->firesBurning = 0;
            g_flutterFireCounters->extraFireTrigger = 0;
            g_flutterFireCounters->idleTimer = 0;
            SetGameFlag(FLAG_DOOR_LOCKED(1));
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            SetGameFlag(FLAG_DOOR_LOCKED(3));
            SetGameFlag(FLAG_DOOR_LOCKED(4));
            SpawnStageEntities(g_flutterEKitchenFires, 5);
            g_flutterFireCounters->firesBurning = 5;
            SpawnStageEntities(g_flutterEKitchenData, 1);
            SpawnStageEntities(g_flutterEKitchenDialogueTrigger, 1);
            SetGameFlag(0x681);
            g_flutterFireCounters->dataFlags = 1;
            state->step++;
        case 1:
            if (IsGameFlagSet(0x681) == 0) {
                g_flutterFireCounters->dataFlags = 0;
                state->step++;
            }
            break;
        case 2:
            if (TickTimerUntilDialogueEnds(&g_flutterFireCounters->kitchenTimer, 5400) != 0) {
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                return;
            }
            if (g_flutterFireCounters->kitchenTimer == 2700) {
                g_flutterFireCounters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_SPRINKLERS_SOON);
                return;
            }
            if (g_flutterFireCounters->kitchenTimer == 4050) {
                g_flutterFireCounters->idleTimer = 0;
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_ALMOST_DONE);
                return;
            }
            if (CheckFlutterIdleTimeout(state) != 0) {
                ShowFlutterFireMessage(MESSAGE_FLUTTER_E_USE_FIRE_EXTINGUISHER);
                return;
            }
            if (g_flutterFireCounters->firesBurning == 0) {
                SetGameFlag(FLAG_FLUTTER_KITCHEN_FIRE_PUT_OUT);
                StartEventScene(EVENT_SCENE_FLUTTER_0D);
                state->step++;
            }
            break;
    }
}

/* clang-format off */
/* 0x800EF3E4 */
EntitySpawn g_flutterEKitchenDialogueTrigger[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1D, 0, 0, 0, { MESSAGE_FLUTTER_E_DATA_BURNING_UP, 0, 1, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF358 */
EntitySpawn g_flutterEKitchenFires[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 0, 8, 5, 0 }, 336, -96, -192, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 1, 8, 5, 0 }, 352,   0,  -88, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 2, 8, 5, 0 },  72,   0, -120, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 3, 8, 5, 0 }, 448, -96,  272, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x36, 0, 3, 0, { 4, 8, 5, 0 }, 352,   0,  464, 0 },
};
/* clang-format on */
