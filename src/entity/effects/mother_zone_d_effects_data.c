#include "state_tables.h"

void SeraFirstFormSparkle_MotherZoneD_PlaySpriteAnimation(Unit *self);
void MotherZoneDUnit_PlaySpriteAnimation(Unit *self);

/* 0x800FB6AC */
UnitFunc g_seraFirstFormSparkleMotherZoneDVariants[] = {
    SeraFirstFormSparkle_MotherZoneD_PlaySpriteAnimation,
};

/* 0x800FB6B0 */
UnitFunc g_motherZoneDSpriteAnimationVariants[] = {
    MotherZoneDUnit_PlaySpriteAnimation,
};
