#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_drache_drops.h"
#include "machine_functions.h"
#include "machines_small.h"
#include "model_part_transform_views.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "recoilless_battery_states.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "servbot_mole.h"
#include "sound_names.h"
#include "struct_copies.h"
#include "world_functions.h"

/* 0x800F1C88 */
uint32_t RecoillessBattery_CheckFacingPlayer(Actor *self)
{
    int angleDiff;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    angleDiff = ShortestAngleDelta12(self->rotation.heading + RECOILLESS_BATTERY_DATA(self)->gunTurn, heading);
    if (angleDiff + 16U <= 32) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        return 1;
    }
    return 0;
}

/* 0x800F2128 */
uint32_t ClampRecoillessBatteryPositionX(RecoillessBatteryData *data)
{
    if (data->gunTurn >= 640) {
        data->gunTurn = 640;
        return 1;
    }
    if (data->gunTurn <= -640) {
        data->gunTurn = -640;
        return 0xffffffff;
    }
    return 0;
}

/* 0x800F1A5C */
void RecoillessBattery_SweepGun(Actor *self)
{
    int result;
    uint32_t heading;
    int distance;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            self->turnSpeed = 16;
            self->phase = 1;
        case 1:
            data->timer = 45;
            self->phase = 2;
        case 2:
            if (--data->timer != 0) {
                break;
            }
            self->phase = 3;
        case 3:
            data->gunTurn += self->turnSpeed;
            result = ClampRecoillessBatteryPositionX(data);
            if (result != 0) {
                self->phase = 1;
                self->turnSpeed = -self->turnSpeed;
            }
    }
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    result = ShortestAngleDelta12(self->rotation.heading + data->gunTurn, heading);
    if (result + 1024U <= 2048) {
        distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
        if (distance <= 1600) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            RecoillessBattery_CheckFacingPlayer(self);
        }
    }
}

/* 0x800F1BAC */
void RecoillessBattery_TrackPlayer(Actor *self)
{
    int result;
    uint32_t heading;
    int distance;
    Player *player = &g_player;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
    result = ShortestAngleDelta12(self->rotation.heading + data->gunTurn, heading);
    if (result > 0) {
        data->gunTurn += 32;
    }
    if (result < 0) {
        data->gunTurn -= 32;
    }
    distance = GetDistanceXZ(&self->position.coordinates, &player->position.coordinates);
    if (distance > 2500) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
    result = ClampRecoillessBatteryPositionX(data);
    if (result != 0) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
    RecoillessBattery_CheckFacingPlayer(self);
}

/* 0x800F1750 */
void UpdateRecoillessBattery(Actor *self)
{
    RecoillessBatteryData *data;
    EntityStats *stats;
    int16_t hitCenter[3];
    self->previousAnimation = self->animation;
    data = RECOILLESS_BATTERY_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_recoillessBatteryStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        g_poseParts[2].heading += data->gunTurn;
        UpdateAnimationRootTransform(self);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        stats = g_entityStats[self->type];
        hitCenter[0] = self->position.components.x.parts.units;
        hitCenter[1] = self->position.components.y.parts.units - 180;
        hitCenter[2] = self->position.components.z.parts.units;
        AddHitSphere(hitCenter, &data->hit, (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x400020),
                     stats->contactDamage | HIT_BODY);
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

extern ActorFunc g_recoillessBatterySteps[3];

/* 0x800F19B4 */
void RecoillessBattery_RunStep(Actor *self)
{
    uint32_t hit = RECOILLESS_BATTERY_DATA(self)->hit.flags;
    int damage = hit & HIT_DAMAGE;
    if (damage != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if ((hit & HIT_HEAVY) != 0) {
            PlaySoundAt(SOUND_ENEMY_HIT_HARD, &self->position.coordinates);
        } else {
            PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        }
        if (AddEntityLife(self, -damage) != 0) {
            ENTITY_START_STATE(self, 2);
            RecoillessBattery_ExplodeAndDropPickups(self);
            return;
        }
    }
    g_recoillessBatterySteps[self->step](self);
}

ActorFunc g_recoillessBatteryStates[] = {
    RecoillessBattery_Init,
    RecoillessBattery_RunStep,
    RecoillessBattery_ExplodeAndDropPickups,
};

/* 0x800F18E4 */
void RecoillessBattery_Init(Actor *self)
{
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_recoillessBatteryCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(data, &self->data.words[7]);
    data->gunTurn = self->spawn.values.spawnValue;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2034 */
void RecoillessBattery_ExplodeAndDropPickups(Actor *self)
{
    Model *explosion;
    RecoillessBatteryData *data = RECOILLESS_BATTERY_DATA(self);
    if (self->step == 0) {
        data->timer = 30;
        explosion = CreateCommonModel();
        if (explosion != 0) {
            explosion->flags = 1;
            explosion->type = 8;
            explosion->variant = 1;
            explosion->spawnFlags |= 2;
            explosion->position.components.x.parts.units = self->position.components.x.parts.units;
            explosion->position.components.y.parts.units = self->position.components.y.parts.units - 180;
            explosion->position.components.z.parts.units = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 96;
            explosion->spawn.values.spawnValue2 = data->timer;
        }
        self->step = 1;
    }
    if (--data->timer == 0) {
        DropPickups(&self->position.coordinates, g_entityStats[self->type]->dropTable);
        RemoveActor(self);
    }
}

/* 0x800FE828 */
CollisionShape g_recoillessBatteryCollisionShape = { -32, 32, -64, 0, -32, 32 };

/* 0x800F1CF0 */
void RecoillessBattery_FireShells(Actor *self)
{
    ArcVelocity sv;
    EntityPosition muzzle;
    EntityPosition target;
    SceneObject *spawnedObject;
    Unit *spawnedUnit;
    int heading;
    int32_t targetZ;
    RecoillessBatteryData *data;
    EntityBody *player = &g_playerEntity;
    data = RECOILLESS_BATTERY_DATA(self);
    switch (self->phase) {
        case 0:
            self->subPhase = 3;
            data->aimHeight = 64;
            self->phase = 1;
        case 1:
            sv.x = 0;
            sv.y = -220;
            sv.z = -128;
            TransformPointByModelPart(self, 2, &sv, &sv);
            muzzle.x.value = (uint32_t)sv.x << 16;
            muzzle.y.value = (uint32_t)sv.y << 16;
            muzzle.z.value = (uint32_t)sv.z << 16;
            if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) > 256) {
                target.x.value = player->position.components.x.value;
                targetZ = player->position.components.z.value;
            } else {
                heading = self->rotation.heading + data->gunTurn;
                target.x.value = self->position.components.x.value +
                                 ((uint32_t) * (rcossin_tbl + (heading & ANGLE_MASK) * 2 + 1) << 12);
                targetZ = self->position.components.z.value + ((uint32_t)rcossin_tbl[(heading & ANGLE_MASK) * 2] << 12);
            }
            target.z.value = targetZ;
            target.y.parts.units = player->position.components.y.parts.units + data->aimHeight;
            spawnedObject = CreateStageObject();
            if (spawnedObject != 0) {
                spawnedObject->flags = 1;
                spawnedObject->type = 7;
                spawnedObject->subtype = 0;
                spawnedObject->variant = 0;
                spawnedObject->position.coordinates = muzzle;
                sv = CalcArcVelocityAtAngle(&muzzle, &target, -384, 64, 2500);
                spawnedObject->velocity.x = 0;
                spawnedObject->velocity.y = sv.y;
                spawnedObject->velocity.z = -sv.z;
                spawnedObject->sizeGrowthData.blastSize = 64;
                spawnedObject->rotation.roll = 0;
                spawnedObject->rotation.pitch = 0;
                spawnedObject->rotation.heading = self->rotation.heading + data->gunTurn;
                spawnedObject->moveHeading = 32;
                spawnedObject->acceleration.y = 64;
                spawnedObject->spawn.values.spawnValue = g_entityStats[self->type]->attackDamage;
                spawnedObject->spawn.values.spawnValue2 = 0xad;
                spawnedUnit = CreateCommonUnit();
                if (spawnedUnit != 0) {
                    spawnedUnit->flags = 3;
                    spawnedUnit->type = 0;
                    spawnedUnit->variant = 3;
                    spawnedUnit->spawnFlags |= 2;
                    spawnedUnit->position.x = muzzle.x.parts.units;
                    spawnedUnit->position.y = muzzle.y.parts.units;
                    spawnedUnit->position.z = muzzle.z.parts.units;
                    spawnedUnit->spawn.values.spawnValue = 192;
                }
            }
            self->phase = 2;
            data->timer = 10;
            break;
        case 2:
            if (--data->timer == 0) {
                self->phase = 1;
                data->aimHeight -= 64;
                if (--self->subPhase == 0) {
                    self->phase = 3;
                    data->timer = 30;
                }
            }
            break;
        case 3:
            if (--data->timer == 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) > 2500) {
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}
