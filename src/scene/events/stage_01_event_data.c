#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"
#include "world_map_locations.h"

void Stage01Event_StartWorldMap(EventScene *scene);
void Stage01Event_PickDestination(EventScene *scene);
void Stage01Event_ChangeAreaAndFinish(EventScene *scene);

/* 0x800E92E4 */
WorldMapLocation g_worldMapYosyonkeALocation = { 0x08, 0, 27, 134, 0, -1408, -1025, 16, 3072 };

/* 0x800E92F4 */
WorldMapLocation g_worldMapIcefieldAEarlyLocation = { 0x10, 0, -148, 142, 2048, 2048, -881, -13312, 2048 };

/* 0x800E9304 */
WorldMapLocation g_worldMapIcefieldALocation = { 0x10, 0, -148, 142, 2048, 2048, -881, -13056, 2048 };

/* 0x800E9314 */
WorldMapLocation g_worldMapSulphurBottomDockLocation = { 0x3F, 0, -108, 40, 3072, 1024, -1537, 384, 3072 };

/* 0x800E9324 */
WorldMapLocation g_worldMapPoktePlainsLocation = { 0x24, 0, -79, -102, 2048, 6144, -1, 5376, 1024 };

/* 0x800E9334 */
WorldMapLocation g_worldMapNinoShipDockLocation = { 0x17, 0, 125, -92, 2048, -1808, -2049, -768, 1024 };

/* 0x800E9344 */
WorldMapLocation g_worldMapCalbaniaPlainsCLocation = { 0x23, 0, 212, -172, 2048, 0, -385, 4864, 1024 };

/* 0x800E9354 */
WorldMapLocation g_worldMapCalbaniaBaseFrontLocation = { 0x1F, 0, 197, -143, 2048, 64, -561, -2304, 1024 };

/* 0x800E9364 */
WorldMapLocation g_worldMapSaulKadaDesertLocation = { 0x48, 0, 23, -32, 3072, 2816, -544, -1536, 2048 };

/* 0x800E9374 */
WorldMapLocation g_worldMapKimotomaFLocation = { 0x3C, 3, 10, -14, 2048, 64, -1, 256, 1024 };

/* The destinations open at each point of the story; 0 ends a list. */
/* 0x800E9384 */
WorldMapLocation *g_worldMapLocationsStory0[8] = {
    &g_worldMapYosyonkeALocation,         &g_worldMapIcefieldAEarlyLocation,
    &g_worldMapSulphurBottomDockLocation, &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,      &g_worldMapCalbaniaPlainsCLocation,
    &g_worldMapSaulKadaDesertLocation,    0,
};

/* 0x800E93A4 */
WorldMapLocation *g_worldMapLocationsStory1[8] = {
    &g_worldMapYosyonkeALocation, &g_worldMapIcefieldAEarlyLocation, 0, 0, 0, 0, 0, 0,
};

/* 0x800E93C4 */
WorldMapLocation *g_worldMapLocationsStory2To3[8] = {
    &g_worldMapYosyonkeALocation,
    &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation,
    &g_worldMapPoktePlainsLocation,
    0,
    0,
    0,
    0,
};

/* 0x800E93E4 */
WorldMapLocation *g_worldMapLocationsStory4[8] = {
    &g_worldMapYosyonkeALocation,
    &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation,
    &g_worldMapPoktePlainsLocation,
    0,
    0,
    0,
    0,
};

/* 0x800E9404 */
WorldMapLocation *g_worldMapLocationsStory5To6[8] = {
    &g_worldMapYosyonkeALocation,
    &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation,
    &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,
    0,
    0,
    0,
};

/* 0x800E9424 */
WorldMapLocation *g_worldMapLocationsStory7To10[8] = {
    &g_worldMapYosyonkeALocation,
    &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation,
    &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,
    &g_worldMapCalbaniaPlainsCLocation,
    0,
    0,
};

/* 0x800E9444 */
WorldMapLocation *g_worldMapLocationsStory11To12[8] = {
    &g_worldMapYosyonkeALocation,         &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation, &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,      &g_worldMapCalbaniaPlainsCLocation,
    &g_worldMapSaulKadaDesertLocation,    0,
};

/* 0x800E9464 */
WorldMapLocation *g_worldMapLocationsStory13To16[8] = {
    &g_worldMapYosyonkeALocation,         &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation, &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,      &g_worldMapCalbaniaPlainsCLocation,
    &g_worldMapKimotomaFLocation,         0,
};

/* 0x800E9484 */
WorldMapLocation *g_worldMapLocationsStory17To18[8] = {
    &g_worldMapYosyonkeALocation,         &g_worldMapIcefieldALocation,
    &g_worldMapSulphurBottomDockLocation, &g_worldMapPoktePlainsLocation,
    &g_worldMapNinoShipDockLocation,      &g_worldMapCalbaniaBaseFrontLocation,
    &g_worldMapKimotomaFLocation,         0,
};

/* 0x800E94A4 */
WorldMapLocation **g_worldMapLocations[19] = {
    g_worldMapLocationsStory0,      g_worldMapLocationsStory1,      g_worldMapLocationsStory2To3,
    g_worldMapLocationsStory2To3,   g_worldMapLocationsStory4,      g_worldMapLocationsStory5To6,
    g_worldMapLocationsStory5To6,   g_worldMapLocationsStory7To10,  g_worldMapLocationsStory7To10,
    g_worldMapLocationsStory7To10,  g_worldMapLocationsStory7To10,  g_worldMapLocationsStory11To12,
    g_worldMapLocationsStory11To12, g_worldMapLocationsStory13To16, g_worldMapLocationsStory13To16,
    g_worldMapLocationsStory13To16, g_worldMapLocationsStory13To16, g_worldMapLocationsStory17To18,
    g_worldMapLocationsStory17To18,
};

/* 0x800E94F0 */
EventSceneStepFunc g_worldMapSteps[3] = {
    Stage01Event_StartWorldMap,
    Stage01Event_PickDestination,
    Stage01Event_ChangeAreaAndFinish,
};

/* 0x800E92A4 */
EntitySpawn g_worldMapCursor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x33, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800E92B8 */
EntitySpawn g_worldMapLinkedIcon[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x33, 0, 1, 0, { 0, 0, 0, 0 }, -106, 0, 40, 3072 },
};
/* clang-format on */

/* 0x800E92CC */
uintptr_t g_worldMapCameraScript[2] = {
    0,
    0xFFFFFFFF,
};

/* 0x800E92D4 */
EventStep g_worldMapTimeline[2] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, 0),
    EVENT_END,
};

void Stage01Event_PickYosyonke(EventScene *scene);
void Stage01Event_PickIcefield(EventScene *scene);
void Stage01Event_PickSulphurBottomDock(EventScene *scene);
void Stage01Event_PickPoktePlains(EventScene *scene);
void Stage01Event_PickNinoShipDock(EventScene *scene);
void Stage01Event_PickCalbania(EventScene *scene);
void Stage01Event_PickSaulKadaOrKimotoma(EventScene *scene);

/* 0x800E94FC */
/* Run when the player picks a destination, by its place in the open list. */
void (*g_worldMapDestinationRules[7])(EventScene *scene) = {
    Stage01Event_PickYosyonke,           Stage01Event_PickIcefield,     Stage01Event_PickSulphurBottomDock,
    Stage01Event_PickPoktePlains,        Stage01Event_PickNinoShipDock, Stage01Event_PickCalbania,
    Stage01Event_PickSaulKadaOrKimotoma,
};
