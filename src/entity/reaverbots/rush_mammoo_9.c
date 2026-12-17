#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "mammoo.h"
#include "reaverbot_functions.h"
#include "sound_names.h"

/* 0x800F2818 */
void RushMammoo_JumpAndStomp(Actor *self)
{
    int turnLeft;
    int turnSpeed;
    RushMammooData *data = (RushMammooData *)&self->data;
    switch (self->phase) {
        case 0:
            data->goalHeading = data->headingToPlayer;
            data->status |= RUSH_MAMMOO_STUNNED;
            self->turnSpeed = 56;
            self->animation = 8;
            self->phase++;
        case 1:
            turnSpeed = self->turnSpeed;
            turnLeft = TurnEntityToward((struct EntityBody *)self, (int)data->headingToPlayer, turnSpeed);
            if (turnLeft < 0
                    ? -TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) <= turnSpeed
                    : TurnEntityToward((struct EntityBody *)self, data->headingToPlayer, self->turnSpeed) <=
                          turnSpeed) {
                self->animation = 18;
                PlaySoundAt(SOUND_RUSH_MAMMOO_JUMP, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 19;
                self->velocity.y = 64000;
                self->airborne = 1;
                self->phase++;
            }
            break;
        case 3:
            if (self->velocity.y >= 0) {
                self->animation = 20;
            }
            if (self->airborne == 0) {
                RushMammoo_SpawnBeam(self);
                PlaySoundAt(SOUND_RUSH_MAMMOO_LAND, &self->position.coordinates);
                self->animation = 21;
                self->phase++;
            }
            break;
        case 4:
            RushMammoo_SpawnSmokePuffRing(self, 2);
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                StartCameraShakeAt(0x8c000, 8192, 16, 448, (struct EntityPosition *)&self->position);
                data->status &= ~(RUSH_MAMMOO_KNOCKED_DOWN | RUSH_MAMMOO_STUNNED);
                if ((data->status & RUSH_MAMMOO_ANGRY) != 0) {
                    self->step = 2;
                } else {
                    self->step = 1;
                }
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, 0);
    RushMammoo_StickToFloor(self, 2);
}
