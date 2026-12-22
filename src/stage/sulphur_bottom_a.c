#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"
#include "trigger_spawner.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800E729C */
void PrepareSulphurBottomA_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xff, 0, 0);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_A_IN_AREA2);
    ClearGameFlag(FLAG_SULPHUR_BOTTOM_A_IN_AREA3);
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    switch (g_gameplayState.location.bytes.area) {
        case 0:
            if (g_gameplayState.storyProgress < 17) {
                if (!IsGameFlagSet(FLAG_SULPHUR_BOTTOM_A_DOOR_1_UNLOCKED))
                    SetGameFlag(FLAG_DOOR_LOCKED(1));
                else
                    ClearGameFlag(FLAG_DOOR_LOCKED(1));
            } else {
                ClearGameFlag(FLAG_DOOR_LOCKED(1));
            }
            SetGameFlag(FLAG_DOOR_LOCKED(2));
            return;
        case 1:
            if (IsGameFlagSet(ITEM_FLAG_BASE + ITEM_THIRD_KEY) || g_gameplayState.storyProgress >= 14) {
                SetGameFlag(0xe4);
                return;
            }
            break;
        case 2:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_A_IN_AREA2);
            return;
        case 3:
            SetGameFlag(FLAG_SULPHUR_BOTTOM_A_IN_AREA3);
    }
}

/* 0x800E7040 */
void SetupSulphurBottomA(void)
{
    g_actorTypes = g_sulphurBottomActorTypes;
    g_modelTypes = g_sulphurBottomModelTypes;
    g_objectTypes = g_sulphurBottomAObjectTypes;
    g_unitTypes = g_sulphurBottomAUnitTypes;
    g_smallTypes = g_sulphurBottomASmallTypes;
    g_stageSpawnTriggers = g_sulphurBottomSpawnTriggers;
    g_stageSpawnGroups = g_sulphurBottomSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_sulphurBottomWalkRoutes;
    g_stageEventScenes = g_sulphurBottomAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_SULPHUR_BOTTOM, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapSulphurBottom;
}

void SetupSulphurBottomB(void)
{
    g_actorTypes = g_sulphurBottomBSulphurBottomActorTypes;
    g_modelTypes = g_sulphurBottomBSulphurBottomModelTypes;
    g_objectTypes = g_sulphurBottomAObjectTypes;
    g_unitTypes = g_sulphurBottomAUnitTypes;
    g_smallTypes = g_sulphurBottomASmallTypes;
    g_stageSpawnTriggers = g_sulphurBottomBSulphurBottomSpawnTriggers;
    g_stageSpawnGroups = g_sulphurBottomBSulphurBottomSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageWalkRoutes = g_sulphurBottomBSulphurBottomWalkRoutes;
    g_stageEventScenes = g_sulphurBottomAEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_SULPHUR_BOTTOM, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapSulphurBottom;
}

/* 0x800E7140 */
void EnterSulphurBottomA_Area(int mode)
{
    LoadMapRenderHeader(&g_sulphurBottomAMapTileTextures, g_sulphurBottomAFogLevels,
                        &g_sulphurBottomAAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_sulphurBottomABackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_sulphurBottomABackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_sulphurBottomAAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_sulphurBottomAAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareSulphurBottomA_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_sulphurBottomAAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
    g_minimapDrawer = g_gameplayState.location.bytes.area == 0 ? DrawMinimapSulphurBottom : 0;
}

/* 0x800E73B0 */
void UpdateSulphurBottomA(void)
{
    g_sulphurBottomAAreaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](&g_stageEventState);
    if (g_eventSceneFlags == 0 && IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* 0x800E7324 in DAT/ST0CT.BIN */
void UpdateStageAreaSpawn(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeCStageAreaSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaSpawn_IcefieldC(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_stageAreaSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaSpawn_YosyonkeD(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaSpawn_CalincaTundraA(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_calincaTundraAStageAreaSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaSpawn_PoktePlains(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_poktePlainsStageAreaSpawn, 1);
        state->step++;
    }
}

void UpdateStageAreaSpawn_SulphurBottomA(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawn, 1);
        state->step++;
    }
}

/* 0x800E7520 */
void SulphurBottomA_UpdateGuestDeck_Story2To4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawn, 1);
        state->step++;
    }
}

/* 0x800E7434 */
void SulphurBottomA_UpdateGuestDeck_Story2To4_3(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawn, 1);
        state->step++;
    }
}

/* 0x800E760C */
void SulphurBottomA_UpdateGuestDeck_Story2To4_5(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawn, 1);
        state->step++;
    }
}

/* 0x800E74D4 */
void UpdateSulphurBottomA_Area3_Story2To4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAArea3Story2To4Actor, 1);
        state->step++;
    }
}

/* 0x800E75C0 */
void UpdateSulphurBottomA_Area3_Story5To10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAArea3Story5To10Actor, 1);
        state->step++;
    }
}

/* 0x800E76A4 */
void UpdateSulphurBottomA_Area2(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAArea2Actor, 1);
        state->step++;
    }
}

/* 0x800E756C */
void UpdateSulphurBottomA_Area1_Story5To10(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7480 */
void UpdateSulphurBottomA_Area1_Story2To4(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7658 */
void UpdateSulphurBottomA_Area1_Story11To13(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_sulphurBottomAStageAreaSpawnPair, 2);
        state->step++;
    }
}

/* 0x800E7790 */
void SulphurBottomA_DoNothing(StageEventState *state)
{
}

/* 0x800E7798 */
void SulphurBottomA_DoNothing2(StageEventState *state)
{
}

/* 0x800E75B8 */
void SulphurBottomA_DoNothing3(StageEventState *state)
{
}

/* 0x800E74CC */
void SulphurBottomA_DoNothing4(StageEventState *state)
{
}

/* 0x800E76F0 */
void SulphurBottomA_DoNothing5(StageEventState *state)
{
}

/* 0x800E77A0 */
void SulphurBottomA_DoNothing6(StageEventState *state)
{
}

/* 0x800E77A8 */
void SulphurBottomA_DoNothing7(StageEventState *state)
{
}

/* 0x800E77B0 */
void SulphurBottomA_DoNothing8(StageEventState *state)
{
}

/* 0x800E77B8 */
void SulphurBottomA_DoNothing9(StageEventState *state)
{
}
