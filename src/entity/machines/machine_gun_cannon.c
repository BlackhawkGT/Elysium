#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "cannon_fish_snowlbit.h"
#include "common_unit_work.h"
#include "damaged_ship_smoke_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "machine_gun_cannon_steps.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "rising_smoke_work_views.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
int MachineGunCannon_AimAtPlayer(Actor *self, MachineGunCannonData *data);
int MachineGunCannon_IsFarFromPlayer(Actor *self, MachineGunCannonData *unusedData);
int MachineGunCannon_TakeDamage(Actor *self, MachineGunCannonData *data);


/* 0x800EFDB0 */
void MachineGunCannon_WaitForPlayer(Actor *self, MachineGunCannonData *data)
{
    int result;
    result = MachineGunCannon_IsFarFromPlayer(self, data);
    if (result == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    result = MachineGunCannon_TakeDamage(self, data);
    if (result != 0) {
        if (result > 0) {
            if (result > 1) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
                return;
            }
            data->frameCount = 0;
            self->step = 1;
            ENTITY_START_PHASE(self, 2);
            return;
        }
        ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800F04C8 */
int MachineGunCannon_IsFarFromPlayer(Actor *self, MachineGunCannonData *unusedData)
{
    uint32_t distance;
    distance = GetEntityDistance((struct EntityBody *)self, (struct EntityBody *)&g_player);
    return distance > 4608;
}

/* 0x800EFC28 */
void MachineGunCannon_ExplodeAndReleaseServbot(Actor *self, MachineGunCannonData *data)
{
    Actor *spawnedActor;
    Model *spawnedModel;
    switch (self->step) {
        case 0:
            self->animation = 1;
            self->animationPose = 0;
        case 1:
            self->phase = 32;
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 8;
                spawnedModel->variant = 1;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->position.components.x.value = self->position.components.x.value;
                spawnedModel->position.components.y.value = self->position.components.y.value - WORLD_UNITS(128);
                spawnedModel->position.components.z.value = self->position.components.z.value;
                spawnedModel->spawn.values.spawnValue = 128;
                spawnedModel->spawn.values.spawnValue2 = self->phase;
            }
            self->step = 2;
            break;
        case 2:
            self->phase--;
            if (self->phase != 0) {
                return;
            }
            DropPickups(&self->position.coordinates, g_entityStats[self->type][self->statsRow].dropTable);
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0xb;
                spawnedActor->variant = 0;
                spawnedActor->spawnFlags |= 2;
                spawnedActor->position.components.x.value = self->position.components.x.value;
                spawnedActor->position.components.y.value = self->position.components.y.value - 0x100;
                spawnedActor->position.components.z.value = self->position.components.z.value;
            }
            RemoveActor(self);
            return;
    }
}

/* 0x800F05C0 */
uint32_t MachineGunCannon_IsOnScreen(Actor *self, MachineGunCannonData *unusedData)
{
    short point[3];
    uint16_t screen[2];
    point[0] = self->position.components.x.parts.units;
    point[1] = self->position.components.y.parts.units - 128;
    point[2] = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(point, screen) == 0 && screen[0] < 320 && screen[1] < 240) {
        return 1;
    }
    return 0;
}

/* 0x800EFE40 */
void MachineGunCannon_TrackPlayer(Actor *self, MachineGunCannonData *data)
{
    int result;
    MachineGunCannon_AimAtPlayer(self, data);
    switch (self->phase) {
        case 0:
            data->frameCount = 0;
            data->shotTimer = 32;
            self->phase++;
            break;
        case 1:
            if (--data->shotTimer == 0) {
                self->phase++;
            }
            break;
        case 2:
            if (data->shotCount == 0) {
                data->shotTimer = 32;
                self->phase++;
            } else {
                data->shotCount--;
            }
            break;
        case 3:
            if (data->shotTimer == 0) {
                result = MachineGunCannon_AimAtPlayer(self, data);
                if (result != 0) {
                    data->shotTimer = 8;
                    data->shotCount = 0;
                    self->step = 3;
                    ENTITY_RESET_PHASE(self);
                }
            } else {
                data->shotTimer--;
            }
    }
    if (MachineGunCannon_IsFarFromPlayer(self, data) != 0) {
        if (++data->frameCount > 48) {
            self->step = 2;
            ENTITY_RESET_PHASE(self);
        }
    } else {
        data->frameCount = 0;
    }
    result = MachineGunCannon_TakeDamage(self, data);
    if (result != 0) {
        if (result > 0) {
            if (result > 1) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
        } else {
            ENTITY_SET_STATE(self, 2);
        }
    }
}

/* 0x800F0184 */
void MachineGunCannon_FireBursts(Actor *self, MachineGunCannonData *data)
{
    SceneObject *shot;
    PartPosition *modelPartPosition;
    int temp;
    MachineGunCannon_AimAtPlayer(self, data);
    switch (self->phase) {
        case 0:
        case 2:
        case 4:
            temp = --data->shotTimer;
            if ((temp & 1) == 0) {
                shot = CreateStageObject();
                if (shot != 0) {
                    shot->flags = 1;
                    shot->type = 9;
                    shot->spawnFlags |= 2;
                    shot->variant = 0;
                    shot->spawn.values.spawnValue = 32;
                    shot->spawn.values.spawnValue2 = g_entityStats[self->type][self->statsRow].attackDamage;
                    modelPartPosition = GetModelPartPosition(self, ((temp >> 1) & 1) + 3);
                    shot->position.components.x.value = modelPartPosition->x * 0x10000;
                    shot->position.components.y.value = modelPartPosition->y * 0x10000;
                    shot->position.components.z.value = modelPartPosition->z * 0x10000;
                    shot->rotation.pitch = data->barrelPitch;
                    shot->rotation.heading = data->turretTurn + self->rotation.heading + (temp & 2) * 8 - 8;
                    shot->rotation.roll = data->shotRoll;
                }
                data->shotCount++;
            }
            if (temp == 0) {
                data->shotTimer = 16;
                self->phase++;
            }
            break;
        case 1:
            if (--data->shotTimer == 0) {
                data->shotTimer = 8;
                self->phase++;
            }
            break;
        case 3:
            if (--data->shotTimer == 0) {
                if (MachineGunCannon_IsFarFromPlayer(self, data) == 0 && MachineGunCannon_IsOnScreen(self, data) != 0) {
                    data->shotTimer = 40;
                    self->phase++;
                } else {
                    self->phase += 2;
                }
            }
            break;
        case 5:
            self->step = 1;
            ENTITY_RESET_PHASE(self);
    }
    temp = MachineGunCannon_TakeDamage(self, data);
    if (temp != 0) {
        if (temp > 0) {
            if (temp > 1) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            }
        } else {
            ENTITY_SET_STATE(self, 2);
        }
    }
}

/* 0x800EFFD8 */
void MachineGunCannon_SwivelWhileIdle(Actor *self, MachineGunCannonData *data)
{
    int damageResult;
    switch (self->phase) {
        case 0:
            data->timer = 64;
            self->phase++;
        case 1:
            data->turretTurn += 16;
            if (data->barrelPitch != 0) {
                if (data->barrelPitch > 0) {
                    data->barrelPitch -= 8;
                } else {
                    data->barrelPitch += 8;
                }
            }
            if (--data->timer == 0) {
                data->timer = 16;
                self->phase++;
            }
            break;
        case 2:
        case 4:
        case 6:
        case 8:
        case 10:
            if (--data->timer == 0) {
                data->timer = 32;
                self->phase++;
            }
            break;
        case 3:
        case 9:
            data->barrelPitch -= 8;
            if (--data->timer == 0) {
                data->timer = 8;
                self->phase++;
            }
            break;
        case 5:
        case 7:
            data->barrelPitch += 8;
            if (--data->timer == 0) {
                data->timer = 8;
                self->phase++;
            }
            break;
        case 11:
            self->phase = 0;
            break;
    }
    if (MachineGunCannon_IsFarFromPlayer(self, data) == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    damageResult = MachineGunCannon_TakeDamage(self, data);
    if (damageResult != 0) {
        if (damageResult > 0) {
            if (damageResult > 1) {
                self->step = 4;
                ENTITY_RESET_PHASE(self);
            } else {
                data->frameCount = 0;
                self->step = 1;
                ENTITY_START_PHASE(self, 2);
            }
            return;
        }
        ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800EFA50 */
void MachineGunCannon_Init(Actor *self, MachineGunCannonData *data)
{
    uint32_t result;
    int life;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->animationPose = 0;
    life = g_entityStats[self->type][self->statsRow].life;
    self->life = life;
    self->maxLife = life;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->barrelPitch = ANGLE_45;
    data->turretTurn = 0;
    data->shotRoll = 0;
    data->damageTaken = 0;
    data->animationLooped = 0;
    data->smokeTimer = 0;
    data->shotTimer = 0;
    data->shotCount = 0;
    data->frameCount = 0;
    data->timer = 0;
    ENTITY_SET_STATE(self, 1);
}

/* 0x800F03F8 */
void MachineGunCannon_FlinchFromHit(Actor *self, MachineGunCannonData *data)
{
    switch (self->phase) {
        case 0:
            self->animation = 1;
            self->animationPose = 0;
            data->animationLooped = 0;
            data->damageTaken = 0;
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
            self->phase++;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if ((signed char)data->animationLooped != 0) {
                    self->animation = 0;
                    self->animationPose = 0;
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
                } else {
                    data->animationLooped++;
                }
            }
            break;
    }
    if (MachineGunCannon_TakeDamage(self, data) < 0) {
        ENTITY_SET_STATE(self, 2);
    }
}

/* 0x800F07F8 */
void MachineGunCannon_SpawnRisingSmokeAbove(Actor *self, MachineGunCannonData *data)
{
    Model *smoke;
    uint32_t random;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->spawnFlags |= 2;
        smoke->type = 3;
        smoke->variant = 0;
        smoke->position.components.x.value = self->position.components.x.value;
        smoke->position.components.y.value = self->position.components.y.value - WORLD_UNITS(128);
        smoke->position.components.z.value = self->position.components.z.value;
        smoke->spawn.settings.spawnSetting = 0;
        smoke->spawn.settings.spawnSetting2 = 0;
        random = NEXT_RANDOM2();
        smoke->spawn.values.spawnValue2 = ((uint16_t)random & 0xf) + 4;
    }
    random = NEXT_RANDOM2();
    data->smokeTimer = ((uint8_t)random & 0x3f) + 32;
}

/* 0x800F0638 */
int MachineGunCannon_AimAtPlayer(Actor *self, MachineGunCannonData *data)
{
    EntityPosition gun;
    EntityPosition playerSpot;
    Player *player = &g_player;
    int onTarget;
    int wantedAngle;
    int delta;
    int deltaSize;
    gun.x.value = self->position.components.x.value;
    gun.y.value = self->position.components.y.value - 0x1000000;
    gun.z.value = self->position.components.z.value;
    playerSpot.x.value = player->position.components.x.value;
    playerSpot.y.value = player->position.components.y.value - WORLD_UNITS(128);
    playerSpot.z.value = player->position.components.z.value;
    onTarget = 0;
    wantedAngle = GetPitchTo(&gun, &playerSpot) - data->shotCount * 4 - 2016;
    delta = ShortestAngleDelta12(data->barrelPitch, wantedAngle);
    deltaSize = abs(delta);
    if (deltaSize > 32) {
        if (delta > 0) {
            data->barrelPitch += 32;
        } else {
            data->barrelPitch -= 32;
        }
    } else {
        data->barrelPitch = wantedAngle;
        onTarget = 1;
    }
    wantedAngle = data->barrelPitch & ANGLE_MASK;
    if (wantedAngle < ANGLE_180) {
        if (wantedAngle > ANGLE_45) {
            data->barrelPitch = ANGLE_45;
            onTarget = 0;
        }
    } else if (wantedAngle < ANGLE_315) {
        data->barrelPitch = ANGLE_315;
        onTarget = 0;
    }
    wantedAngle = GetHeadingTo(&gun, &playerSpot) - self->rotation.heading - ANGLE_180;
    delta = ShortestAngleDelta12(data->turretTurn, wantedAngle);
    deltaSize = abs(delta);
    if (deltaSize > 64) {
        if (delta > 0) {
            data->turretTurn += 64;
        } else {
            data->turretTurn -= 64;
        }
    } else {
        data->turretTurn = wantedAngle;
        onTarget |= 2;
    }
    return onTarget == 3;
}

/* 0x800EF898 */
void UpdateMachineGunCannon(Actor *self)
{
    MachineGunCannonData *data = (MachineGunCannonData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_machineGunCannonStates[self->state](self, data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrame(self, self->animation, (signed char)self->animationPose);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
        g_poseParts[2].pitch += data->barrelPitch;
        g_poseParts[1].heading += data->turretTurn;
        UpdateAnimationRootTransform(self);
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        if (self->life < 32) {
            if ((signed char)data->smokeTimer != 0) {
                data->smokeTimer--;
            } else {
                NEXT_RANDOM2();
                if ((g_randomSeed & 7) == 0) {
                    MachineGunCannon_SpawnRisingSmokeAbove(self, data);
                }
            }
        }
        AddShadow((struct EntityBody *)self, 192, 256, 0);
    }
}

/* 0x800EFB1C */
void MachineGunCannon_RunStep(Actor *self, MachineGunCannonData *data)
{
    EntityStats *stats;
    uint32_t hitKind;
    ShortVector hitCenter;
    g_machineGunCannonSteps[self->step](self, data);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        hitCenter.x = self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units - 128;
        hitCenter.z = self->position.components.z.parts.units;
        if (self->life >= 0) {
            hitKind = HIT_BODY;
        } else {
            hitKind = HIT_TOUCH;
        }
        stats = &g_entityStats[self->type][self->statsRow];
        AddHitSphere(&hitCenter.x, &data->hit,
                     (uint32_t)self->index << 24 | (((stats->hitStrength << 9) | HIT_CLASS_ENEMY) & 0x00ffffffu) | 0x18,
                     hitKind | stats->contactDamage);
    }
}

/* 0x800F04F0 */
int MachineGunCannon_TakeDamage(Actor *self, MachineGunCannonData *data)
{
    int hitResult;
    uint32_t damage;
    damage = data->hit.flags & HIT_DAMAGE;
    if ((data->hit.flags & HIT_FROM_PLAYER) != 0 && damage != 0) {
        hitResult = 1;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        data->damageTaken += (short)damage;
        if (data->damageTaken > 32) {
            hitResult = 2;
        }
        if (AddEntityLife(self, -damage) != 0) {
            hitResult = -1;
        }
    } else {
        hitResult = 0;
        data->damageTaken--;
        if (data->damageTaken < hitResult) {
            data->damageTaken = hitResult;
        }
    }
    return hitResult;
}
