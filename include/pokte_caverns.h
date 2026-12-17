#ifndef MML2_POKTE_CAVERNS_H
#define MML2_POKTE_CAVERNS_H

#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "state_tables.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "area_signal.h"

extern ActorFunc *g_pokteCavernsAActorTypes[];
extern ModelFunc *g_pokteCavernsAModelTypes[];
extern SceneObjectFunc g_pokteCavernsAObjectTypes[16];
extern UnitFunc g_pokteCavernsAUnitTypes[16];
extern SmallEntityFunc g_pokteCavernsASmallTypes[19];
extern SpawnTrigger *g_pokteCavernsASpawnTriggers[];
extern GroupSpawn *g_pokteCavernsALayout1SpawnGroups[];
extern GroupSpawn *g_pokteCavernsALayout2SpawnGroups[];
extern GroupSpawn *g_pokteCavernsASpawnGroups[];
extern AreaSignal g_pokteCavernsAAreaSignals[];
extern EventSceneStepFunc g_pokteCavernsAEventScenes[];

/* The ambush trigger keeps the actor it placed and waits for that actor's area signal. */
typedef struct PokteCavernsAAmbushTriggerData {
    struct Actor *placedActor;
} PokteCavernsAAmbushTriggerData;
#define POKTE_CAVERNS_A_AMBUSH_TRIGGER_DATA(e) ((PokteCavernsAAmbushTriggerData *)&(e)->data)

extern ActorFunc *g_pokteCavernsBActorTypes[];
extern ModelFunc *g_pokteCavernsBModelTypes[];
extern SceneObjectFunc g_pokteCavernsBObjectTypes[16];
extern UnitFunc g_pokteCavernsBUnitTypes[16];
extern SmallEntityFunc g_pokteCavernsBSmallTypes[16];
extern SpawnTrigger *g_pokteCavernsBSpawnTriggers[];
extern GroupSpawn *g_pokteCavernsBSpawnGroups[];
extern StagePaletteFade g_pokteCavernsBPaletteFades[];
extern EventSceneStepFunc g_pokteCavernsBEventScenes[];
extern MapTileTextures g_pokteCavernsBMapTileTextures;
extern uint32_t g_pokteCavernsBFogLevels[];
extern MapRenderSettings g_pokteCavernsBAreaDrawSettings[];
extern BackgroundLayerSettings **g_pokteCavernsBBackgroundLayers[];
extern uint32_t *g_pokteCavernsBBackdrops[];
extern EntitySpawn *g_pokteCavernsBAreaEntities[];
extern AreaCamera g_pokteCavernsBAreaCameras[];
extern AreaDoor *g_pokteCavernsBAreaDoors[];
extern EntitySpawn g_pokteCavernsBArea2FloatingTreasure[1];

void DrawMapPokteCaverns(void);
void DrawMapPokteCaverns_PokteCavernsB(void);
void PokteCavernsA_SpawnMirumijeeAmbushByPlayerZ(SmallEntity *trigger);

#endif
