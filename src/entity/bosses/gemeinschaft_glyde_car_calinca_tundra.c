#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "controller.h"
#include "controller_views.h"
#include "effects_small.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "menu_data.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "glyde_car_steps.h"
#include "boss_functions.h"
#include "glyde_car_core.h"
#include "hit_record.h"
#include "pose.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"
void QueueTexturedQuadAtPoint();


/* 0x800FB0E4 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_GrowPulseAndShrinkFlash(Unit *self)
{
    int wave;
    int color;
    ColorWaveUnitData *data;

    data = (ColorWaveUnitData *)&self->data;
    switch (self->step) {
        case 0:
            if (data->size < self->spawn.values.spawnValue) {
                data->size += (signed char)self->spawn.settings.spawnSetting3;
            } else {
                data->size = self->spawn.values.spawnValue;
                self->step++;
            }
            break;
        case 1:
            if ((signed char)self->spawn.settings.spawnSetting4 < 16) {
                self->spawn.settings.spawnSetting4++;
                wave = g_sinTable64[self->spawn.settings.spawnSetting4 & 0x1f];
                data->size = (self->spawn.values.spawnValue * wave >> 14) + self->spawn.values.spawnValue;
                color = wave >> 5;
                data->colorCodeData.colorCode = ((color << 16) | (color << 8) | color) + 0x2e7f7f7f;
            } else if (self->phase != 0) {
                self->spawn.settings.spawnSetting4++;
                wave = g_sinTable64[self->spawn.settings.spawnSetting4 & 0x1f];
                data->size = (self->spawn.values.spawnValue * wave >> 14) + self->spawn.values.spawnValue;
                color = wave >> 5;
                data->colorCodeData.colorCode = ((color << 16) | (color << 8) | color) + 0x2e7f7f7f;
                if ((self->spawn.settings.spawnSetting4 & 0x1f) == 0x1f) {
                    self->spawn.settings.spawnSetting4 = 0;
                    self->step++;
                }
            }
            break;
        case 2:
            data->size -= self->spawn.values.spawnValue >> 3;
            if ((signed char)++self->spawn.settings.spawnSetting4 == 8) {
                data->size = 0;
                self->step = 3;
            }
            break;
        case 3:
            if ((g_controller1Pressed & PAD_CIRCLE) != 0) {
                self->state = 0;
            }
            break;
    }
    QueueTexturedQuadAtPoint(self);
}

/* 0x800F1FBC */
void GemeinschaftGlydeCar_FireMissile(Actor *self, signed char side)
{
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    SceneObject *shot;
    struct {
        short localMuzzle[4];
        short muzzle[4];
    } points;
    if ((*(uint16_t *)&g_controller1HeldLow8 & PAD_UP) != 0) {
        g_glydeCarDebugCounter++;
    }
    if ((*(uint16_t *)&g_controller1HeldLow8 & PAD_DOWN) != 0) {
        g_glydeCarDebugCounter--;
    }
    shot = CreateStageObject();
    if (shot != 0) {
        shot->spawnFlags |= 2;
        shot->flags = 1;
        shot->type = 0x2e;
        shot->subtype = 0;
        shot->variant = 0x80;
        if (side == 2) {
            shot->rotation.heading = self->rotation.heading + data->gunHeadings[0] + 128;
            shot->rotation.pitch = ANGLE_360 - data->leftGunPitch;
            shot->rotation.roll = 0;
            points.localMuzzle[0] = 0;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 238;
            TransformPointByModelPart(self, 2, points.localMuzzle, points.muzzle);
        } else {
            shot->rotation.heading = self->rotation.heading + data->gunHeadings[1] + 128;
            shot->rotation.pitch = ANGLE_360 - data->rightGunPitch;
            shot->rotation.roll = 0;
            points.localMuzzle[0] = 0;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 238;
            TransformPointByModelPart(self, 4, points.localMuzzle, points.muzzle);
        }
        shot->position.components.x.value = points.muzzle[0] * 0x10000;
        shot->position.components.y.value = points.muzzle[1] * 0x10000;
        shot->position.components.z.value = points.muzzle[2] * 0x10000;
        shot->variant = 0x81;
        shot->spawn.values.spawnValue = 0x50;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type]->attackDamage;
    }
}

/* 0x800F0BAC */
void UpdateGemeinschaftGlydeCar_CalincaTundra(Actor *self)
{
    HitRecord *bodyHit;
    EntityStats *stats;
    GemeinschaftGlydeCarParts *parts;
    GemeinschaftGlydeCarData *data;
    signed char i;
    short localPoint[3];
    uint16_t worldPoint[4];
    uint16_t capsuleEnd[4];
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    stats = g_entityStats[self->type];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    if (self->state != 0) {
        GemeinschaftGlydeCar_CalincaTundra_TakeDamage(self);
    }
    g_glydeCarStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[6].heading += data->turretHeading + ANGLE_180;
    g_poseParts[5].heading += data->gunAim + ANGLE_90;
    g_poseParts[1].heading += data->gunHeadings[0] + ANGLE_180;
    g_poseParts[3].heading += data->gunHeadings[1] + ANGLE_180;
    g_poseParts[2].pitch += data->leftGunPitch;
    g_poseParts[4].pitch += data->rightGunPitch;
    UpdateAnimationRootTransform(self);
    parts = data->parts;
    QueueCollisionProbe(self, 1, 0, 0);
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_AIMING) != 0) {
        GemeinschaftGlydeCar_CalincaTundra_AimPart6AtPlayer(self);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED) != 0) {
        GemeinschaftGlydeCar_CalincaTundra_LobShot(self, parts->lobSetting);
        data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING) != 0) {
        GemeinschaftGlydeCar_CalincaTundra_FireSideMissileBursts(self);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) != 0) {
        GemeinschaftGlydeCar_CalincaTundra_ChargeAndSweepBeam(self);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING) != 0) {
        GemeinschaftGlydeCar_EmitCoreEffects(self);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE) != 0) {
        GemeinschaftGlydeCar_EmitPartEffects(self, 1, 0);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE) != 0) {
        GemeinschaftGlydeCar_EmitPartEffects(self, 3, 1);
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) != 0) {
        GemeinschaftGlydeCar_EmitPart7Effects(self);
    }
    for (i = 0; i < 8; i++) {
        parts->hits[i].x = self->previousPosition.x.parts.units;
        parts->hits[i].z = self->previousPosition.z.parts.units;
        parts->hits[i].flags = 0;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) == 0) {
        localPoint[0] = 238;
        localPoint[1] = -686;
        localPoint[2] = -73;
        TransformPointByModelPart(self, 7, localPoint, worldPoint);
        localPoint[0] = 238;
        localPoint[1] = -686;
        localPoint[2] = 267;
        TransformPointByModelPart(self, 7, localPoint, capsuleEnd);
        bodyHit = &parts->hits[0];
        AddHitCapsule(worldPoint, 29, capsuleEnd, 29, bodyHit,
                      (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9,
                      stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
        localPoint[0] = 29;
        localPoint[1] = -686;
        localPoint[2] = 259;
        TransformPointByModelPart(self, 7, localPoint, worldPoint);
        localPoint[0] = -232;
        localPoint[1] = -686;
        localPoint[2] = 259;
        TransformPointByModelPart(self, 7, localPoint, capsuleEnd);
        AddHitCapsule(worldPoint, 29, capsuleEnd, 29, bodyHit,
                      (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9,
                      stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
        localPoint[0] = 0;
        localPoint[1] = -686;
        localPoint[2] = 0;
        TransformPointByModelPart(self, 7, localPoint, worldPoint);
        AddHitSphere(worldPoint, bodyHit,
                     (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x1d,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[0] >= 0) {
        localPoint[0] = 0;
        localPoint[1] = -92;
        localPoint[2] = 0;
        TransformPointByModelPart(self, 1, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[1],
                     (uint32_t)parts->hitOwners[0]->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x22,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[1] >= 0) {
        localPoint[0] = 0;
        localPoint[1] = -92;
        localPoint[2] = 0;
        TransformPointByModelPart(self, 3, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[2],
                     (uint32_t)parts->hitOwners[1]->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x22,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[2] >= 0) {
        localPoint[0] = 192;
        localPoint[1] = -184;
        localPoint[2] = 176;
        TransformPointByModelPart(self, 6, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[3],
                     (uint32_t)parts->hitOwners[2]->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x15,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[3] >= 0) {
        localPoint[0] = 0;
        localPoint[1] = -184;
        localPoint[2] = 176;
        TransformPointByModelPart(self, 6, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[4],
                     (uint32_t)parts->hitOwners[3]->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x15,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[4] >= 0) {
        localPoint[0] = -192;
        localPoint[1] = -184;
        localPoint[2] = 176;
        TransformPointByModelPart(self, 6, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[5],
                     (uint32_t)parts->hitOwners[4]->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x15,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    if (parts->partLife[5] >= 0) {
        localPoint[0] = 113;
        localPoint[1] = -112;
        localPoint[2] = -112;
        TransformPointByModelPart(self, 6, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[6],
                     (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x3c,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
        localPoint[0] = -113;
        localPoint[1] = -112;
        localPoint[2] = -112;
        TransformPointByModelPart(self, 6, localPoint, worldPoint);
        AddHitSphere(worldPoint, &parts->hits[6],
                     (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x3c,
                     stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
    }
    localPoint[0] = 224;
    localPoint[1] = 19;
    localPoint[2] = 0;
    TransformPointByModelPart(self, 5, localPoint, worldPoint);
    AddHitSphere(worldPoint, &parts->hits[7],
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x23,
                 stats->contactDamage | (HIT_BODY | HIT_NO_DANGER_WARNING));
}
