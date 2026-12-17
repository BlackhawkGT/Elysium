#include "cached_player_position.h"
#include "angles.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "mimic.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800ED8E8 */
void Mimic_FollowSceneCommands(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    EntityPosition *position;
    int turn;
    signed char walkTimer;
    int heading;
    MimicData *data = MIMIC_DATA(self);
    if (data->startWalk != 0) {
        data->startWalk = 0;
        data->status = 0;
        switch (data->walkMode) {
            case 1:
            case 2:
                goto turnTowardPlayer;
            case 3:
                self->phase = 4;
                self->animation = 1;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            case 4:
                self->phase = 5;
                self->animation = 9;
                PlaySoundAt(0x127, &self->position.coordinates);
        }
    }
    switch (self->phase) {
        case 0:
            self->phase++;
            self->animation = 2;
            data->walkMode = 1;
            data->playsAnimation = 0;
            PlaySoundAt(0x126, &self->position.coordinates);
            data->status = 0;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
            turnTowardPlayer:
                self->phase = 2;
                self->animation = 8;
                heading = GetHeadingTo(&self->position.coordinates, &g_cachedPlayerPosition);
                turn = heading - self->rotation.heading;
                turn &= ANGLE_MASK;
                if (turn >= 2048) {
                    self->phase++;
                    turn = 0xfff - turn;
                }
                turn /= 128;
                data->moveHeading = turn;
                data->walkTimer = 32;
                data->walkMode = 2;
                break;
            }
            break;
        case 2:
            turn = self->rotation.heading;
            turn += 128;
            turn &= ANGLE_MASK;
            self->rotation.heading = turn;
            data->moveHeading--;
            if (data->moveHeading == 0) {
                self->phase = 4;
                self->animation = 1;
                data->walkMode = 3;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            }
            break;
        case 3:
            turn = self->rotation.heading;
            turn -= 128;
            turn &= ANGLE_MASK;
            self->rotation.heading = turn;
            data->moveHeading--;
            if (data->moveHeading == 0) {
                self->phase = 4;
                self->animation = 1;
                data->walkMode = 3;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            }
            break;
        case 4:
            position = &self->position.coordinates;
            heading = GetHeadingTo(position, &g_cachedPlayerPosition);
            TurnEntityToward((struct EntityBody *)self, heading, 51);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            if ((signed char)self->animationPose == 2 || (signed char)self->animationPose == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, position);
            }
            walkTimer = --data->walkTimer;
            if (walkTimer == 0) {
                self->phase = 5;
                self->animation = 9;
                data->walkMode = 4;
                PlaySoundAt(0x127, &self->position.coordinates);
                break;
            }
            break;
        case 5:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
    }
    Mimic_MoveWithCollision(self);
}
