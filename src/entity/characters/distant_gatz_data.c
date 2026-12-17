#include "distant_gatz_scenes.h"
#include "handler_tables.h"
#include "state_tables.h"

void DistantGatz_GrampsShipScene_SpawnOnCues(Actor *self, EventScene *scene);
void DistantGatz_InitAndSpawnUnits(Actor *self, EventScene *scene);
void DistantGatz_FollowAsShadow(Actor *self);

/* 0x800F56C4 */
Handler g_distantGatzVariants[] = {
    DistantGatz_GrampsShipScene_SpawnOnCues,
    DistantGatz_InitAndSpawnUnits,
    DistantGatz_FollowAsShadow,
};
