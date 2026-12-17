#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "weapon.h"
#include "world_functions.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"
#include "gameplay_state.h"
#include "icefield_c_area_spawns.h"
#include "icefield_c_stage.h"
#include "scene_data.h"
#include "stage_loading.h"
#include "trigger_spawner.h"
#include "map_streams.h"
#include "sound_names.h"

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
        SetupStageAudio(0x1D, AUDIO_MODE_EXTRA_EFFECT_VOICE);
        PlaySoundAlways(SOUND_ICEFIELD_AMBIENCE);
    } else
        SetupStageAudio(0x20, AUDIO_MODE_EXTRA_EFFECT_VOICE);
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
