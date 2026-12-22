#include "area_camera.h"
#include "area_transition.h"
#include "background_layer_sources.h"
#include "background_layers.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "flutter_map.h"
#include "flutter_stages.h"
#include "game_functions.h"
#include "game_globals.h"
#include "race_state.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_event_reset.h"
#include "stage_event_state.h"
#include "stage_loading.h"
#include "trigger_spawner.h"

/* 0x800E7018 */
void SetupFlutterD(void)
{
    g_actorTypes = g_flutterDActorTypes;
    g_modelTypes = g_flutterDModelTypes;
    g_objectTypes = g_flutterCObjectTypes;
    g_unitTypes = g_flutterCUnitTypes;
    g_smallTypes = g_flutterCSmallTypes;
    g_stageSpawnTriggers = g_flutterDSpawnTriggers;
    g_stageSpawnGroups = g_flutterDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_flutterDEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = 0;
    SetupStageAudio(MUSIC_FLUTTER, 0);
    g_minimapDrawer = 0;
    g_stageMapDrawer = DrawMapFlutter;
}

/* 0x800E729C */
void UpdateFlutterD(void)
{
    g_flutterDAreaScripts[g_currentArea]();
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

/* 0x800E7238 */
void PrepareFlutterD_Area(void)
{
    signed char i;
    STAGE_EVENT_SET_STEP(&g_stageEventState, 0);
    SetAreaAutoNav(0xFF, 0, 0);
    i = 0;
    do {
        ClearGameFlag(i + FLAG_ALL_DOORS_LOCKED);
    } while (++i < 32);
}

/* 0x800E72FC */
void UpdateFlutterD_Hangar(void)
{
    EntitySpawn *placement = &g_flutterDHangarDropship;
    if (g_gameplayState.storyProgress > 0 && g_stageEventEntityTable.event.subStep == 0) {
        SpawnFlutterDActor(placement);
        g_stageEventEntityTable.event.subStep++;
    }
}

/* 0x800E7364 */
void SpawnFlutterDActor(EntitySpawn *placement)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = placement->flags;
        *(uint32_t *)&actor->type = *(uint32_t *)&placement->type;
        actor->spawn.spawnSettings = *(uint32_t *)&placement->settings;
        actor->position.components.x.value = (int)placement->x << 16;
        actor->position.components.y.value = (int)placement->y << 16;
        actor->position.components.z.value = (int)placement->z << 16;
        actor->rotation.heading = placement->heading;
        actor->rotation.roll = 0;
        actor->rotation.pitch = 0;
    }
}

/* 0x800E7108 */
void EnterFlutterD_Area(int mode)
{
    LoadMapRenderHeader(&g_flutterDMapTileTextures, g_flutterDFogLevels,
                        &g_flutterDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_flutterDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_flutterDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_flutterDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_flutterDAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareFlutterD_Area();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_flutterDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}

/* 0x800E72F4 */
void FlutterD_DoNothing(void)
{
}

/* 0x800E735C */
void FlutterD_DoNothing2(void)
{
}
