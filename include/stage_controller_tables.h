#ifndef MML2_STAGE_CONTROLLER_TABLES_H
#define MML2_STAGE_CONTROLLER_TABLES_H
#include "collision_shape.h"
#include "entity.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_data.h"
typedef struct EnemyRespawnerWork {
    uint8_t actorSlots[8];
    signed char removalTimers[8];
} EnemyRespawnerWork;
typedef union EnemyRespawnerModel {
    Model object;
    struct {
        uint8_t _00[offsetof(Model, data.words)];
        EnemyRespawnerWork work;
    } respawner;
} EnemyRespawnerModel;
#define ENEMY_RESPAWNER_WORK(e) (&((EnemyRespawnerModel *)(e))->respawner.work)
#define ACTOR_LIVE_HIGH_HALF_BASE 0x10000
extern EntitySpawn *g_enemyRespawnerLists[];
extern int16_t g_keptActorSpawnSpots[8];
extern int16_t g_saulKadaRuinsLavaSmokeFallHeights[5];
extern int16_t g_saulKadaRuinsLavaSmokeSpawnHeadings[4];
extern int16_t g_saulKadaRuinsLavaSmokeSpawnDistances[4];
extern CollisionShape g_saulKadaRuinsLavaSmokeFloorTestShape;
extern EntitySpawn g_pokteVillageExaminableObject[1];
extern EntitySpawn g_pokteVillageVillagers[5];
extern EntitySpawn g_pokteVillageSpot1Villager[1];
#define g_pokteSpot0RepairedFlags (g_pokteSpot1RepairedFlags + 2)
#endif
