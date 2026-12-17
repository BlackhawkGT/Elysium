#include "game_functions.h"
#include "entity.h"
#include "scalar_types.h"
#include "angles.h"
#include "actor_animation_status.h"
#include "mimic.h"
#include "sound_names.h"

/* 0x800F00B8 */
void Mimic_WalkByMotionCues(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    MimicData *data = MIMIC_DATA(self);
    if (data->startWalk != 0) {
        data->startWalk = 0;
        data->status = 0;
        switch (data->walkMode) {
            case 1:
                goto start;
            case 5:
                self->phase = 2;
                self->animation = 1;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                break;
            case 6:
                self->phase = 3;
                self->animation = 8;
                break;
            case 7:
                self->phase = 4;
                self->animation = 8;
                break;
        }
    }
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            data->walkMode = 1;
            data->playsAnimation = 0;
            PlaySoundAt(0x126, &self->position.coordinates);
            data->status = 0x10;
        case 1:
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
            start:
                self->phase = 2;
                self->animation = 1;
                data->walkTimer = 64;
                data->walkMode = 5;
                data->status |= MIMIC_UPPER_HIT_SPHERE;
                return;
            }
            break;
        case 2:
            if (--data->walkTimer == 0) {
                self->phase = 3;
                self->animation = 8;
                data->moveHeading = self->rotation.heading + ANGLE_180;
                data->walkMode = 6;
                data->walkTimer = 64;
            }
            if (ACTOR_ANIMATION_POSE(self) == 2 || ACTOR_ANIMATION_POSE(self) == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, &self->position.coordinates);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            return;
        case 3:
            if (self->subPhase == 0) {
                if (TurnEntityToward((struct EntityBody *)self, data->moveHeading, 51) == 0) {
                    self->animation = 1;
                    self->subPhase++;
                    return;
                }
                break;
            }
            if (--data->walkTimer == 0) {
                ENTITY_START_PHASE(self, 4);
                self->animation = 8;
                data->moveHeading = self->rotation.heading + ANGLE_180;
                data->walkMode = 7;
            }
            if (ACTOR_ANIMATION_POSE(self) == 2 || ACTOR_ANIMATION_POSE(self) == 12) {
                PlaySoundAt(SOUND_MIMIC_STEP, &self->position.coordinates);
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -512);
            return;
        case 4:
            if (self->subPhase == 0) {
                if (TurnEntityToward((struct EntityBody *)self, data->moveHeading, 51) == 0) {
                    self->animation = 9;
                    self->subPhase++;
                    PlaySoundAt(0x127, &self->position.coordinates);
                    return;
                }
            } else if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}
