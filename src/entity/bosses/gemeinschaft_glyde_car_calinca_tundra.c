#include "angles.h"
#include "attached_flame_work.h"
#include "audio_functions.h"
#include "boss_functions.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "controller.h"
#include "controller_views.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "drill_bon_steps.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "engurbot_glyde_car.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "extending_beam_work_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gemeinschaft_part_heading.h"
#include "glyde_car_core.h"
#include "glyde_car_steps.h"
#include "hit_record.h"
#include "hover_gustaff.h"
#include "menu_data.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "rising_smoke_work_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "sera.h"
#include "servbot_mole.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "units.h"
#include "weapon_functions.h"
#include "wojigairon_attack_tables.h"
#include "world_functions.h"
#include "world_units.h"
#include "zimmerman_glyde_gun.h"

uint16_t g_glydeCarBirdbotHeadings[4] = {
    0,
    1536,
    1024,
    512,
};

/* 0x800FD764 */
int16_t g_glydeCarBirdbotLaunchSpeeds[8] = { 768, 352, 832, 256, 896, 224, 928, 400 };

extern ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesStates[];

extern CollisionShape g_gemeinschaftGlydeCarTrainScenesCollisionShape;

void GemeinschaftGlydeCar_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene);

extern ActorDataSceneFunc g_gemeinschaftGlydeCarTrainScenesActions[];

uint32_t g_glydeCarSweepVoices[4] = { 0x271, 0x272, 0x273, 0x274 };

#undef mediumDetailDistance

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

/* 0x800F39B0 */
int GemeinschaftGlydeCar_GetPart5HeadingToPlayer(Actor *self)
{
    struct {
        PaddedShortVector localPoint;
        PaddedShortVector worldPoint;
        EntityPosition position;
    } work;

    work.localPoint.x = 112;
    work.localPoint.y = 19;
    work.localPoint.z = 0;
    TransformPointByModelPart(self, 5, &work.localPoint, &work.worldPoint);
    work.position.x.value = (uint32_t)(int32_t)work.worldPoint.x << 16;
    work.position.y.value = (uint32_t)(int32_t)work.worldPoint.y << 16;
    work.position.z.value = (uint32_t)(int32_t)work.worldPoint.z << 16;
    return GetHeadingTo(&work.position, &g_player.position.coordinates);
}

/* 0x800F1EA8 */
void GemeinschaftGlydeCar_SpawnBeam(Actor *self)
{
    GemeinschaftGlydeCarData *data;
    EntityStats *stats;
    Model *model;
    ShortVector localPoint;
    ShortVector worldPoint;

    stats = g_entityStats[self->type];
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    model = CreateStageModel();
    if (model != 0) {
        model->spawnFlags |= 2;
        model->flags = 1;
        model->type = 0x56;
        model->subtype = 0;
        model->variant = 0;
        model->statsRow = 0;
        model->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        localPoint.x = 256;
        localPoint.y = 0;
        localPoint.z = 0;
        TransformPointByModelPart(self, 5, &localPoint, &worldPoint);
        model->position.components.x.value = (int)((uint32_t)(int)worldPoint.x << 16);
        model->position.components.y.value = (int)((uint32_t)(int)worldPoint.y << 16);
        model->position.components.z.value = (int)((uint32_t)(int)worldPoint.z << 16);
        model->rotation.pitch = -56;
        model->rotation.roll = 0;
        model->rotation.heading = self->rotation.heading + data->gunHeading;
        model->subPhase = stats->shotDamage;
        data->beam = model;
    }
}

/* 0x800F3AF0 */
void GemeinschaftGlydeCar_EmitCoreEffects(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    GemeinschaftGlydeCarVoice *voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    GemeinschaftGlydeCarParts *parts;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    struct {
        short localPoint[4], corePoint[4];
    } points;
    signed char i;

    parts = data->parts;
    if (*(signed char *)&self->parts[6].display & PART_HIDDEN) {
        return;
    }
    data->coreEffectTimer--;
    if (data->coreEffectTimer & 1) {
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0;
            spawnedUnit->subtype = 0;
            spawnedUnit->variant = 0;
            spawnedUnit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            points.localPoint[0] = 0;
            points.localPoint[1] = -112;
            points.localPoint[2] = -112;
            TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
            NEXT_RANDOM2();
            spawnedUnit->position.x = points.corePoint[0] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            NEXT_RANDOM2();
            spawnedUnit->position.y = points.corePoint[1] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            NEXT_RANDOM2();
            spawnedUnit->position.z = points.corePoint[2] + ((uint32_t)(((g_randomSeed & 0x1ff) - 256) * 384) >> 8);
            spawnedUnit->spawn.settings.spawnSetting = (NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    if (data->coreEffectTimer == 0) {
        self->parts[6].display |= PART_HIDDEN;
        for (i = 0; i < 3; i++) {
            if (parts->smoke[i] != (Model *)-1) {
                parts->smoke[i]->step = 2;
                parts->smoke[i] = (Model *)-1;
            }
        }
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->type = 7;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0;
            points.localPoint[0] = 0;
            points.localPoint[1] = -112;
            points.localPoint[2] = -112;
            TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
            spawnedModel->position.components.x.parts.units = points.corePoint[0];
            spawnedModel->position.components.y.parts.units = points.corePoint[1];
            spawnedModel->position.components.z.parts.units = points.corePoint[2];
            spawnedModel->spawn.values.spawnValue = 0xff;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
        PlaySoundPanned(SOUND_GLYDE_CAR_CORE_DESTROYED, 0, 0);
        voice->partLossFlags = 3;
        if (parts->partLife[5] < 0) {
            if (parts->partLife[2] >= 0) {
                self->life -= (uint16_t)parts->partLife[2];
                parts->partLife[2] = -1;
            }
            if (parts->partLife[3] >= 0) {
                self->life -= (uint16_t)parts->partLife[3];
                parts->partLife[3] = -1;
            }
            if (parts->partLife[4] >= 0) {
                self->life -= (uint16_t)parts->partLife[4];
                parts->partLife[4] = -1;
            }
        } else {
            self->life -= (uint16_t)parts->partLife[5];
        }
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->subtype = 0;
            spawnedModel->variant = 0x15;
            spawnedModel->statsRow = 6;
            spawnedModel->position.components.x.value = 0;
            spawnedModel->position.components.y.value = 0xffc0;
            spawnedModel->position.components.z.value = 0;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 0;
            FLYING_SMOKE_DATA(spawnedModel)->owner = (EntityBody *)self;
        }
        for (i = 0; i < 4; i++) {
            spawnedActor = CreateActor();
            if (spawnedActor != 0) {
                spawnedActor->flags = 1;
                spawnedActor->type = 0x2d;
                spawnedActor->subtype = 0;
                spawnedActor->variant = 0x41;
                spawnedActor->statsRow = 6;
                spawnedActor->rotation.heading = g_glydeCarBirdbotHeadings[i];
                spawnedActor->spawnFlags |= 2;
                points.localPoint[0] = 0;
                points.localPoint[1] = -112;
                points.localPoint[2] = -112;
                TransformPointByModelPart(self, 6, points.localPoint, points.corePoint);
                spawnedActor->position.components.x.value = (points.corePoint[0] + g_glydeCarBirdbotSpots[i * 2]) << 16;
                spawnedActor->position.components.y.value = points.corePoint[1] << 16;
                spawnedActor->position.components.z.value = (points.corePoint[2] + g_glydeCarBirdbotSpots[i * 2 + 1])
                                                            << 16;
                spawnedActor->velocity.y = -g_glydeCarBirdbotLaunchSpeeds[i * 2];
                spawnedActor->velocity.z = -g_glydeCarBirdbotLaunchSpeeds[i * 2 + 1];
                spawnedActor->spawn.settings.spawnSetting = 0;
                spawnedActor->spawn.settings.spawnSetting2 = 0;
                *(short *)&spawnedActor->spawn.settings.spawnSetting3 = 0;
            }
        }
        PlaySoundAt(g_glydeCarCoreBlastSounds[NEXT_RANDOM2() & 3], &self->position.coordinates);
        data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING;
    }
}

/* 0x800FB328 */
void QueueTexturedQuadAtPoint(Unit *unit)
{
    uint32_t pointZ;
    EffectSprite *packet;
    packet = (EffectSprite *)g_nextEffectPacket;
    ((EffectSprite *)g_nextEffectPacket)->colorCode = COLOR_WAVE_UNIT_DATA(unit)->colorCodeData.colorCode;
    packet->xy = (uint32_t) * (uint16_t *)&unit->position.y << 16 | unit->position.x & 0xffff;
    pointZ = *(uint16_t *)&unit->position.z;
    packet->uv0Clut = 0x7dd12020;
    packet->z = pointZ;
    packet->uv1Tpage = 0x2f203f;
    packet->uv2 = 0x3f20;
    packet->uv3 = 0x3f3f;
    packet->sizeAngle = (int)COLOR_WAVE_UNIT_DATA(unit)->size;
    packet->x3y3 = 0;
    *(uintptr_t *)&g_nextEffectPacket = (uintptr_t)g_nextEffectPacket + 0x28;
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
    g_gemeinschaftGlydeCarCalincaTundraStates[self->state](self);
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

/* 0x800F1738 */
void GemeinschaftGlydeCar_CalincaTundra_WaitForBattleStart(Actor *self)
{
    GemeinschaftGlydeCarParts *data;
    int battleStarted;
    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    battleStarted = IsGameFlagSet(FLAG_TRAIN_BATTLE_STARTED);
    if (battleStarted != 0) {
        self->phase = 0;
        self->step++;
        data->attackTimer = 90;
        self->spawn.settings.spawnSetting3 = 3;
    }
}

/* 0x800F1794 */
void GemeinschaftGlydeCar_CalincaTundra_LobShellVolleys(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    uint16_t attacks;
    short timer;
    uint8_t c;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    GemeinschaftGlydeCarVoice *voice;
    parts = data->parts;
    attacks = data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_AIMING;
    voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    switch (self->phase) {
        case 0:
            timer = parts->attackTimer;
            if (timer != 0) {
                parts->attackTimer = timer - 1;
                return;
            }
            self->phase++;
            parts->attackTimer = 0;
            self->spawn.settings.spawnSetting = 0;
            self->spawn.settings.spawnSetting2 = 18;
            return;
        case 1:
            timer = parts->attackTimer;
            if (timer == 0) {
                if (*(signed char *)&self->spawn.settings.spawnSetting2 != 0) {
                    if ((signed char)self->spawn.settings.spawnSetting < 3) {
                        if ((voice->dialogueFlags & 1) == 0) {
                            PlaySoundPanned(0x28d, 0, 0);
                            voice->dialogueFlags |= 1;
                        }
                        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED;
                        parts->lobSetting = self->spawn.settings.spawnSetting;
                        self->spawn.settings.spawnSetting2--;
                        parts->attackTimer = 10;
                        self->spawn.settings.spawnSetting++;
                        return;
                    }
                    self->spawn.settings.spawnSetting = 0;
                    return;
                }
                self->phase++;
                return;
            }
            parts->attackTimer = timer - 1;
            return;
        case 2:
            if (g_objectLiveMask == 0) {
                data->statusData.status = attacks & ~GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL;
                self->phase = 3;
                return;
            }
            break;
        case 3:
            if (*(signed char *)&self->spawn.settings.spawnSetting3 != 0) {
                if (ReadAreaSignal(data->areaSignal, 0) != 0) {
                    parts->attackTimer = 120;
                    self->phase = 0;
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL;
                    if (--*(signed char *)&self->spawn.settings.spawnSetting3 == 2 && (voice->dialogueFlags & 2) == 0) {
                        PlaySoundPanned(0x28f, 0, 0);
                        voice->dialogueFlags |= 2;
                        return;
                    }
                }
            } else {
                self->step++;
                self->phase = 0;
                PlaySoundPanned(0x28e, 0, 0);
            }
            break;
    }
}

/* 0x800F1B44 */
void GemeinschaftGlydeCar_CalincaTundra_StartTalkAfterDelay(Actor *self)
{
    short timer;
    uint8_t phase;
    EntityBody *partner;
    GemeinschaftGlydeCarParts *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self)->parts;
    phase = self->phase;
    partner = g_secondStageEntity.body;
    if (phase == 0) {
        timer = data->dialogueDelay;
        if (timer == 0) {
            self->phase = phase + 1;
            BeginDialogueWithEntity((EntityBody *)self, 0x12, 0, MESSAGE_CALINCA_TUNDRA_B_CAR_WARP_TO_STAGE_53);
            g_stageSharedValues.trainLife = (int)partner->life;
            return;
        }
        data->dialogueDelay = timer - 1;
    }
}

/* 0x800F3A20 */
void GemeinschaftGlydeCar_CalincaTundra_FireSideMissileBursts(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    GemeinschaftGlydeCarParts *parts;
    parts = data->parts;
    GemeinschaftGlydeCar_AimAtPlayerSide(self, 0);
    GemeinschaftGlydeCar_AimAtPlayerSide(self, 1);
    if (parts->burstCount < 3) {
        if (parts->burstTimer == 0) {
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE) == 0) {
                GemeinschaftGlydeCar_FireMissile(self, 2);
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE) == 0) {
                GemeinschaftGlydeCar_FireMissile(self, 4);
            }
            parts->burstTimer = 2;
            parts->burstCount++;
        } else {
            parts->burstTimer--;
        }
    } else {
        parts->burstTimer = 30;
        parts->burstCount = 0;
    }
}

/* 0x800F19E8 */
void GemeinschaftGlydeCar_CalincaTundra_FireCannonAndLobShells(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    parts = data->parts;
    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_AIMING;
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0) {
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE) != 0) {
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE;
    }
    if (IsGameFlagSet(0x582) != 0) {
        switch (self->phase) {
            case 0:
                if (parts->attackTimer != 0) {
                    parts->attackTimer--;
                } else {
                    self->phase = 1;
                    parts->attackTimer = 0;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 15;
                }
                break;
            case 1:
                if (parts->attackTimer == 0) {
                    if (*(signed char *)&self->spawn.settings.spawnSetting2 != 0) {
                        if ((signed char)self->spawn.settings.spawnSetting < 3) {
                            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT_REQUESTED;
                            parts->lobSetting = self->spawn.settings.spawnSetting;
                            parts->attackTimer = 20;
                            self->spawn.settings.spawnSetting++;
                            self->spawn.settings.spawnSetting2--;
                        } else {
                            self->spawn.settings.spawnSetting = 0;
                        }
                    } else {
                        self->phase = 0;
                        parts->attackTimer = 40;
                    }
                } else {
                    parts->attackTimer--;
                }
                break;
        }
    } else {
        self->phase = 0;
        parts->attackTimer = 0;
    }
}

/* 0x800F224C */
void GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(Actor *self)
{
    short turn;
    int angleToPlayer;
    uint32_t heading;
    struct {
        LongVector position;
        PaddedShortVector localPoint;
        PaddedShortVector part5Point;
    } points;
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    points.localPoint.x = 256;
    points.localPoint.y = 0;
    points.localPoint.z = 0;
    TransformPointByModelPart(self, 5, &points.localPoint, &points.part5Point);
    points.position.x = (int32_t)points.part5Point.x * 0x10000;
    points.position.y = (int32_t)points.part5Point.y * 0x10000;
    points.position.z = (int32_t)points.part5Point.z * 0x10000;
    heading = GetHeadingTo(&g_player.position.coordinates, (EntityPosition *)&points.position);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading + data->gunHeading, (int)(short)heading);
    turn = (short)angleToPlayer;
    if ((int)turn + 8U > 16) {
        if (turn > 8) {
            data->gunHeading += 8;
        } else {
            data->gunHeading -= 8;
        }
    } else {
        data->gunHeading += turn;
    }
    data->gunAim = data->gunHeading;
}

/* 0x800F2160 */
void GemeinschaftGlydeCar_CalincaTundra_AimPart6AtPlayer(Actor *self)
{
    short turn;
    int angleToPlayer;
    uint32_t heading;
    struct {
        LongVector turretPosition;
        PaddedShortVector localPoint;
        PaddedShortVector turretPoint;
    } points;
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);

    points.localPoint.x = -192;
    points.localPoint.y = -184;
    points.localPoint.z = 176;
    TransformPointByModelPart(self, 6, &points.localPoint, &points.turretPoint);
    points.turretPosition.x = (int32_t)points.turretPoint.x * 0x10000;
    points.turretPosition.y = (int32_t)points.turretPoint.y * 0x10000;
    points.turretPosition.z = (int32_t)points.turretPoint.z * 0x10000;
    heading = GetHeadingTo(&g_cachedPlayerPosition, (EntityPosition *)&points.turretPosition);
    angleToPlayer = ShortestAngleDelta12((int)self->rotation.heading + data->turretHeading, (int)(short)heading);
    turn = (short)angleToPlayer;
    if ((int)turn + 8U > 16) {
        if (turn > 8) {
            data->turretHeading += 8;
        } else {
            data->turretHeading -= 8;
        }
    } else {
        data->turretHeading += turn;
    }
}

/* 0x800F2524 */
void GemeinschaftGlydeCar_CalincaTundra_TakeDamage(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    GemeinschaftGlydeCarData *data;
    GemeinschaftGlydeCarParts *parts;
    Model *smoke;
    uint8_t hitPart;
    int died = 0;
    GemeinschaftGlydeCarVoice *voice;
    short quarterLife, bodyLife;
    signed char i;

    data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    parts = data->parts;
    voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    if (voice->hurtCooldown != 0) {
        voice->hurtCooldown--;
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
    hitPart = 0;
    if (parts->hits[0].flags & HIT_FROM_PLAYER) {
        hitPart = 1;
    } else if (parts->hits[1].flags & HIT_FROM_PLAYER) {
        hitPart = 2;
    } else if (parts->hits[2].flags & HIT_FROM_PLAYER) {
        hitPart = 3;
    }
    if (hitPart != 0) {
        self->tint = 0;
        GetModelPartPosition(self, 7)->blend = 0x7fff;
        if (data->hitCooldown == 0) {
            if (hitPart == 1) {
                died = AddEntityLife(self, -(parts->hits[0].flags & HIT_DAMAGE));
            } else if (hitPart == 2) {
                died = AddEntityLife(self, -(parts->hits[1].flags & HIT_DAMAGE));
            } else {
                died = AddEntityLife(self, -(parts->hits[2].flags & HIT_DAMAGE));
            }
            data->hitCooldown = 4;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
                voice->hurtCooldown = 120;
                if ((NEXT_RANDOM2() & 1) == 0) {
                    PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
                }
            }
        }
        if (died != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_DESTROYED;
            parts->wreckFrames = 60;
            self->step = 3;
            self->phase = 0;
            parts->dialogueDelay = 150;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE) == 0) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE;
                parts->sideBurnFrames[0] = 45;
                parts->partLife[0] = -1;
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE) == 0) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE;
                parts->sideBurnFrames[1] = 45;
                parts->partLife[1] = -1;
            }
            if (data->beam != (Model *)-1) {
                data->beam->state = 2;
                QueueAudioCommand5();
                PlaySoundAt(SOUND_EXTENDING_BEAM_CUT_OFF, &data->beam->position.coordinates);
            }
            if (data->muzzleGlow != (Unit *)-1) {
                data->muzzleGlow->phase = 1;
            }
        } else {
            quarterLife = (short)self->maxLife / 4;
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_THREE_QUARTERS_LIFE) == 0) {
                if (self->life < quarterLife * 3) {
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_THREE_QUARTERS_LIFE;
                    smoke = CreateStageModel();
                    if (smoke != 0) {
                        smoke->flags = 1;
                        smoke->type = 3;
                        smoke->subtype = 0;
                        smoke->variant = 0x14;
                        smoke->statsRow = 7;
                        smoke->position.components.x.value = 0xee0000;
                        smoke->position.components.y.value = -0x2ae0000;
                        smoke->position.components.z.value = -WORLD_UNITS(133);
                        smoke->spawn.settings.spawnSetting = 0;
                        smoke->spawn.settings.spawnSetting2 = 0;
                        smoke->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                    }
                }
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE) == 0) {
                if (self->life < quarterLife * 2) {
                    data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_HALF_LIFE;
                    smoke = CreateStageModel();
                    if (smoke != 0) {
                        smoke->flags = 1;
                        smoke->type = 3;
                        smoke->subtype = 0;
                        smoke->variant = 0x14;
                        smoke->statsRow = 7;
                        smoke->position.components.x.value = 0x1d0000;
                        smoke->position.components.y.value = -0x2ae0000;
                        smoke->position.components.z.value = 0x1030000;
                        smoke->spawn.settings.spawnSetting = 0;
                        smoke->spawn.settings.spawnSetting2 = 0;
                        smoke->spawn.values.spawnValue2 = 0;
                        FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                    }
                }
            }
            if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_BELOW_QUARTER_LIFE) == 0 &&
                self->life < quarterLife) {
                data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_BELOW_QUARTER_LIFE;
                smoke = CreateStageModel();
                if (smoke != 0) {
                    smoke->flags = 1;
                    smoke->type = 3;
                    smoke->subtype = 0;
                    smoke->variant = 0x14;
                    smoke->statsRow = 7;
                    smoke->position.components.x.value = 0x1d0000;
                    smoke->position.components.y.value = -0x2ae0000;
                    smoke->position.components.z.value = 0;
                    smoke->spawn.settings.spawnSetting = 0;
                    smoke->spawn.settings.spawnSetting2 = 0;
                    smoke->spawn.values.spawnValue2 = 0;
                    FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
                }
            }
        }
    }
    if (parts->hits[1].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[0];
        if (AddEntityLife(self, -(parts->hits[1].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART1_GUN_GONE;
            parts->sideBurnFrames[0] = 45;
            PlaySoundPanned(SOUND_GLYDE_CAR_GUN_DESTROYED, 0, 0);
            voice->partLossFlags = 3;
        }
        parts->partLife[0] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 1)->blend = 0x7fff;
    }
    if (parts->hits[2].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[1];
        if (AddEntityLife(self, -(parts->hits[2].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_PART3_GUN_GONE;
            parts->sideBurnFrames[1] = 45;
            PlaySoundPanned(SOUND_GLYDE_CAR_GUN_DESTROYED, 0, 0);
            voice->partLossFlags = 3;
        }
        parts->partLife[1] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 3)->blend = 0x7fff;
    }
    if (parts->hits[3].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[2];
        if (AddEntityLife(self, -(parts->hits[3].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[0] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = 0xc00000;
                smoke->position.components.y.value = -0xb80000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE;
        }
        parts->partLife[2] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[4].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[3];
        if (AddEntityLife(self, -(parts->hits[4].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[1] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = 0;
                smoke->position.components.y.value = -0xb80000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE;
        }
        parts->partLife[3] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[5].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[4];
        if (AddEntityLife(self, -(parts->hits[5].flags & HIT_DAMAGE)) != 0) {
            smoke = CreateStageModel();
            if (smoke != 0) {
                parts->smoke[2] = smoke;
                smoke->flags = 1;
                smoke->type = 3;
                smoke->subtype = 0;
                smoke->variant = 0x14;
                smoke->statsRow = 6;
                smoke->position.components.x.value = -0xc00000;
                smoke->position.components.y.value = -0xc00000;
                smoke->position.components.z.value = 0xf00000;
                smoke->spawn.settings.spawnSetting = 0;
                smoke->spawn.settings.spawnSetting2 = 0;
                smoke->spawn.values.spawnValue2 = 0;
                FLYING_SMOKE_DATA(smoke)->owner = (EntityBody *)self;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE;
        }
        parts->partLife[4] = self->life;
        self->life = bodyLife;
        if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_ACTIVE) == 0 && voice->hurtCooldown == 0) {
            voice->hurtCooldown = 120;
            if ((NEXT_RANDOM2() & 1) == 0) {
                PlaySoundPanned(g_glydeCarHurtVoices[NEXT_RANDOM2() & 7], 0, 0);
            }
        }
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
    }
    if (parts->hits[6].flags & HIT_FROM_PLAYER) {
        bodyLife = self->life;
        self->life = parts->partLife[5];
        if (AddEntityLife(self, -(parts->hits[6].flags & HIT_DAMAGE)) != 0) {
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING | GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE |
                                       GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE |
                                       GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE;
            data->coreEffectTimer = 90;
            for (i = 2; i < 5; i++) {
                parts->partLife[i] = -1;
            }
        }
        parts->partLife[5] = self->life;
        self->life = bodyLife;
        self->tint = 0;
        GetModelPartPosition(self, 6)->blend = 0x7fff;
        return;
    }
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE) != 0) {
        return;
    }
    if ((data->statusData.status &
         (GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE)) ==
        (GEMEINSCHAFT_GLYDE_CAR_GUN_0_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_1_GONE | GEMEINSCHAFT_GLYDE_CAR_GUN_2_GONE)) {
        data->coreEffectTimer = 90;
        data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CORE_SMOKING | GEMEINSCHAFT_GLYDE_CAR_GUNS_GONE;
    }
}

/* 0x800F30C4 */
void GemeinschaftGlydeCar_CalincaTundra_ChargeAndSweepBeam(Actor *self)
{
    GemeinschaftGlydeCarParts *parts;
    GemeinschaftGlydeCarData *data;
    Unit *glow;
    short heading;
    struct {
        short localMuzzle[4];
        short muzzle[4];
    } points;
    data = (GemeinschaftGlydeCarData *)&self->data;
    parts = data->parts;
    switch (self->subPhase) {
        case 0:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
            }
            heading = self->rotation.heading;
            self->rotation.heading += data->gunHeading;
            data->gunAim = data->gunHeading;
            if ((signed char)IsInFacingArc((struct EntityBody *)self, &g_player.position.coordinates, 256)) {
                self->subPhase++;
                parts->gunSwing = 0;
                parts->gunSwingSpeed = 0;
                glow = CreateStageUnit();
                if (glow != 0) {
                    glow->spawnFlags |= SPAWN_LATE_UPDATE;
                    glow->flags = 1;
                    glow->type = 0x1b;
                    glow->variant = 1;
                    glow->subtype = 0;
                    glow->statsRow = 0;
                    glow->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                    points.localMuzzle[0] = 256;
                    points.localMuzzle[1] = 0;
                    points.localMuzzle[2] = 0;
                    TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
                    glow->position.x = points.muzzle[0];
                    glow->position.y = points.muzzle[1];
                    glow->position.z = points.muzzle[2];
                    *(signed char *)&glow->spawn.settings.spawnSetting = 0xa0;
                    glow->spawn.settings.spawnSetting3 = 2;
                    data->muzzleGlow = glow;
                    *(signed char *)&self->spawn.settings.spawnSetting4 = 150;
                    if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                        PlaySoundAtShortPosition(SOUND_GLYDE_CAR_CANNON_CHARGE, &glow->position.x);
                    }
                }
            }
            self->rotation.heading = heading;
            break;
        case 1:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                    GemeinschaftGlydeCar_SpawnBeam(self);
                    self->subPhase++;
                    self->spawn.settings.spawnSetting4 = 90;
                } else {
                    self->spawn.settings.spawnSetting4--;
                }
            }
            data->gunAim = data->gunHeading;
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            break;
        case 2:
            if (*(signed char *)&self->spawn.settings.spawnSetting4 == 0) {
                self->subPhase++;
                break;
            }
            data->beam->rotation.heading = self->rotation.heading + data->gunHeading;
            data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            self->spawn.settings.spawnSetting4--;
            break;
        case 3:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwing < 32) {
                    if (parts->gunSwingSpeed < 6144) {
                        parts->gunSwingSpeed += 896;
                    } else {
                        parts->gunSwingSpeed = 6144;
                    }
                    parts->gunSwing += parts->gunSwingSpeed >> 8;
                } else {
                    self->subPhase++;
                    NEXT_RANDOM2();
                    g_glydeCarVoiceRoll = g_randomSeed;
                    if ((g_glydeCarVoiceRoll & 3) == 0) {
                        PlaySoundPanned(g_glydeCarSweepVoices[(g_glydeCarVoiceRoll >> 2) & 3], 0, 0);
                    }
                }
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 4:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwingSpeed > 0) {
                    parts->gunSwingSpeed -= 192;
                } else {
                    self->subPhase++;
                    parts->gunSwingSpeed = 0;
                }
                parts->gunSwing += parts->gunSwingSpeed >> 8;
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING)) {
                parts->burstCount = 0;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 5:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwing > -32) {
                    if (parts->gunSwingSpeed < 6144) {
                        parts->gunSwingSpeed += 896;
                    } else {
                        parts->gunSwingSpeed = 6144;
                    }
                    parts->gunSwing -= parts->gunSwingSpeed >> 8;
                } else {
                    self->subPhase++;
                    self->spawn.settings.spawnSetting4 = 20;
                    NEXT_RANDOM2();
                    g_glydeCarVoiceRoll = g_randomSeed;
                    if ((g_glydeCarVoiceRoll & 3) == 0) {
                        PlaySoundPanned(g_glydeCarSweepVoices[(g_glydeCarVoiceRoll >> 2) & 3], 0, 0);
                    }
                }
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            data->statusData.status &= ~GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
        case 6:
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED)) {
                if (parts->gunSwingSpeed > 0) {
                    parts->gunSwingSpeed -= 192;
                } else {
                    self->subPhase = 3;
                    parts->gunSwingSpeed = 0;
                }
                parts->gunSwing -= parts->gunSwingSpeed >> 8;
                GemeinschaftGlydeCar_CalincaTundra_AimPart5AtPlayer(self);
                data->beam->rotation.heading = self->rotation.heading + data->gunHeading + parts->gunSwing;
                data->gunAim = data->beam->rotation.heading - self->rotation.heading;
            }
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->muzzleGlow->position.x = points.muzzle[0];
            data->muzzleGlow->position.y = points.muzzle[1];
            data->muzzleGlow->position.z = points.muzzle[2];
            points.localMuzzle[0] = 256;
            points.localMuzzle[1] = 0;
            points.localMuzzle[2] = 0;
            TransformPointByModelPart(self, 5, points.localMuzzle, points.muzzle);
            data->beam->position.components.x.value = points.muzzle[0] << 16;
            data->beam->position.components.y.value = points.muzzle[1] << 16;
            data->beam->position.components.z.value = points.muzzle[2] << 16;
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_DESTROYED) && data->beam->state != 2) {
                PlaySoundAt(SOUND_EXTENDING_BEAM, &data->beam->position.coordinates);
            }
            if (!(data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING)) {
                parts->burstCount = 0;
            }
            data->statusData.status |= GEMEINSCHAFT_GLYDE_CAR_CANNON_FIRING;
            break;
    }
}

/* 0x800F1C2C */
void GemeinschaftGlydeCar_CalincaTundra_LobShot(Actor *self, signed char gun)
{
    struct {
        union {
            LongVector vector;
            EntityPosition coordinates;
        } target;
        short localMuzzle[4];
        short muzzle[4];
    } points;
    EntityStats *stats;
    SceneObject *shell;
    Unit *flash;
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    stats = g_entityStats[self->type];
    if ((data->statusData.status & (1 << (gun + 2))) == 0) {
        shell = CreateStageObject();
        if (shell != 0) {
            shell->flags = 1;
            shell->type = 0x24;
            shell->variant = 0;
            shell->spawnFlags |= 2;
            if (gun == 0) {
                points.localMuzzle[0] = 192;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            } else if (gun == 1) {
                points.localMuzzle[0] = 0;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            } else {
                points.localMuzzle[0] = -192;
                points.localMuzzle[1] = -184;
                points.localMuzzle[2] = 176;
                TransformPointByModelPart(self, 6, points.localMuzzle, points.muzzle);
            }
            shell->position.components.x.parts.units = points.muzzle[0];
            shell->position.components.y.parts.units = points.muzzle[1];
            shell->position.components.z.parts.units = points.muzzle[2];
            points.target.coordinates = g_playerEntity.position.coordinates;
            points.target.coordinates.x.parts.units += (NEXT_RANDOM2() & 0x7f) + (uint16_t)-63;
            points.target.coordinates.z.parts.units += (NEXT_RANDOM2() & 0x7f) + (uint16_t)-63;
            shell->rotation.pitch = 0;
            shell->rotation.heading = self->rotation.heading + data->turretHeading;
            shell->rotation.roll = 0;
            shell->velocity.x = 0;
            shell->velocity.y = CalcArcSpeedY(&shell->position.coordinates, &points.target.coordinates, 1664, 16, -1);
            shell->velocity.z = -1664;
            shell->acceleration.y = 16;
            shell->spawn.settings.spawnSetting = stats->contactDamage;
            shell->spawn.settings.spawnSetting2 = 0;
            PlaySoundAt(SOUND_GEMEINSCHAFT_GLYDE_CAR_LOB_SHOT, &shell->position.coordinates);
        }
        flash = CreateCommonUnit();
        if (flash != 0) {
            flash->flags = 3;
            flash->type = 0;
            flash->variant = 3;
            flash->spawnFlags |= 2;
            flash->position.x = shell->position.components.x.parts.units;
            flash->position.y = shell->position.components.y.parts.units;
            flash->position.z = shell->position.components.z.parts.units;
            flash->spawn.values.spawnValue = 192;
        }
    }
}

/* 0x800F16D8 */
void GemeinschaftGlydeCar_CalincaTundra_RunStep(Actor *self)
{
    GemeinschaftGlydeCarData *data = GEMEINSCHAFT_GLYDE_CAR_DATA(self);
    g_gemeinschaftGlydeCarCalincaTundraSteps[self->step](self);
    if ((data->statusData.status & GEMEINSCHAFT_GLYDE_CAR_RAISE_AREA_SIGNAL) != 0) {
        RaiseAreaSignal(data->areaSignal, 1);
    }
}

/* 0x800F13EC */
void GemeinschaftGlydeCar_CalincaTundra_Init(Actor *self)
{
    GemeinschaftGlydeCarData *data = (GemeinschaftGlydeCarData *)&self->data;
    GemeinschaftGlydeCarVoice *voice = GEMEINSCHAFT_GLYDE_CAR_VOICE(self);
    GemeinschaftGlydeCarParts *partGroup;
    EntityStats *stats;
    int signal;
    signed char i;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    g_glydeCarUnusedValueA = 0;
    g_glydeCarUnusedValueB = 0;
    g_glydeCarDebugCounter = 0;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    *(uint32_t *)&self->velocity = 0;
    self->extraCollisionShapeCount = 2;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    ReserveModelPartGroups(self, 1);
    partGroup = GetModelPartGroup(self, 2);
    data->parts = partGroup;
    for (i = 0; i < 8; i++) {
        partGroup->hits[i].flags = 0;
    }
    stats = EntityStatsOf(self->type);
    self->maxLife = stats->life << 6;
    for (i = 0; i < 8; i++) {
        partGroup->partLife[i] = (uint16_t) * ((uint8_t *)EntityStatsOf(self->type) + i + 8) << 4;
    }
    self->life = self->maxLife;
    ShowTopLifeGauge((struct EntityBody *)self, 0, 6, 0x2222aa);
    signal = FindAreaSignalForEntity(self, 0);
    data->areaSignal = signal;
    data->statusData.status = 1;
    RaiseAreaSignal(data->areaSignal, 1);
    data->turretHeading = ANGLE_180;
    data->gunHeading = ANGLE_270;
    data->gunAim = ANGLE_270;
    data->gunHeadings[0] = ANGLE_180;
    data->gunHeadings[1] = ANGLE_180;
    data->leftGunPitch = 0;
    data->rightGunPitch = 0;
    partGroup->burstTimer = 0;
    partGroup->burstCount = 0;
    data->hitCooldown = 0;
    data->beam = (Model *)-1;
    data->muzzleGlow = (Unit *)-1;
    voice->hurtCooldown = 0;
    voice->partLossFlags = 0;
    voice->dialogueFlags = 0;
    for (i = 0; i < 5; i++) {
        partGroup->smoke[i] = (Model *)-1;
    }
    for (i = 0; i < 7; i++) {
        partGroup->hitOwners[i] = CreateSmallEntity();
        partGroup->hitOwners[i]->flags = 1;
        partGroup->hitOwners[i]->type = 0;
        partGroup->hitOwners[i]->spawnFlags |= 4;
        partGroup->hitOwners[i]->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
        partGroup->hitOwners[i]->spawn.owner = (EntityBody *)self;
    }
}

/* 0x800EADBC */
void UpdateGemeinschaftGlydeCar_TrainScenes(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_gemeinschaftGlydeCarTrainScenesStates[self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              data->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800EAED0 */
void GemeinschaftGlydeCar_TrainScenes_Init(Actor *self, void *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->animation = 0;
    self->airborne = 0;
    self->collisionShape = &g_gemeinschaftGlydeCarTrainScenesCollisionShape;
    self->previousAnimation = 0xff;
    ENTITY_START_STATE(self, 1);
    GemeinschaftGlydeCar_TrainScenes_RunAction(self, data, scene);
}

/* 0x800EAF64 */
void GemeinschaftGlydeCar_TrainScenes_RunAction(Actor *self, void *data, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_gemeinschaftGlydeCarTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_gemeinschaftGlydeCarTrainScenesActions[scene->actorTimeData.actor.actorCue](self, data, scene);
    }
}
