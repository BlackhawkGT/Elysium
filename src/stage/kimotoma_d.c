#include "angles.h"
#include "area_transition.h"
#include "background_layer_data.h"
#include "background_layer_sources.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_descriptor_creation.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "kimotoma_d.h"
#include "kimotoma_stage_loading.h"
#include "map_piece.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sound_names.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "trigger_spawner.h"
#include "units.h"
#include "world_units.h"
#include "yosyonke_city.h"

/* 0x800E73C8 */
void UpdateKimotomaD_Area0(StageEventState *state)
{
    if (state->step == 0) {
        ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
        SetGameFlag(FLAG_KIMOTOMA_D_ENTERED);
        if (!IsGameFlagSet(0x5a8) && !IsGameFlagSet(0x5a0)) {
            SpawnStageEntities(g_kimotomaDArea0Townspeople, 2);
        } else {
            SpawnStageEntities(g_kimotomaDArea0Townspeople, 1);
        }
        state->step++;
    }
}

/* 0x800E70C0 */
void SetupKimotomaD(void)
{
    g_actorTypes = g_kimotomaDActorTypes;
    g_modelTypes = g_kimotomaDModelTypes;
    g_objectTypes = g_kimotomaDObjectTypes;
    g_unitTypes = g_kimotomaDUnitTypes;
    g_smallTypes = g_kimotomaDSmallTypes;
    g_stageSpawnTriggers = g_kimotomaDSpawnTriggers;
    g_stageSpawnGroups = g_kimotomaDSpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = 0;
    g_stagePaletteFades = 0;
    g_cellZones = 0;
    ResetSpawners(0);
    g_stageEventScenes = g_kimotomaDEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_kimotomaDVoiceClipsHigh;
    SetupStageAudio(MUSIC_NONE, 0);
    SetStageAudioParameters(MUSIC_KIMOTOMA_CRISIS, 0xFE, 2, 0);
    g_stageMapDrawer = DrawMapSaulKadaIsland;
}

extern MapTileTextures g_kimotomaDMapTileTextures;
extern uint32_t g_kimotomaDFogLevels[];
extern MapRenderSettings g_kimotomaDAreaDrawSettings[];
extern BackgroundLayerSettings **g_kimotomaDBackgroundLayers[];
extern uint32_t *g_kimotomaDBackdrops[];
extern EntitySpawn *g_kimotomaDAreaEntities[];
extern AreaCamera g_kimotomaDAreaCameras[];
extern AreaDoor *g_kimotomaDAreaDoors[];

/* 0x800E71C4 */
void EnterKimotomaD_Area(int mode)
{
    LoadMapRenderHeader(&g_kimotomaDMapTileTextures, g_kimotomaDFogLevels,
                        &g_kimotomaDAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_kimotomaDBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_kimotomaDBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_kimotomaDAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_kimotomaDAreaCameras[g_gameplayState.location.bytes.area]);
    PrepareKimotomaArea();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_areaDoors = g_kimotomaDAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(0);
}
