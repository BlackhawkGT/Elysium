#include "angles.h"
#include "area_transition.h"
#include "audio_listener.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "compact_scene_work.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "icefield_c_area_spawns.h"
#include "icefield_c_stage.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_e_stage_flags.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_struct.h"
#include "quailbon.h"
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
#include "weapon.h"
#include "world_functions.h"
#include "world_units.h"

int IsPlayerInRectangleArea(void);

/* 0x800FCED4 */
/* Delays are in frames; 65535 ends the list and restarts it. */
uint16_t g_mammooSpawnerSpawnDelays[11] = { 95, 80, 130, 95, 80, 130, 95, 80, 95, 145, 65535 };

/* 0x800E72E8 */
void SetupIcefieldC(void)
{
    unsigned i;
    g_actorTypes = g_icefieldCActorTypes;
    g_modelTypes = g_icefieldCModelTypes;
    g_objectTypes = g_icefieldCObjectTypes;
    g_unitTypes = g_icefieldCUnitTypes;
    g_smallTypes = g_icefieldCSmallTypes;
    g_stageSpawnTriggers = g_icefieldCSpawnTriggers;
    g_stageSpawnGroups = g_icefieldCSpawnGroups;
    g_stageEncounters = &g_icefieldCEncounters;
    g_areaSignals = g_icefieldCAreaSignals;
    g_stagePaletteFades = g_icefieldCPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x10);
    g_stageEventScenes = g_icefieldCEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_icefieldCVoiceClipsHigh;
    if (g_storyProgress <= 1u) {
        SetupStageAudio(MUSIC_FORBIDDEN_ISLAND, AUDIO_MODE_EXTRA_EFFECT_VOICE);
        PlaySoundAlways(SOUND_ICEFIELD_AMBIENCE);
    } else
        SetupStageAudio(MUSIC_FORBIDDEN_ISLAND_CALM, AUDIO_MODE_EXTRA_EFFECT_VOICE);
    for (i = 0; i < 256; ++i)
        ((uint8_t *)g_lightPattern)[i] = rcossin_tbl[(i * 16 & ANGLE_MASK) * 2] / 80;
    g_minimapDrawer = DrawMinimapForbiddenIsland;
    g_stageMapDrawer = DrawMapForbiddenIsland;
}

/* 0x800E7490 */
void EnterIcefieldC_Area(int mode)
{
    void *resource;
    LoadMapRenderHeader(&g_icefieldCMapTileTextures, g_icefieldCFogLevels,
                        &g_icefieldCAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_icefieldCBackgroundLayers[g_gameplayState.location.bytes.area]);
    if (g_gameplayState.storyProgress <= 1u)
        resource = g_icefieldCOpeningBackdrops[g_gameplayState.location.bytes.area];
    else
        resource = g_icefieldCBackdrops[g_gameplayState.location.bytes.area];
    SetBackgroundGradient(resource);
    SpawnAreaEntities((const struct Descriptor *)g_icefieldCAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_icefieldCAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareIcefieldC_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    if (g_gameplayState.storyProgress <= 1u)
        g_icefieldCArea0ExitArea = 1;
    else
        g_icefieldCArea0ExitArea = 2;
    g_areaDoors = g_icefieldCAreaDoors[g_currentArea];
    SelectSpecialWeaponMode(1);
}

/* 0x800E7610 */
void PrepareIcefieldC_Area(void)
{
    uint8_t *cell;
    unsigned i;
    uint8_t pieceCells[6] = { 0x3b, 0x4f, 0x3f, 0x4d, 0x44, 0x50 };
    if (g_storyProgress < 2) {
        SetAreaAutoNav(1, g_icefieldCEarlyAutoNavAreas, g_icefieldCEarlyAutoNavExits);
    } else {
        SetAreaAutoNav(1, g_icefieldCLateAutoNavAreas, g_icefieldCLateAutoNavExits);
    }
    if (g_currentArea == 0) {
        i = 0;
        cell = pieceCells;
        do {
            SetMapPieceState(
                g_mapCells[g_mapCellCountX * (cell[1] - g_mapCellMinZ) + (cell[0] - g_mapCellMinX)].attribute, 0);
            cell += 2;
            i++;
        } while (i < 3);
    }
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
}

static inline int IcefieldMammoosStillAlive(StageEventState *event)
{
    short i;
    short alive = 0;
    for (i = 0; i < 3; i++) {
        if (*(signed char *)event->entities[i].bytes != 0) {
            alive = 1;
            break;
        }
    }
    return alive;
}

/* 0x800F85E8 */
void MammooSpawner_SpawnOnTimer(SmallEntity *self)
{
    Actor *actor;
    MammooSpawnerWork *work = (MammooSpawnerWork *)&self->data;
    if (work->timer == g_mammooSpawnerSpawnDelays[work->delayIndex]) {
        if (IsPlayerInRectangleArea()) {
            work->timer = 0;
            ++work->delayIndex;
            if (g_mammooSpawnerSpawnDelays[work->delayIndex] == 65535)
                work->delayIndex = 0;
            actor = CreateActor();
            if (actor) {
                actor->flags = 1;
                actor->type = 0x34;
                actor->variant = 0;
                actor->subtype = 1;
                actor->spawnFlags |= SPAWN_STAGE_TYPE | 2;
                return;
            }
        }
    } else
        ++work->timer;
}

/* 0x800F86C4 */
int IsPlayerInRectangleArea(void)
{
    if ((unsigned)(g_player.position.components.z.parts.units - 1536) <= 1536 &&
        (unsigned)(g_player.position.components.x.parts.units - 4096) <= 7424)
        return 1;
    return 0;
}

/* 0x800F84AC */
void SpawnHorokkoWhenPlayerNear(SmallEntity *self)
{
    uint16_t spawnHeading;
    Actor *actor;
    int distanceXZ;
    EntityPosition position;
    position.x.value = (int)self->position.x << 16;
    position.y.value = (int)self->position.y << 16;
    position.z.value = (int)self->position.z << 16;
    distanceXZ = GetDistanceXZ(&position, &g_player.position.coordinates);
    if (distanceXZ <= 1024) {
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = 1;
            actor->type = 5;
            actor->spawnFlags |= SPAWN_STAGE_TYPE | 2;
            actor->subtype = 0;
            actor->variant = 2;
            actor->statsRow = 0;
            actor->spawn.settings.spawnSetting = self->variant;
            actor->previousRotation.pitch = 0;
            actor->rotation.pitch = 0;
            spawnHeading = self->extra.heading;
            actor->previousRotation.roll = 0;
            actor->previousRotation.heading = spawnHeading;
            actor->rotation.heading = spawnHeading;
            actor->rotation.roll = 0;
            actor->position.coordinates = position;
            PlaySoundAt(SOUND_RISE_FROM_GROUND, &actor->position.coordinates);
            RemoveSmallEntity(self);
        }
    }
}

/* 0x800E7A34 */
void UpdateIcefieldC_Area2_Story1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            state->step++;
            break;
        case 1:
            if (IsGameFlagSet(FLAG_ICEFIELD_C_RUSH_MAMMOO_DEFEATED) != 0) {
                state->entities[0].body->state = 2;
                StartEventScene(EVENT_SCENE_FORBIDDEN_ISLAND_29);
                state->step = 0xff;
            }
            break;
    }
}

/* 0x800E7968 */
void UpdateIcefieldC_Area1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_icefieldCSnowstormOverlay, 1);
            SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
            SpawnStageEntities(&g_icefieldCArea0Spawns.otherEntities[3], 1);
            SpawnStageEntities(g_icefieldCArea0Spawns.otherEntities, 3);
            SpawnStageEntities(g_icefieldCArea0Spawns.area1MessageTrigger, 1);
            SetGameFlag(FLAG_ICEFIELD_C_AREA1_ENTERED);
            state->step++;
            break;
        case 1:
            if (IsGameFlagSet(0x590)) {
                state->step = 2;
                return;
            }
            if (IsGameFlagSet(FLAG_ICEFIELD_C_PROP_EXAMINED)) {
                StartEventScene(EVENT_SCENE_FORBIDDEN_ISLAND_28);
                state->step = 255;
                return;
            }
            break;
    }
}

/* 0x800E7798 */
void UpdateIcefieldC_Area0(StageEventState *event)
{
    CellArea zones[2] = { { -10, 4, 4, 5 }, { 6, 10, 2, 1 } };
    switch (event->step) {
        case 0:
            SpawnStageEntities(g_icefieldCSnowstormOverlay, 1);
            SetGameFlag(FLAG_ICEFIELD_SNOWSTORM_SHOWN);
            SpawnStageEntities(g_icefieldCArea0MessageTrigger, 1);
            event->step++;
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) != 0) {
                SpawnStageEntities(g_icefieldCLateHorokkoSpawners, 6);
            } else {
                SpawnStageEntities(g_icefieldCHorokkoSpawners, 6);
                SpawnStageEntities(g_icefieldCArea0MammooSpawner, 1);
            }
        case 1:
            if (IsInCellArea(g_playerPos, &zones[0]) == 0 && IsInCellArea(g_playerPos, &zones[1]) == 0) {
                return;
            }
            SpawnStageEntities(g_icefieldCMammoos, 3);
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) == 0) {
                SpawnStageEntities(g_icefieldCArea0FlickeringBarrier, 1);
            }
            event->step++;
            break;
        case 2:
            if (IsGameFlagSet(FLAG_ICEFIELD_C_AREA1_ENTERED) == 0) {
                if (IcefieldMammoosStillAlive(event) != 0) {
                    return;
                }
                event->entities[15].body->state = 2;
                event->step = 0xff;
            } else {
                event->step = 0xff;
            }
            break;
    }
}

/* 0x800F85D4 */
void MammooSpawner_Init(SmallEntity *self)
{
    self->data.words[1] = 0;
    self->data.words[0] = 0;
    ENTITY_START_STATE(self, 1);
}

extern SmallEntityFunc g_mammooSpawnerStates[];

/* 0x800F8598 */
void UpdateMammooSpawner(SmallEntity *self)
{
    g_mammooSpawnerStates[self->state](self);
}
