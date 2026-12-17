#include "appo_and_dah.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"

/* 0x800F3CBC */
void AppoAndDah_FrontOfBase_WalkToWaitingSpot(Actor *self)
{
    unsigned int variant;
    unsigned int animation;
    int isGameFlagSet;
    uint32_t goalIndex;
    int heading;
    int minX;
    int minZ;
    EntityPosition goal = {0}; /* original stack */
    AppoAndDahData *data = APPO_AND_DAH_DATA(self);

    switch (self->phase) {
        case 0:
            data->routeData.frontOfBase.behavior = APPO_AND_DAH_NO_HIT_SPHERE | APPO_AND_DAH_IGNORES_WALLS;
            variant = self->variant;
            self->flags |= ENTITY_VISIBLE;
            self->rotation.pitch = 0;
            self->rotation.roll = 0;
            self->velocity.z = -128;
            SetGameFlag(variant + FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
            if ((self->variant != 0) &&
                (isGameFlagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED), isGameFlagSet == 0)) {
                SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            }
            animation = self->animation;
            self->phase = 1;
            if ((animation == 7) || (animation == 0xe)) {
                self->animation = 9;
                return;
            }
            if ((animation == 8) || (animation == 0xf)) {
                self->animation = 10;
                return;
            }
            if (animation == 2) {
                self->animation = 1;
                self->phase = 2;
                return;
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 1;
                self->phase = 2;
                return;
            }
            break;
        case 2:
            goalIndex = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST) != self->variant;
            /* The target fractions and Y are left unchanged. */
            goal.x.parts.units = g_appoAndDahEscortRoute[12].x[goalIndex];
            goal.z.parts.units = g_appoAndDahEscortRoute[12].z[goalIndex];
            heading = GetHeadingTo(&goal, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 256);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, (int)self->velocity.z);
            minX = (uint16_t)goal.x.parts.units - 16;
            if ((uint16_t)(self->position.components.x.parts.units - minX) < 32) {
                minZ = (uint16_t)goal.z.parts.units - 16;
                if ((uint16_t)(self->position.components.z.parts.units - minZ) < 32) {
                    self->phase = 3;
                    return;
                }
            }
            break;
        case 3:
            self->step = 1;
            ENTITY_RESET_PHASE(self);
    }
}
