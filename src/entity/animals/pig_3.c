#include "ps1_libc.h"
#include "angles.h"
#include "carryable_actor_data.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "random.h"
#include "sound_names.h"

/* 0x800EC294 */
void Pig_NoticePlayerAndTurnAway(Actor *self)
{
    int turnLeft;
    int turnSize;
    CarryableActorData *data = (CarryableActorData *)&self->data;
    switch (self->phase) {
        case 0:
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->animation = 0;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            data->moveHeadingData.moveHeading =
                GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            PlaySoundAt(SOUND_PIG_SQUEAL, &self->position.coordinates);
            self->phase++;
            return;
        case 1:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->moveHeadingData.moveHeading, 384);
            turnSize = abs(turnLeft);
            if (turnSize > 384) {
                if (turnLeft > 0) {
                    self->animation = 6;
                } else {
                    self->animation = 5;
                }
                data->animationStartFrameData.animation.animationStartFrame = self->animationPose;
                return;
            }
            self->animation = 7;
            data->animationStartFrameData.animation.animationStartFrame = 0;
            self->phase++;
            return;
        case 2:
            if (self->animationStatus == 0xff) {
                self->animation = 0;
                data->animationStartFrameData.animation.animationStartFrame = 0;
                NEXT_RANDOM2();
                data->headingData.bytes.action = (0xaaaaaaaa >> (g_randomSeed & 0x1f)) & 1;
                data->moveHeadingData.moveHeading =
                    GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                data->moveHeadingData.moveHeading += (data->headingData.bytes.action ? 2047 : -2047) & ANGLE_MASK;
                self->phase++;
            }
            return;
        case 3:
            turnLeft = TurnEntityToward((struct EntityBody *)self, data->moveHeadingData.moveHeading, 384);
            turnSize = abs(turnLeft);
            if (turnSize > 384) {
                if (turnLeft > 0) {
                    self->animation = 6;
                } else {
                    self->animation = 5;
                }
                data->animationStartFrameData.animation.animationStartFrame = self->animationPose;
                return;
            }
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        default:
            return;
    }
}
