#include "area_camera.h"
#include "area_transition.h"
#include "audio_state.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "calinca_tundra_stage.h"
#include "callbacks.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "encounters.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "main_resource_slots.h"
#include "main_state_words.h"
#include "map_piece.h"
#include "message_ids.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "weapon.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FD7D4 */
/* One encounter number for each of the 32 random picks. */
uint8_t g_calincaTundraBEncounterPicks[32] = {
    0, 1, 1, 0, 0, 1, 0, 1, 1, 2, 0, 1, 0, 2, 1, 0, 0, 1, 2, 0, 1, 2, 1, 0, 2, 0, 1, 0, 1, 0, 2, 1,
};

/* 0x800FD7F4 */
/* One encounter number for each of the 32 random picks. */
uint8_t g_calincaTundraBEncounterPicks2[32] = {
    7, 8, 0, 2, 4, 1, 3, 2, 3, 6, 5, 1, 6, 4, 2, 5, 8, 4, 3, 5, 7, 8, 2, 0, 5, 7, 1, 2, 4, 6, 0, 3,
};

/* clang-format off */
/* 0x800FD0F4 */
EntitySpawn g_calincaTundraBLateEntities[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02                   , 0x7A, 0, 0, 0, { 0, 0, 0, 0 },  1472, -1152, -768, 3072 }, /* Gemeinschaft */
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, -7424, -1152,  768, 3072 }, /* Calinca train */
};
/* clang-format on */

/* clang-format off */
/* 0x800FD0CC */
EntitySpawn g_calincaTundraBMissionStartEntities[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02                   , 0x7A, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1152, -768, 3072 }, /* Gemeinschaft */
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, -7424, -1152,  768, 3072 }, /* Calinca train */
};
/* clang-format on */

extern SmallEntityFunc g_calincaTundraBSpawnerStates[];

extern MapTileTextures g_calincaTundraBMapTileTextures;
extern uint32_t g_calincaTundraBAreaFogLevels[];
extern MapRenderSettings g_calincaTundraBAreaDrawSettings[];
extern BackgroundLayerSettings **g_calincaTundraBBackgroundLayers[];
extern uint32_t *g_calincaTundraBBackdrops[];
extern EntitySpawn *g_calincaTundraBAreaEntities[];
extern AreaCamera g_calincaTundraBAreaCameras[];
extern AreaDoor *g_calincaTundraBAreaDoors[];

/* 0x800F49E4 */
void CalincaTundraBSpawner_Init(SmallEntity *self)
{
    ZeroWordRange(&self->data.words[0], &self->data.words[1]);
    ENTITY_START_STATE(self, self->variant + 1);
}

/* 0x800E7080 */
void SetupCalincaTundraB(void)
{
    g_actorTypes = g_calincaTundraBActorTypes;
    g_modelTypes = g_calincaTundraBModelTypes;
    g_objectTypes = g_calincaTundraBObjectTypes;
    g_unitTypes = g_calincaTundraBUnitTypes;
    g_smallTypes = g_calincaTundraBSmallTypes;
    g_stageSpawnTriggers = g_calincaTundraBSpawnTriggers;
    g_stageSpawnGroups = g_calincaTundraBSpawnGroups;
    g_stageEncounters = &g_calincaTundraBEncounters;
    g_areaSignals = g_calincaTundraBAreaSignals;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    if (g_gameplayState.storyProgress != 15)
        ResetSpawners(0x12);
    g_stageEventScenes = g_calincaTundraBEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_calincaTundraBVoiceClipsHigh;
    if (g_gameplayState.storyProgress == 15) {
        if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN))
            SetupStageAudio(MUSIC_CALINCA_TUNDRA_GEMEINSCHAFT, 0);
        else if (IsGameFlagSet(FLAG_STAGE53_SCENE_60_SEEN))
            SetupStageAudio(MUSIC_CALINCA_TUNDRA_GLYDE_CAR, 0);
        else
            SetupStageAudio(MUSIC_CALINCA_TUNDRA, AUDIO_HAS_BATTLE_MUSIC | MUSIC_CALINCA_TUNDRA_BATTLE << 8);
    } else
        SetupStageAudio(MUSIC_CALINCA_TUNDRA, AUDIO_HAS_BATTLE_MUSIC | MUSIC_CALINCA_TUNDRA_BATTLE << 8);
    g_minimapDrawer = DrawMinimapCalinca;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800F4A20 */
void CalincaTundraBSpawner_EnableSpawnsWhileXBelow1792(SmallEntity *self)
{
    switch (self->step) {
        case 0:
            g_stageEncounters->picks = g_calincaTundraBEncounterPicks;
        case 1:
            if (g_playerPosX.parts.units < 1792) {
                SetSpawnerKindsEnabled(2, 1);
                self->step = 2;
            }
            break;
        case 2:
            if (g_playerPosX.parts.units <= 1792) {
                return;
            }
            SetSpawnerKindsEnabled(2, 0);
            self->step = 1;
            return;
    }
}

/* 0x800F4ADC */
void CalincaTundraBSpawner_EnableSpawnsWhileXAboveMinus12288(SmallEntity *self)
{
    switch (self->step) {
        case 0:
            g_stageEncounters->picks = g_calincaTundraBEncounterPicks2;
        case 1:
            if (g_playerPosX.parts.units > -12288) {
                SetSpawnerKindsEnabled(2, 1);
                self->step = 2;
            }
            break;
        case 2:
            if (g_playerPosX.parts.units >= -12288) {
                return;
            }
            SetSpawnerKindsEnabled(2, 0);
            self->step = 1;
            return;
    }
}

/* 0x800E765C */
uint32_t PlayMissionStart(StageEventState *state, int message)
{
    switch (state->subStep) {
        case 0:
            ShowMissionBanner(84, 48, 1);
            BeginDialogueAtPosition(0, 0, 8, 0, message);
            state->subStep++;
            break;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_TOGGLE_UPDATE);
            state->subStep++;
            break;
        case 2:
            if (g_dialogueEvent.active == 0) {
                state->subStep++;
                HideMissionBanner();
                g_playerControlLock = 0;
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_ENABLE_UPDATE);
                return 1;
            }
            break;
        case 3:
            return 1;
    }
    return 0;
}

/* 0x800F49A8 */
void UpdateCalincaTundraBSpawner(SmallEntity *self)
{
    g_calincaTundraBSpawnerStates[self->state](self);
}

/* 0x800E71F4 */
void EnterCalincaTundraB_Area(int mode)
{
    LoadMapRenderHeader(&g_calincaTundraBMapTileTextures, g_calincaTundraBAreaFogLevels,
                        &g_calincaTundraBAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_calincaTundraBBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_calincaTundraBBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_calincaTundraBAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_calincaTundraBAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareCalincaTundraB_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaDoors = g_calincaTundraBAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
    g_areaZones = 0;
}

/* 0x800E7324 */
void PrepareCalincaTundraB_Area(void)
{
    unsigned cellIndex;
    unsigned area = g_gameplayState.location.bytes.area;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    if (area == 2)
        SetAreaAutoNav(255, 0, 0);
    else
        SetAreaAutoNav(0, g_calincaTundraBAutoNavTargets, g_calincaTundraBAutoNavExits);
    if (g_gameplayState.location.bytes.area == 1 && g_gameplayState.storyProgress >= 16) {
        cellIndex = g_mapCellCountX * (69 - g_mapCellMinZ) + 41;
        cellIndex -= g_mapCellMinX;
        SetMapPieceState(g_mapCells[cellIndex].attribute, 1);
    }
}

/* 0x800E747C */
void UpdateCalincaTundraB_Area2(StageEventState *state)
{
    if (IsGameFlagSet(FLAG_CALINCA_TRAIN_DESTROYED)) {
        StartEventScene(EVENT_SCENE_CALINCA_71);
        return;
    }
    if (!IsGameFlagSet(FLAG_TRAIN_BATTLE_STARTED)) {
        switch (state->step) {
            case 0:
                SpawnStageEntities(g_calincaTundraBMissionStartEntities, 2);
                /* (-7424, -1664, 768) in whole units: on top of the train. */
                FIObjectPlaced(&g_player); /* frame interpolation */
                g_player.position.components.x.value = 0xe3000000;
                g_player.position.components.y.value = 0xf9800000;
                g_player.position.components.z.value = 0x3000000;
                g_player.engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                state->step = 1;
                PlayMissionStart(state, MESSAGE_CALINCA_TUNDRA_B_PIRATE_TRAIN_MISSION);
                break;
            case 1:
                if (PlayMissionStart(state, MESSAGE_CALINCA_TUNDRA_B_PIRATE_TRAIN_MISSION)) {
                    state->step = 2;
                    state->subStep = 0;
                    SetGameFlag(FLAG_TRAIN_BATTLE_STARTED);
                    return;
                }
                break;
            case 2:
                SetPendingDiscFileSeek(0x137);
                state->phase = 3;
                break;
        }
    } else if (!IsGameFlagSet(0x585) && IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN)) {
        switch (state->step) {
            case 0:
                SpawnStageEntities(g_calincaTundraBLateEntities, 2);
                state->step = 1;
                SetPendingDiscFileSeek(0x139);
                break;
            case 1:
                FIObjectPlaced(&g_player); /* frame interpolation */
                g_player.position.components.x.value = 0xe3000000;
                g_player.position.components.y.value = 0xf9800000;
                g_player.position.components.z.value = 0x3000000;
                g_player.engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                state->step = 2;
                break;
            case 2:
                SetGameFlag(0x585);
                break;
        }
    }
}
