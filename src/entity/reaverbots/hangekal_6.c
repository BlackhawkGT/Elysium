#include "ps1_libc.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hangekal.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800F32F8 */
void Hangekal_Variant1_HopInSurprise(Actor *self, HangekalData *data)
{
    uint32_t random;
    switch (self->phase) {
        case 0:
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->animation = 0;
            data->targetHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            PlaySoundAt(SOUND_HANGEKAL_CRY, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384);
            self->animation = 3;
            self->phase++;
            break;
        case 2:
            if ((signed char)self->animationPose == 4) {
                self->velocity.y = -1008;
                self->phase++;
            }
            break;
        case 3:
            if (self->airborne != 0)
                break;
            self->phase++;
        case 4:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 0;
                random = NEXT_RANDOM_SEED2(g_randomSeed);
                g_randomSeed = random;
                data->randomTurn = (uint8_t)(0xaaaaaaaa >> (random & 0x1f)) & 1;
                data->targetHeading = (self->rotation.heading ^ ANGLE_180) + (rand() & 0xff) - 128;
                self->phase++;
            }
            break;
        case 5:
            if (TurnEntityToward((struct EntityBody *)self, data->targetHeading, 384) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
}
