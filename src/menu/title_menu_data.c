#include "demo_scene.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "stage_tables.h"

void UpdateBirdbot_Demo(Actor *self);

/* 0x800B1008 */
ActorFunc g_titleScenePuurianUpdaters[] = {
    UpdateBirdbot_Demo,
};

/* 0x800B100C */
ActorFunc *g_titleSceneActorTypes[] = {
    g_titleScenePuurianUpdaters,
};

/* 0x800B1010 */
EntitySpawn g_titleSceneEntities[1] = {
    { LIST_END },
};

#if MML2_REGION_JP
/* 0x800B1024 */
int32_t g_titleSceneFogLevels[35] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 2044694, 0, 526342,
};
#else
/* 0x800B1024 */
int32_t g_titleSceneFogLevels[35] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 1061669, 5, 68867,
};
#endif
