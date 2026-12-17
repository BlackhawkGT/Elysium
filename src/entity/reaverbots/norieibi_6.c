#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "norieibi.h"
#include "random.h"

/* 0x800F0184 */
void Norieibi_Variant1_TurnAway(Actor *self)
{
    int turnLeft;
    uint32_t seed;
    uint32_t turnOffset;
    NorieibiVariant1Data *data = NORIEIBI_VARIANT_1_DATA(self);
    if (self->phase == 0) {
        data->status = 4;
        self->phase = 1;
        self->animation = 0;
        data->animationFrame = 0;
        *(uint32_t *)&self->velocity = 0;
        self->velocity.z = -128;
        seed = (g_randomSeed * 2 + (g_randomSeed >> 31) + 1) ^ RANDOM_SEED_XOR;
        g_randomSeed = seed;
        turnOffset = (seed & 0x3ff) + ANGLE_135;
        data->goalHeading = self->rotation.heading + turnOffset & ANGLE_MASK;
    }
    turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->goalHeading, 16);
    if (turnLeft == 0) {
        self->rotation.heading = data->goalHeading;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    MovePositionAtHeading(&self->position.coordinates, (int)self->rotation.heading, 0, 0, (int)self->velocity.z);
}
