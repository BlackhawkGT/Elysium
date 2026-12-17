#include "ps1_libc.h"
#include "geetz_battle_state_calls.h"
#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_views.h"
#include "scalar_types.h"
#include "servbot_mole.h"
#include "world_functions.h"
#include "geetz_calls.h"
#include "sound_names.h"
void GeetzBattle_FireFlameSpray();
void GeetzBattle_SteerTowardHeading();


/* 0x800EABFC */
void GeetzBattle_FightOnGround(Actor *self)
{
    short angleGap;
    int absoluteGap;
    GeetzData *data = (GeetzData *)&self->data;
    GeetzBattle_SteerTowardHeading(self);
    angleGap = self->rotation.heading - data->headingToTarget;
    if (angleGap >= ANGLE_180) {
        angleGap -= ANGLE_360;
    }
    if (angleGap < -ANGLE_180) {
        angleGap += ANGLE_360;
    }
    absoluteGap = abs(angleGap);
    switch (self->phase) {
        case 0:
            if (data->distanceToTarget < 1536 && (short)absoluteGap < ANGLE_90) {
                self->animation = 9;
                self->phase = 3;
            } else if (data->distanceToTarget < 1200 && (short)absoluteGap >= ANGLE_90) {
                PlaySoundAt(0x2ab, 0);
                PlaySoundAt(0x2b1, 0);
                data->statusData.status |= GEETZ_TAIL_SWEEP;
                self->animation = 8;
                self->phase = 2;
            } else if ((data->statusData.status & GEETZ_HURT) != 0) {
                PlaySoundAt(SOUND_GEETZ_FLINCH, 0);
                self->animation = 10;
                self->phase = 1;
            }
            break;
        case 1:
            if (data->distanceToTarget < 1200 && (short)absoluteGap >= ANGLE_90) {
                PlaySoundAt(0x2ab, 0);
                PlaySoundAt(0x2b1, 0);
                data->statusData.status |= GEETZ_TAIL_SWEEP;
                self->animation = 8;
                self->phase = 2;
            } else if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                self->phase = 0;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 30;
                data->statusData.status &= ~GEETZ_TAIL_SWEEP;
                self->animation = 7;
                self->phase = 4;
            }
            break;
        case 3:
            if (*(signed char *)&self->animationPose == 0xf) {
                PlaySoundAt(0x2a9, 0);
            }
            if (*(signed char *)&self->animationPose >= 0xf) {
                GeetzBattle_FireFlameSpray(self);
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 90;
                self->animation = 7;
                self->phase = 4;
            }
            break;
        case 4:
            if ((data->statusData.status & GEETZ_HURT) != 0) {
                PlaySoundAt(SOUND_GEETZ_FLINCH, 0);
                self->animation = 10;
                self->phase = 1;
            } else if (--data->timer == 0) {
                self->phase = 0;
            }
            break;
    }
    if ((data->statusData.status & GEETZ_DEFEATED) != 0) {
        self->step = 5;
        self->phase = 0;
    }
}

/* 0x800EB504 */
void GeetzBattle_ClampDistanceToPlayer(Actor *self)
{
    Player *player = &g_player;
    int playerShare;
    int ownShare;
    int currentDistance;
    GeetzData *data = BALFURA_BOSS_DATA(self);
    if (data->distanceToTarget >= 12800) {
        currentDistance = data->distanceToTarget;
        playerShare = ((currentDistance - 12800) << 8) / currentDistance;
        ownShare = 0x320000 / currentDistance;
        self->position.coordinates.x.value = (player->position.coordinates.x.value >> 8) * playerShare +
                                             (self->position.coordinates.x.value >> 8) * ownShare;
        self->position.coordinates.y.value = (player->position.coordinates.y.value >> 8) * playerShare +
                                             (self->position.coordinates.y.value >> 8) * ownShare;
        self->position.coordinates.z.value =
            (player->position.coordinates.z.value >> 8) * (((currentDistance - 12800) << 8) / currentDistance) +
            (self->position.coordinates.z.value >> 8) * ownShare;
        data->distanceToTarget = 12800;
    }
    if ((data->statusData.status & GEETZ_WIDE_TURN) && data->distanceToTarget <= 12600) {
        currentDistance = data->distanceToTarget;
        playerShare = ((currentDistance - 12600) << 8) / currentDistance;
        ownShare = 3225600 / currentDistance;
        self->position.coordinates.x.value = (player->position.coordinates.x.value >> 8) * playerShare +
                                             (self->position.coordinates.x.value >> 8) * ownShare;
        self->position.coordinates.y.value = (player->position.coordinates.y.value >> 8) * playerShare +
                                             (self->position.coordinates.y.value >> 8) * ownShare;
        self->position.coordinates.z.value =
            (player->position.coordinates.z.value >> 8) * (((currentDistance - 12600) << 8) / currentDistance) +
            (self->position.coordinates.z.value >> 8) * ownShare;
        data->distanceToTarget = 12600;
    }
}

/* 0x800EB3B4 */
void StepAngleToward(short *angle, short target, short speed)
{
    short current;
    short diff;
    current = *angle;
    diff = current - target;
    if (2048 <= diff) {
        diff -= 4096;
    }
    if (diff < -2048) {
        diff += 4096;
    }
    if (diff >= speed) {
        *angle = current - speed;
    } else {
        if ((int)diff <= -(int)speed) {
            *angle = current + speed;
        } else {
            *angle = target;
        }
    }
    if (ANGLE_180 <= *angle) {
        *angle -= ANGLE_360;
    }
    if (*angle < -ANGLE_180) {
        *angle += ANGLE_360;
    }
}

/* 0x800EAAB0 */
void GeetzBattle_LandOnGround(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    switch (self->phase) {
        case 0:
            GeetzBattle_TurnYawToward(self, data->headingToTarget, 8);
            GeetzBattle_TurnPitchToward(self, data->pitchToTarget, 64);
            GeetzBattle_TurnRollToward(self, 0, 32);
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->previousAnimation = 0;
            }
            if (-720 <= self->position.components.y.parts.units) {
                StartCameraShakeAt(4096, 512, 256, 4096, &self->position.coordinates);
                data->statusData.status |= GEETZ_ON_GROUND;
                self->animation = 6;
                self->acceleration.z = -96;
                self->rotation.pitch = 0;
                self->position.components.y.parts.units = -720;
                self->phase++;
            }
            break;
        case 1:
            if (self->velocity.z <= 0) {
                self->velocity.z = 0;
                self->acceleration.z = 0;
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->statusData.status &= ~GEETZ_LANDING;
                self->animation = 7;
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}
