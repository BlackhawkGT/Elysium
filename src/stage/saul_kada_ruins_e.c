#include "background_layer_data.h"
#include "frame_counter.h"
#include "ps1_libc.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "saul_kada_ruins_de_loading.h"
#include "saul_kada_ruins_loading.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"
#include "map_tile_work.h"
#include "saul_kada_scene_colors.h"
#include "area_transition.h"
#include "sound_names.h"
#include "saul_kada_ruins_map.h"
#include "trigger_spawner.h"
#include "background_layer_sources.h"
#include "entity_descriptor_creation.h"


/* 0x800E70DC */
void SetupSaulKadaRuinsE(void)
{
    g_actorTypes = g_saulKadaRuinsEActorTypes;
    g_modelTypes = g_saulKadaRuinsEModelTypes;
    g_objectTypes = g_saulKadaRuinsEObjectTypes;
    g_unitTypes = g_saulKadaRuinsEUnitTypes;
    g_smallTypes = g_saulKadaRuinsESmallTypes;
    g_stageSpawnTriggers = g_saulKadaRuinsESpawnTriggers;
    g_stageSpawnGroups = g_saulKadaRuinsESpawnGroups;
    g_stageEncounters = 0;
    g_areaSignals = g_saulKadaRuinsEAreaSignals;
    g_stagePaletteFades = g_saulKadaRuinsEPaletteFades;
    g_cellZones = 0;
    ResetSpawners(0x15);
    g_stageEventScenes = g_saulKadaRuinsEEventScenes;
    g_stageVoiceClips = 0;
    g_stageVoiceClipsHigh = g_saulKadaRuinsEVoiceClipsHigh;
    SetupStageAudio(MUSIC_SAUL_KADA_RUINS, 1);
    g_stageMapDrawer = DrawMapSaulKadaRuins;
    g_minimapDrawer = DrawMinimapSaulKadaRuins;
}

#define TINT_VERTEX_BY_HEIGHT(point, color)                                                                      \
    {                                                                                                            \
        unsigned int shift = g_mapScaleShift;                                                                    \
        int value = (point)[1];                                                                                  \
        if (value > (int32_t)(0xfffffc01u << shift)) {                                                           \
            int noise;                                                                                           \
            value = -value;                                                                                      \
            noise = (g_sinTable64[((((point)[0] + (point)[2]) >> 5) + g_frameCounter * 2) & 0x3f] >> 6) - 0x1c0; \
            value >>= shift;                                                                                     \
            value += noise;                                                                                      \
            value = abs(value);                                                                                  \
            (color)[0] = 0xffu - ((value >> 3) & 0x7f);                                                          \
            (color)[1] = 0x9fu - ((value >> 5) & 0x1f);                                                          \
            (color)[2] = 0x8fu - ((value >> 6) & 0xf);                                                           \
        }                                                                                                        \
    }

/* 0x800E71EC */
void UpdateSaulKadaRuinsSceneColors(void)
{
    TileDrawWork *work = g_mapTileWork;

    TINT_VERTEX_BY_HEIGHT(&work->v[0].x, (uint8_t *)&work->col[0]);
    TINT_VERTEX_BY_HEIGHT(&work->v[1].x, (uint8_t *)&work->col[1]);
    TINT_VERTEX_BY_HEIGHT(&work->v[2].x, (uint8_t *)&work->col[2]);
    TINT_VERTEX_BY_HEIGHT(&work->v[3].x, (uint8_t *)&work->col[3]);
}

extern MapTileTextures g_saulKadaRuinsEMapTileTextures;
extern uint32_t g_saulKadaRuinsEFogLevels[];
extern MapRenderSettings g_saulKadaRuinsEAreaDrawSettings[];
extern BackgroundLayerSettings **g_saulKadaRuinsEBackgroundLayers[];
extern uint32_t *g_saulKadaRuinsEBackdrops[];
extern EntitySpawn *g_saulKadaRuinsEAreaEntities[];
extern AreaCamera g_saulKadaRuinsEAreaCameras[];
extern AreaDoor *g_saulKadaRuinsEAreaDoors[];

/* 0x800E7500 */
void EnterSaulKadaRuinsE_Area(int mode)
{
    LoadMapRenderHeader(&g_saulKadaRuinsEMapTileTextures,
                        g_currentArea == 0 ? g_saulKadaRuinsESaulKadaRuinsArea0FogLevels : g_saulKadaRuinsEFogLevels,
                        &g_saulKadaRuinsEAreaDrawSettings[g_gameplayState.location.bytes.area]);
    SetupBackgroundLayers(g_saulKadaRuinsEBackgroundLayers[g_gameplayState.location.bytes.area]);
    SetBackgroundGradient(g_saulKadaRuinsEBackdrops[g_gameplayState.location.bytes.area]);
    SpawnAreaEntities((const struct Descriptor *)g_saulKadaRuinsEAreaEntities[g_gameplayState.location.bytes.area],
                      (signed char)g_areaTransition.placement);
    if (mode >= 0)
        InitializeAreaCamera(&g_saulKadaRuinsEAreaCameras[g_gameplayState.location.bytes.area]);
    ResetStageAreaEvents();
    SelectSpawnTriggers(g_gameplayState.location.bytes.area);
    g_areaZones = 0;
    g_mapTileColorAdjust = UpdateSaulKadaRuinsSceneColors;
    g_areaDoors = g_saulKadaRuinsEAreaDoors[g_gameplayState.location.bytes.area];
    SelectSpecialWeaponMode(1);
}
