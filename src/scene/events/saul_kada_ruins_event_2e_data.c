#include "player.h"
#include "scene_event_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

void SaulKadaRuinsEvent2E_StartAndPlacePlayer(EventScene *scene);
void SaulKadaRuinsEvent2E_RunTimeline(EventScene *scene);
void SaulKadaRuinsEvent2E_SpawnEnemiesAndFinish(EventScene *scene);

/* 0x801013F0 */
EventSceneStepFunc g_saulKadaRuinsEvent2ESteps[] = {
    SaulKadaRuinsEvent2E_StartAndPlacePlayer,
    SaulKadaRuinsEvent2E_RunTimeline,
    SaulKadaRuinsEvent2E_SpawnEnemiesAndFinish,
};

/* 0x80101278 */
EntitySpawn g_saulKadaRuinsEvent2EStalactite[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 2048 },
};

/* 0x8010128C */
EntitySpawn g_saulKadaRuinsEvent2EHoverGustaff[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x51, 2, 3, 0, { 0, 0, 0, 0 }, -1280, -256, 0, 3840 },
};

/* 0x801012A0 */
EntitySpawn g_saulKadaRuinsEvent2ESpawn3[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x48, 2, 3, 0, { 0, 0, 0, 0 }, -768, -224, 0, 256 },
};
