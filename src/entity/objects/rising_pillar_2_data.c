#include "rising_pillar_states.h"
#include "state_tables.h"
#include "collision_shape.h"

void RisingPillar_RiseOnCue(Model *self, void *data, EventScene *scene);
void RisingPillar_SlideAndShakeOnCue(Model *self, void *data, EventScene *scene);
void RisingPillar_SlideOnCue(Model *self, void *data, EventScene *scene);

/* 0x80107FF8 */
ModelDataSceneFunc g_risingPillarVariants[] = {
    RisingPillar_RiseOnCue,
    RisingPillar_SlideAndShakeOnCue,
    RisingPillar_SlideOnCue,
};

/* 0x80107FEC */
CollisionShape g_risingPillarCollisionShape = { -8, 8, -8, 8, -8, 8 };
