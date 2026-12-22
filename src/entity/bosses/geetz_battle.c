#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_battle_damage_calls.h"
#include "geetz_battle_projectile_calls.h"
#include "geetz_battle_state_calls.h"
#include "geetz_calls.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "math_macros.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "servbot_mole.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "world_functions.h"
void GeetzBattle_FireFlameSpray();


/* 0x800EB468 */
void GeetzBattle_SteerTowardHeading(Actor *self)
{
    GeetzData *data;
    short heading;
    short steer;
    short headingDiff;
    data = BALFURA_BOSS_DATA(self);
    heading = self->rotation.heading;
    steer = data->steer;
    /* Steering offsets the heading before the signed delta is wrapped. */
    headingDiff = (heading + steer) - data->headingToTarget;
    if (ANGLE_180 <= headingDiff) {
        headingDiff -= ANGLE_360;
    }
    if (headingDiff < -ANGLE_180) {
        headingDiff += ANGLE_360;
    }
    if (headingDiff >= 16) {
        if (-640 <= steer) {
            data->steer = steer - 16;
        }
    } else if ((headingDiff <= -16) && (steer <= 640)) {
        data->steer = steer + 16;
    }
}

#define GEETZ_BATTLE_MESSAGE_STARTED 0x800000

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

/* 0x800EC334 */
void GeetzBattle_SpawnRisingSmokePairEvery10Frames(Actor *self)
{
    GeetzSideParts *linkedData;
    linkedData = BALFURA_BOSS_DATA(self)->sideParts;
    linkedData->smokeTimer--;
    if (linkedData->smokeTimer == 0) {
        Geetz_SpawnRisingSmoke((EntityBody *)self, 0, 0x16);
        Geetz_SpawnRisingSmoke((EntityBody *)self, 14, 0x16);
        linkedData->smokeTimer = 10;
    }
}

/* 0x800EC1A0 */
void GeetzBattle_SpawnExplosion(Actor *self)
{
    Model *model;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->spawnFlags |= 2;
        model->type = 7;
        model->variant = 0;
        model->position.components.x.parts.units = self->position.components.x.parts.units;
        model->position.components.y.parts.units = self->position.components.y.parts.units;
        model->position.components.z.parts.units = self->position.components.z.parts.units;
        model->spawn.values.spawnValue = 512;
        model->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800EB81C */
void GeetzBattle_TakeDamage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    short lifeBefore;
    GeetzSideParts *linkedData;
    short value;
    int damage;
    int died;
    linkedData = data->sideParts;
    lifeBefore = self->life;
    damage = 0;
    if ((linkedData->hit.flags & HIT_FROM_PLAYER) != 0) {
        damage = linkedData->hit.flags & HIT_DAMAGE;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage == 0) {
        data->statusData.status &= ~GEETZ_HURT;
        value = linkedData->pendingDamage;
        if (value > 32) {
            damage = 32;
            linkedData->pendingDamage = value - 32;
        } else {
            damage = value;
            linkedData->pendingDamage = 0;
        }
    } else {
        data->statusData.status |= GEETZ_HURT;
        if (32 < damage) {
            damage = 32;
        }
        linkedData->pendingDamage = 0;
    }
    if (((data->statusData.status & (GEETZ_BELOW_QUARTER_LIFE | GEETZ_ON_GROUND)) != GEETZ_BELOW_QUARTER_LIFE) &&
        ((data->statusData.status & (GEETZ_DEFEATED | GEETZ_BELOW_HALF_LIFE)) == 0) && (damage != 0)) {
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            data->statusData.status |= GEETZ_DEFEATED;
        } else {
            value = *(short *)&self->maxLife >> 1;
            if (((short)self->life <= value) && (lifeBefore > value)) {
                data->statusData.status |= GEETZ_BELOW_HALF_LIFE;
                GeetzBattle_SpawnExplosion(self);
            }
            value = *(short *)&self->maxLife >> 2;
            if (((short)self->life <= value) && (lifeBefore > value)) {
                PlaySoundAt(SOUND_GEETZ_PAIN_CRY, 0);
                data->statusData.status |= GEETZ_BELOW_QUARTER_LIFE;
            }
        }
    }
    linkedData->flinchDamage += (short)damage;
    if (128 < linkedData->flinchDamage) {
        data->statusData.status |= GEETZ_FLINCHED;
        linkedData->flinchDamage = 0;
        return;
    }
    data->statusData.status &= ~GEETZ_FLINCHED;
}

/* 0x800EAFB4 */
void GeetzBattle_FireGroundShockwaveBarrage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts = data->sideParts;
    int i;

    switch (self->phase) {
        case 0:
            PlaySoundAt(0x2a8, 0);
            PlaySoundAt(SOUND_GEETZ_SHOCKWAVE_BARRAGE_START, 0);
            data->timer = 50;
            data->shotCount = 0;
            ++self->phase;
            break;
        case 1:
            --data->timer;
            if ((signed char)self->spawn.settings.spawnSetting < 31) {
                ++self->spawn.settings.spawnSetting;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 > 8) {
                --self->spawn.settings.spawnSetting2;
            }
            if (data->timer == 16) {
                i = 0;
                do {
                    parts->shockwavePoints[i].position.x = self->position.components.x.parts.units;
                    parts->shockwavePoints[i].position.y = -720;
                    parts->shockwavePoints[i].position.z = self->position.components.z.parts.units;
                    MoveShortPositionAtHeading(&parts->shockwavePoints[i].position.x, data->headingToTarget, 0, 0,
                                               -0x10000 - (i << 13));
                    ++i;
                } while (i < 5);
            }
            if (data->timer <= 16 && (data->timer & 3) == 0) {
                PlaySoundAt(0x2a9, 0);
                GeetzBattle_SpawnGroundShockwaveAtPoint(self, data->shotCount);
                ++data->shotCount;
                if (data->timer == 0) {
                    ++self->phase;
                }
            }
            break;
        case 2:
            if ((signed char)self->spawn.settings.spawnSetting2 < 16) {
                ++self->spawn.settings.spawnSetting2;
            }
            if ((signed char)self->spawn.settings.spawnSetting > 16) {
                --self->spawn.settings.spawnSetting;
                return;
            }
            data->statusData.status &= ~GEETZ_FIRE_SHOCKWAVES;
            break;
    }
}

/* 0x800EC3A0 */
void GeetzBattle_SpawnRisingSmokeRandomlyEvery10Frames(Actor *self)
{
    GeetzSideParts *linkedData;
    linkedData = BALFURA_BOSS_DATA(self)->sideParts;
    linkedData->smokeTimer--;
    if (linkedData->smokeTimer == 0) {
        uint32_t seed;
        seed = NEXT_RANDOM2();
        Geetz_SpawnRisingSmoke((EntityBody *)self, (seed & 0xf) % 13, 0x19);
        linkedData->smokeTimer = 10;
    }
}

/* 0x800EBFE8 */
void GeetzBattle_SpawnObjectFromSidePart(Actor *self, int side)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts;
    SceneObject *object;
    short spread;
    PaddedShortVector spawnPoint;
    PaddedShortVector point;

    parts = data->sideParts;
    object = CreateStageObject();
    if (object != 0) {
        spread = (96 - (parts->shotSpread >> 3)) - (NEXT_RANDOM2() & 0x3f);
        if (side == 0) {
            point.x = -192;
            point.y = 24;
            point.z = -192;
            TransformPointByModelPart(self, 4, &point, &spawnPoint);
        } else {
            point.x = 192;
            point.y = 24;
            point.z = -192;
            TransformPointByModelPart(self, 5, &point, &spawnPoint);
            spread = -spread;
        }
        object->flags = 1;
        object->type = 0x30;
        object->variant = 0;
        object->spawnFlags |= 2;
        object->position.components.x.parts.units = spawnPoint.x;
        object->position.components.y.parts.units = spawnPoint.y;
        object->position.components.z.parts.units = spawnPoint.z;
        /* The -24 pitch offset wraps within 16 bits. */
        object->rotation.pitch = (((NEXT_RANDOM2() >> 16) & 0x1f) + 0xffe8) + data->pitchToPlayer;
        object->rotation.heading = self->rotation.heading + spread;
        object->rotation.roll = 0;
        object->velocity.x = 0;
        object->velocity.y = 0;
        object->velocity.z = 5120;
        object->spawn.values.spawnValue = data->stats->attackDamage;
        object->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800EC218 */
void GeetzBattle_SpawnScatteredExplosion(Actor *self)
{
    Model *model;
    short position[3];

    model = CreateCommonModel();
    if (model != 0) {
        position[0] = ((NEXT_RANDOM2() & 0xff) - 128) + self->position.components.x.parts.units;
        position[1] = self->position.components.y.parts.units + (((NEXT_RANDOM2() & 0xff00) >> 8) - 128) - 192;
        position[2] = self->position.components.z.parts.units + (((NEXT_RANDOM2() >> 16) & 0xff) - 128);
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 7;
        model->variant = 0;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->spawn.values.spawnValue = 64;
        model->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800EC6EC */
void GeetzBattle_ShowRandomMessage(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts = data->sideParts;
    uint32_t message;
    if ((data->statusData.status & GEETZ_FIRST_MESSAGE_SHOWN) == 0) {
        data->statusData.status |= GEETZ_FIRST_MESSAGE_SHOWN;
        parts->messageMask |= 2;
        message = 1;
    } else {
        message = NEXT_RANDOM2() & 3;
        if ((data->statusData.status & GEETZ_FIRST_MESSAGES_USED) == 0) {
            while ((parts->messageMask >> message) & 1) {
                ++message;
                message &= 3;
            }
            parts->messageMask |= 1 << message;
            if ((parts->messageMask & 0xf) == 0xf) {
                data->statusData.status |= GEETZ_FIRST_MESSAGES_USED;
            }
        } else {
            while ((parts->messageMask >> (message + 4)) & 1) {
                ++message;
                message &= 3;
            }
            message += 4;
            parts->messageMask |= 1 << message;
            if ((parts->messageMask & 0xf0) == 0xf0) {
                data->statusData.status &= ~GEETZ_FIRST_MESSAGES_USED;
                parts->messageMask = 0;
            }
        }
    }
    OpenMessageBox(4, DIALOGUE_TEXT_TABLE, g_geetzBattleMessages[message * 2]);
}

/* 0x800E9E88 */
void GeetzBattle_MakeAttackPass(Actor *self)
{
    GeetzSideParts *parts;
    short taunt;
    GeetzData *data = BALFURA_BOSS_DATA(self);
    parts = data->sideParts;
    if ((data->statusData.status & GEETZ_PAST_PLAYER) == 0) {
        uint32_t status;
        GeetzBattle_TurnRollToward(self, 0, 32);
        GeetzBattle_TurnPitchToward(self, data->pitchToPlayer, 128);
        if (data->distanceToTarget > 4096) {
            GeetzBattle_TurnYawToward(self, data->headingToTarget, 8);
        }
        if (self->rotation.roll == 0 && (data->statusData.status & GEETZ_PASS_SOUND_PLAYED) == 0) {
            data->statusData.status |= GEETZ_PASS_SOUND_PLAYED;
            PlaySoundAt(SOUND_GEETZ_DIVE, 0);
        }
        status = data->statusData.status;
        if ((status & GEETZ_ATTACK_CHOSEN) == 0) {
            if (status & GEETZ_BELOW_QUARTER_LIFE) {
                data->statusData.status = status | GEETZ_LANDING;
                self->velocity.z = 2048;
                self->animation = 5;
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            NEXT_RANDOM2();
            switch (g_randomSeed & 0xf) {
                case 0:
                case 1:
                case 2:
                    data->statusData.status &= ~GEETZ_PLAIN_PASS;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    data->statusData.status =
                        (data->statusData.status | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_SHOCKWAVES)) & ~GEETZ_PLAIN_PASS;
                    ENTITY_RESET_PHASE(self);
                    if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                        ((data->statusData.status & GEETZ_BATTLE_MESSAGE_STARTED) == 0 || (NEXT_RANDOM2() & 1) == 0)) {
                        data->statusData.status |= GEETZ_BATTLE_MESSAGE_STARTED;
                        OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x10);
                    }
                    break;
                case 8:
                case 9:
                case 10:
                    data->statusData.status =
                        (data->statusData.status | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_FROM_SIDE_PARTS)) &
                        ~GEETZ_PLAIN_PASS;
                    ENTITY_RESET_PHASE(self);
                    if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                        ((data->statusData.status & GEETZ_MESSAGE_14_SHOWN) == 0 || (NEXT_RANDOM2() & 1) == 0)) {
                        data->statusData.status |= GEETZ_MESSAGE_14_SHOWN;
                        OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x14);
                    }
                    break;
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                    status = data->statusData.status;
                    if ((status & GEETZ_PLAIN_PASS) == 0) {
                        data->statusData.status = status | (GEETZ_ATTACK_CHOSEN | GEETZ_PLAIN_PASS);
                    } else {
                        data->statusData.status =
                            (status & ~GEETZ_PLAIN_PASS) | (GEETZ_ATTACK_CHOSEN | GEETZ_FIRE_FROM_SIDE_PARTS);
                        ENTITY_RESET_PHASE(self);
                        if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0 &&
                            ((data->statusData.status & GEETZ_MESSAGE_14_SHOWN) == 0 || (NEXT_RANDOM2() & 3) == 0)) {
                            data->statusData.status |= GEETZ_MESSAGE_14_SHOWN;
                            OpenMessageBox(4, DIALOGUE_TEXT_TABLE, 0x14);
                        }
                    }
                    break;
            }
        }
        if (data->statusData.status & GEETZ_FLINCHED) {
            self->animation = 5;
            self->previousAnimation = 0;
        }
#if MML2_REGION_JP
        if (data->distanceToTarget < 1024)
#else
        taunt = self->rotation.heading - data->headingToTarget;
        if (taunt >= 2048) {
            taunt -= 4096;
        }
        if (taunt < -2048) {
            taunt += 4096;
        }
        if (data->distanceToTarget < 1024 || ABS(taunt) >= 1024)
#endif
        {
            data->statusData.status =
                (data->statusData.status | GEETZ_PAST_PLAYER) & ~(GEETZ_ATTACK_CHOSEN | GEETZ_PASS_SOUND_PLAYED);
        }
    } else {
        uint32_t status;
        if (self->rotation.pitch > -16) {
            GeetzBattle_TurnPitchToward(self, -16, 40);
        } else {
            GeetzBattle_TurnPitchToward(self, -48, 1);
        }
        if ((data->statusData.status & GEETZ_CLIMB_STARTED) == 0 && data->distanceToTarget > 2048) {
            data->statusData.status |= GEETZ_CLIMB_STARTED;
            self->animation = 1;
            self->previousAnimation = 0;
        }
        if (!(data->statusData.status & (GEETZ_BELOW_HALF_LIFE | GEETZ_BELOW_QUARTER_LIFE | GEETZ_PASS_SOUND_PLAYED)) &&
            data->distanceToTarget > 4096) {
            status = data->statusData.status |= GEETZ_PASS_SOUND_PLAYED;
            if ((status & GEETZ_SKIP_NEXT_TAUNT) == 0) {
                data->statusData.status = status | GEETZ_SKIP_NEXT_TAUNT;
                taunt = NEXT_RANDOM2() & 3;
                if (parts->lastTaunt == taunt) {
                    taunt = (taunt + 1) & 3;
                }
                parts->lastTaunt = taunt;
                switch (taunt) {
                    case 0:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_1, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    case 1:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_2, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    case 2:
                        PlaySoundAt(SOUND_GEETZ_TAUNT_3, 0);
                        if (NEXT_RANDOM2() & 8) {
                            data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        }
                        break;
                    default:
                        data->statusData.status &= ~GEETZ_SKIP_NEXT_TAUNT;
                        break;
                }
            } else {
                data->statusData.status = status & ~GEETZ_SKIP_NEXT_TAUNT;
            }
        }
        if (data->distanceToTarget > 8192) {
            if ((data->statusData.status & GEETZ_POSITIVE_BANK) == 0)
                taunt = -1024;
            else
                taunt = 1024;
            GeetzBattle_TurnRollToward(self, taunt, 64);
            data->statusData.status &=
                ~(GEETZ_PAST_PLAYER | GEETZ_CLIMB_STARTED | GEETZ_BANK_CHOSEN | GEETZ_PASS_SOUND_PLAYED);
            data->goalPitch = -(16 + (NEXT_RANDOM2() & 0x1f));
            if (data->statusData.status & GEETZ_POSITIVE_BANK) {
                self->pitchSpeed = -24;
            } else {
                self->pitchSpeed = 24;
            }
            self->velocity.z = 4096;
            self->step = 1;
            if (self->statsRow == 0 && GetMessageBoxStatus(4) == 0) {
                GeetzBattle_ShowRandomMessage(self);
            }
        } else if (data->distanceToTarget > 6656) {
            if ((data->statusData.status & GEETZ_BELOW_HALF_LIFE) && g_player.life >= 0) {
                SetGameFlag(FLAG_SULPHUR_BOTTOM_DECK_SCENE_5A_REQUESTED);
            }
            if ((data->statusData.status & GEETZ_BANK_CHOSEN) == 0) {
                data->statusData.status |= GEETZ_BANK_CHOSEN;
                if (NEXT_RANDOM2() & 1) {
                    data->statusData.status |= GEETZ_POSITIVE_BANK;
                    self->animation = 3;
                } else {
                    self->animation = 2;
                }
                self->previousAnimation = 0;
            } else {
                if ((data->statusData.status & GEETZ_POSITIVE_BANK) == 0)
                    taunt = -1024;
                else
                    taunt = 1024;
                GeetzBattle_TurnRollToward(self, taunt, 64);
            }
        } else if (data->statusData.status & GEETZ_FLINCHED) {
            self->animation = 5;
            self->previousAnimation = 0;
        }
    }
    if (data->statusData.status & GEETZ_FIRE_SHOCKWAVES) {
        GeetzBattle_FireGroundShockwaveBarrage(self);
    }
    if (data->statusData.status & GEETZ_FIRE_FROM_SIDE_PARTS) {
        GeetzBattle_FireFromSideParts(self);
    }
}

/* 0x800EA7EC */
void Gatz_SulphurBottomScene_FlyInOnCue5(Actor *self, EventScene *scene)
{
    GatzSceneData *data = (GatzSceneData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->animationFrame = 0;
            Gatz_SulphurBottomScene_SpawnYuna(self);
            self->position.components.x.parts.units = -1024;
            self->position.components.y.parts.units = -512;
            self->rotation.roll = 128;
            data->frameCount = 0;
            break;
        case 1:
            if (scene->cue == 5) {
                switch (self->step) {
                    case 0:
                        self->velocity.x = -1024;
                        self->acceleration.x = 32;
                        self->velocity.y = -512;
                        self->acceleration.y = 16;
                        self->step = 1;
                    case 1:
                        if (self->velocity.x == -64) {
                            self->velocity.x = -64;
                            self->acceleration.x = 0;
                            self->velocity.y = -32;
                            self->acceleration.y = 0;
                            self->step = 2;
                        }
                    case 2:
                        if (self->position.components.x.parts.units >= 0) {
                            self->position.components.x.value = 0;
                            self->position.components.y.value = -0x4000000;
                            self->velocity.x = 0;
                            self->velocity.y = 0;
                            self->acceleration.x = 0;
                            self->acceleration.y = 0;
                            self->step = 3;
                        }
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue != 6) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 7 && self->step == 0) {
                self->acceleration.x = 16;
                self->acceleration.y = 12;
                self->acceleration.z = -8;
                self->step++;
            }
            break;
    }
}

/* 0x800EAE98 */
void GeetzBattle_ExplodeAndEndBattle(Actor *self)
{
    char step;
    uint16_t timeLeft;
    GeetzData *data = BALFURA_BOSS_DATA(self);
    step = self->phase;
    switch ((uint8_t)step) {
        case 0:
            PlaySoundAt(SOUND_GEETZ_PAIN_CRY, 0);
            self->animation = 11;
            self->phase++;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                data->timer = 90;
                self->animation = 12;
                self->phase++;
                return;
            }
            break;
        case 2:
            data->timer--;
            timeLeft = data->timer;
            if (!(((short)timeLeft < 32 && (timeLeft & 3) != 0) || ((short)timeLeft >= 32 && (timeLeft & 7) != 0))) {
                GeetzBattle_SpawnScatteredExplosion(self);
            }
            if ((data->timer == 0) && (0 <= g_playerLife)) {
                SetGameFlag(FLAG_SULPHUR_BOTTOM_DECK_SCENE_5B_REQUESTED);
                self->phase++;
                return;
            }
            break;
    }
}

/* 0x800EB748 */
void GeetzBattle_UpdateSidePartPoints(Actor *self)
{
    GeetzData *data = BALFURA_BOSS_DATA(self);
    GeetzSideParts *parts;
    uint32_t status;
    short point[4];
    parts = data->sideParts;
    GetModelPartPosition(self, 8);
    point[0] = -256;
    point[1] = 0;
    point[2] = 0;
    TransformPointByModelPart(self, 8, point, &parts->points[0].position);
    GetModelPartPosition(self, 0xb);
    point[0] = 256;
    point[1] = 0;
    point[2] = 0;
    TransformPointByModelPart(self, 11, point, &parts->points[1].position);
    status = data->statusData.status;
    if ((status & (GEETZ_WINGTIP_TRAILS_SPAWNED | GEETZ_WINGTIP_TRAILS_SHOWN)) == GEETZ_WINGTIP_TRAILS_SHOWN) {
        data->statusData.status = status & ~GEETZ_WINGTIP_TRAILS_SHOWN;
        data->sidePartTimer = 30;
    } else {
        if ((status & (GEETZ_WINGTIP_TRAILS_SPAWNED | GEETZ_WINGTIP_TRAILS_SHOWN)) == GEETZ_WINGTIP_TRAILS_SPAWNED) {
            data->statusData.status = status | GEETZ_WINGTIP_TRAILS_SHOWN;
        }
        parts->points[0].removeTrail = 0;
        parts->points[1].removeTrail = 0;
    }
}
