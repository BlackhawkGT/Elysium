#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "dialogue_event.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "sulphur_bottom_stage.h"
#include "yosyonke_city.h"
#include "yosyonke_d.h"

extern MapTileTextures g_yosyonkeDMapTileTextures;
extern uint32_t g_yosyonkeDFogLevels[];
extern MapRenderSettings g_yosyonkeDAreaDrawSettings[];
extern BackgroundLayerSettings **g_yosyonkeDBackgroundLayers[];
extern uint32_t *g_yosyonkeDBackdrops[];
extern EntitySpawn *g_yosyonkeDAreaEntities[];
extern AreaCamera g_yosyonkeDAreaCameras[];
extern AreaDoor *g_yosyonkeDAreaDoors[];

/* 0x800E74F4 */
void UpdateYosyonkeD_JoesRoom_Story1(StageEventState *state)
{
    switch (state->step) {
        case 0:
            if (!IsGameFlagSet(FLAG_JOES_ROOM_SCENE_12_SEEN)) {
                SetGameFlag(FLAG_JOES_ROOM_SCENE_12_SEEN);
                StartEventScene(EVENT_SCENE_CALINCA_12);
                state->step = 1;
            } else {
                state->step = 2;
            }
            SpawnStageEntities(g_yosyonkeDJoesRoomActors, 1);
            break;
        case 1:
            PlaySoundAlways(MUSIC_YOSYONKE_INDOORS);
            state->step = 2;
            break;
    }
}

/* 0x800E7720 */
void UpdateYosyonkeD_JoesRoom_Story15To20(StageEventState *state)
{
    switch (state->step) {
        case 0:
            SpawnStageEntities(g_yosyonkeDJoesRoomActors, 2);
            state->step++;
            break;
        case 1:
            if (g_dialogueEvent.active == 0 && IsGameFlagSet(FLAG_JOES_ROOM_SCENE_REQUESTED)) {
                StartEventScene(EVENT_SCENE_CALINCA_73);
                ClearGameFlag(FLAG_JOES_ROOM_SCENE_REQUESTED);
                return;
            }
            break;
    }
}

/* 0x800E70BC */
void SetupYosyonkeD(void)
{
    g_actorTypes = g_yosyonkeDActorTypes;
    g_modelTypes = g_yosyonkeDModelTypes;
    g_objectTypes = g_yosyonkeDObjectTypes;
    g_unitTypes = g_yosyonkeDUnitTypes;
    g_smallTypes = g_yosyonkeDSmallTypes;
    g_stageSpawnTriggers = g_yosyonkeDSpawnTriggers;
    g_stageSpawnGroups = g_yosyonkeDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_yosyonkeDEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    if (g_storyProgress == 1 && !IsGameFlagSet(FLAG_JOES_ROOM_SCENE_12_SEEN))
        SetupStageAudio(MUSIC_NONE, 0);
    else
        SetupStageAudio(MUSIC_YOSYONKE_INDOORS, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapCalinca;
}

/* 0x800E7300 */
void PrepareYosyonkeD_Area(void)
{
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0, g_yosyonkeDAutoNavAreas, g_yosyonkeDAutoNavExits);
    ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
    ClearGameFlag(FLAG_DOOR_LOCKED(1));
}

/* 0x800E71D0 */
void EnterYosyonkeD_Area(int mode)
{
    LoadMapRenderHeader(&g_yosyonkeDMapTileTextures, g_yosyonkeDFogLevels,
                        &g_yosyonkeDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_yosyonkeDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_yosyonkeDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_yosyonkeDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_yosyonkeDAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareYosyonkeD_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_yosyonkeDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E762C */
void UpdateYosyonkeD_JoesRoom_Story2To14(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDJoesRoomActors, 3);
        state->step++;
    }
}

/* 0x800E76D4 */
void UpdateYosyonkeD_Area1_Story15To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaSpawn, 1);
        state->step++;
    }
}

/* 0x800E7584 */
void UpdateYosyonkeD_Area0_Story2To14(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_yosyonkeDStageAreaSecondSpawns, 3);
        state->step++;
    }
}

/* 0x800E7678 */
void UpdateYosyonkeD_Area0_Story15To20(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_yosyonkeDStageAreaFirstSpawn, 1);
        SpawnStageEntities(g_yosyonkeDStageAreaSecondSpawns, 3);
        state->step++;
    }
}
