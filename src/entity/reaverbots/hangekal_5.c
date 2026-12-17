#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hangekal.h"
#include "scalar_types.h"

/* 0x800F1CD4 */
void Hangekal_FacePlayerAndLeap(Actor *self, HangekalData *data)
{
    int turnLeft;
    int heading;
    switch ((uint8_t)self->phase) {
        case 0:
            self->animation = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            data->targetHeading = (short)heading;
            self->phase++;
            break;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->targetHeading, 384);
            if (turnLeft < 0) {
                turnLeft = -turnLeft;
            }
            if (turnLeft < 32) {
                self->animation = 8;
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 9;
                self->velocity.y = -768;
                self->velocity.z = -952;
                self->phase++;
            }
            break;
        case 3:
            if ((self->airborne == 0) && (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0)) {
                self->animation = 10;
                self->velocity.y = 0;
                self->velocity.z = 0;
                self->phase++;
            }
            break;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->status &= ~(HANGEKAL_STARTLED | HANGEKAL_HIT_HEAVY | HANGEKAL_LONG_HIT_COOLDOWN);
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
}
