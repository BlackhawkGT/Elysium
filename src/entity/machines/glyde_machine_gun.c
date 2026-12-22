#include "angles.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "glyde_gun_functions.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "machine_functions.h"
#include "main_flow_functions.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "position_math_functions.h"
#include "random.h"
#include "scalar_types.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EFFC0 */
void GlydeMachineGun_StepGunTowardTarget(Actor *self)
{
    int current;
    int target;
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    current = data->gunPitch;
    target = data->targetPitch;
    if (target > current) {
        current += 16;
        if (current > target) {
            current = target;
        }
    } else {
        current -= 16;
        if (current < target) {
            current = target;
        }
    }
    data->gunPitch = current;
    current = data->gunTurn;
    target = data->targetTurn;
    if (target > current) {
        current += 16;
        if (current > target) {
            current = target;
        }
    } else {
        current -= 16;
        if (current < target) {
            current = target;
        }
    }
    data->gunTurn = current;
}

/* 0x800F0410 */
uint32_t GlydeMachineGun_TakeDamage(Actor *self)
{
    int died;
    uint32_t damage;
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    damage = data->hit.flags & HIT_DAMAGE;
    if (damage != 0 && (data->hit.flags & (HIT_FROM_PLAYER | HIT_KNOCKDOWN | HIT_ATTACK | HIT_STRENGTH_RESULT)) != 0) {
        data->lastHitHeading = data->hitHeading;
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        died = AddEntityLife(self, -damage);
        if (died != 0) {
            ENTITY_START_STATE(self, 2);
            return 0xffffffff;
        }
    }
    return 0;
}

/* 0x800F1CFC */
void GlydeMachineGun_Init(Actor *self)
{
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelVariant(self, 0);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->rotation.heading ^= ANGLE_180;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->scale.x = 1536;
    self->scale.y = 1536;
    self->scale.z = 1536;
    MoveEntityLocal((struct EntityBody *)self, 0, 0, 256);
    self->engineFlags |= ENGINE_ALWAYS_IN_VIEW;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->collisionShape = &g_glydeMachineGunCollisionShape;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->extra.timer = 30;
    ENTITY_START_STATE(self, 1);
    MarkEntityCell(self->index, 0);
}

/* 0x800F22C8 */
void GlydeMachineGun_ExplodeAndSmoke(Actor *self)
{
    Model *spawned;
    PartPosition *gunPosition;
    PaddedShortVector smokeSpot;
    PaddedShortVector smokePosition;
    int step;
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    step = self->step;
    switch (step) {
        case 0:
            data->status = GLYDE_MACHINE_GUN_IGNORES_HITS;
            self->step = 1;
            data->extra.timer = 10;
            spawned = CreateCommonModel();
            if (spawned != 0) {
                gunPosition = GetModelPartPosition(self, 1);
                spawned->flags = 1;
                spawned->type = 8;
                spawned->variant = 0;
                spawned->spawnFlags |= 2;
                spawned->position.components.x.parts.units = gunPosition->x;
                spawned->position.components.y.parts.units = gunPosition->y;
                spawned->position.components.z.parts.units = gunPosition->z;
                spawned->spawn.values.spawnValue = 30;
                spawned->spawn.values.spawnValue2 = data->extra.timer;
            }
            break;
        case 1:
            self->tint = 0x4214;
            if ((data->extra.timer & 1) != 0) {
                self->tint = ENTITY_TINT_FLASH;
            }
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->tint = ENTITY_TINT_NORMAL;
                self->step++;
                data->extra.timer = 40;
                data->status |= GLYDE_MACHINE_GUN_NO_HIT_SPHERE;
                self->parts[1].display |= PART_HIDDEN;
                CountEnemyDefeat();
                spawned = CreateStageModel();
                if (spawned != 0) {
                    smokeSpot.x = 0;
                    smokeSpot.y = -8;
                    smokeSpot.z = 12;
                    TransformPointByModelPart(self, 1, &smokeSpot, &smokePosition);
                    spawned->flags = 1;
                    spawned->type = 3;
                    spawned->variant = 0;
                    spawned->spawnFlags |= 2;
                    spawned->position.components.x.parts.units = smokePosition.x;
                    spawned->position.components.y.parts.units = smokePosition.y;
                    spawned->position.components.z.parts.units = smokePosition.z;
                    spawned->spawn.settings.spawnSetting = 0;
                    *(signed char *)&spawned->spawn.settings.spawnSetting2 = -1;
                    spawned->spawn.values.spawnValue2 = 60;
                    FLYING_SMOKE_DATA(spawned)->owner = (EntityBody *)self;
                    return;
                }
            }
            break;
        case 2:
            break;
    }
}

/* 0x800F2004 */
int GlydeMachineGun_AddRandomSteer(Actor *self, int angle)
{
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    angle += (rand() & 0x3f) - 32;
    if (angle < -384 || angle > 384) {
        data->status |= GLYDE_MACHINE_GUN_HOLD_FIRE;
        if (angle < 0) {
            angle = -384;
        } else {
            angle = 384;
        }
    }
    return angle;
}

/* 0x800EFDC0 */
void GlydeMachineGun_WanderNearPlayer(Actor *self)
{
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    int v;
    int height;
    EntityPosition *position;
    short origin[2];
    short toPlayer[2];
    switch (self->phase) {
        case 0:
            data->status = 0;
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
        case 1:
            if (--data->extra.timer == -1) {
                v = rand();
                data->extra.timer = (v & 3) + 4;
                position = &self->position.coordinates;
                if (GetDistanceXZ(&g_playerEntity.position.coordinates, position) <= 2560) {
                    ENTITY_START_PHASE(self, 2);
                    data->extra.timer = 15;
                    v = GetHeadingTo(position, &g_playerEntity.position.coordinates);
                    v = ShortestAngleDelta12(self->rotation.heading, v);
                    data->targetTurn = GlydeMachineGun_AddRandomSteer(self, v);
                    v = GetDistanceXZ(position, &g_playerEntity.position.coordinates);
                    height = self->position.components.y.parts.units;
                    origin[0] = 0;
                    origin[1] = 0;
                    toPlayer[0] = (short)v;
                    v = g_playerEntity.position.components.y.parts.units;
                    height += 100;
                    height -= v;
                    toPlayer[1] = height;
                    v = GetAngleTo2D(origin, toPlayer);
                    v = ShortestAngleDelta12(v, 1024);
                    data->targetPitch = GlydeMachineGun_AddRandomSteer(self, v);
                }
            }
            break;
        case 2:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                data->extra.timer = 0;
            }
            GlydeMachineGun_StepGunTowardTarget(self);
            break;
    }
}

/* 0x800F0040 */
void GlydeMachineGun_FireBursts(Actor *self)
{
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    short heading;
    uintptr_t value;
    PartPosition *gunPosition;
    SceneObject *bullet;
    switch (self->phase) {
        case 0:
            ENTITY_START_PHASE(self, 1);
            self->tint = ENTITY_TINT_NORMAL;
            value = rand();
            data->extra.timer = ((uint16_t)value & 0xf) + 30;
            data->burstLeft = 0;
        case 1:
            data->extra.timer--;
            if (data->extra.timer == 0) {
                ENTITY_START_PHASE(self, 2);
                value = rand();
                data->extra.timer = ((uint16_t)value & 0x3f) + 60;
            }
            if ((data->status & GLYDE_MACHINE_GUN_HOLD_FIRE) == 0 && --data->burstLeft == -1) {
                data->burstLeft = 3;
                gunPosition = GetModelPartPosition(self, 1);
                bullet = CreateStageObject();
                value = (uintptr_t)g_entityStats[self->type];
                if (bullet != 0) {
                    bullet->flags = 1;
                    bullet->type = 9;
                    bullet->variant = 0x84;
                    bullet->spawnFlags |= 2;
                    bullet->position.components.x.parts.units = gunPosition->x;
                    bullet->position.components.y.parts.units = gunPosition->y;
                    bullet->position.components.z.parts.units = gunPosition->z;
                    bullet->rotation.pitch = -data->gunPitch;
                    heading = self->rotation.heading;
                    bullet->rotation.heading = (heading ^ ANGLE_180) + data->gunTurn;
                    bullet->rotation.roll = 0;
                    bullet->spawn.values.spawnValue = (uint16_t)((EntityStats *)value)->hitRadiusData.shotLifetime;
                    bullet->spawn.values.spawnValue2 = (uint16_t)((EntityStats *)value)->reputationCost;
                }
            }
            break;
        case 2:
            if (--data->extra.timer == 0) {
                ENTITY_START_STATE(self, 1);
            }
            break;
    }
    GlydeMachineGun_StepGunTowardTarget(self);
}

/* 0x800EFD50 */
void GlydeMachineGun_RunStep(Actor *self)
{
    GlydeMachineGunData *data = GLYDE_MACHINE_GUN_DATA(self);
    self->tint = ENTITY_TINT_NORMAL;
    g_glydeMachineGunSteps[self->step](self);
    if ((data->status & GLYDE_MACHINE_GUN_IGNORES_HITS) == 0) {
        GlydeMachineGun_TakeDamage(self);
    }
}

/* 0x80102474 */
CollisionShape g_glydeMachineGunCollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x80102490 */
void (*g_glydeMachineGunSteps[2])(Actor *self) = { GlydeMachineGun_WanderNearPlayer, GlydeMachineGun_FireBursts };

/* 0x800F1B4C */
void UpdateGlydeMachineGun(Actor *self)
{
    GlydeMachineGunData *data;
    int status;
    EntityStats *stats;
    PartPosition *bodyPosition;
    uint32_t noLockOn;
    PartAngles *gunPose;
    self->previousAnimation = self->animation;
    data = GLYDE_MACHINE_GUN_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_glydeMachineGunStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        status = (signed char)data->status;
        stats = g_entityStats[self->type];
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        if ((status & GLYDE_MACHINE_GUN_NO_HIT_SPHERE) == 0) {
            bodyPosition = GetModelPartPosition(self, 0);
            noLockOn = ((status & GLYDE_MACHINE_GUN_NO_LOCK_ON) != 0) * HIT_NO_LOCK_ON;
            AddHitSphere(&bodyPosition->x, &data->hit,
                         ((uint32_t)self->index << 24) |
                             ((noLockOn | HIT_COMPARE_STRENGTH | HIT_CLASS_ENEMY) & 0x00ffffffu) |
                             (((stats->hitStrength << 9) | HIT_RECORD_ATTACKER_DIRECTION) & 0x00ffffffu) |
                             (stats->stunDamage >> 2),
                         HIT_BODY);
        }
        gunPose = &g_pose.parts[1];
        gunPose->heading += data->gunTurn;
        gunPose->pitch += data->gunPitch;
        UpdateAnimationRootTransform(self);
    }
}
