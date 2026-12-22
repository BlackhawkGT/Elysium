#include "actor_animation_status.h"
#include "angles.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "nino_defense_gun_calls.h"
#include "nino_defense_gun_states.h"
#include "nino_defense_gun_targeting.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "small_actors.h"
#include "sound_names.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EDA94 */
Model *NinoDefenseGun_SpawnSmoke(Actor *self, uint16_t *spot)
{
    Model *smoke;
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->spawnFlags |= 2;
        smoke->flags = 1;
        smoke->type = 0x26;
        smoke->subtype = 0;
        smoke->variant = 0;
        smoke->spawn.settings.spawnSetting = self->index;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->position.components.x.parts.units = 0;
        smoke->spawn.settings.spawnSetting3 = 0x33;
        smoke->position.components.y.parts.units = -200;
        smoke->position.components.z.parts.units = *spot;
        smoke->rotation.heading = spot[1];
    }
    return smoke;
}

/* 0x800ECA94 */
void NinoDefenseGun_Init(Actor *self)
{
    NinoDefenseGunData *data = (NinoDefenseGunData *)&self->data;
    EntityStats *stats;
    int result;
    int entityFloorHeight;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_ninoDefenseGunCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = entityFloorHeight;
    ZeroWordRange(data, &self->data.words[7]);
    self->moveHeading = 0;
    self->headTurnData.aimPitch = 0;
    result = FindAreaSignalForEntity(self, 0);
    data->areaSignal = result;
    result = NinoDefenseGun_PickLiveTarget(self);
    data->foundEntity = result;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC7F8 */
void UpdateNinoDefenseGun(Actor *self)
{
    NinoDefenseGunData *data;
    EntityStats *stats;
    SceneObject *shot;
    PartPosition point;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    data = (NinoDefenseGunData *)&self->data;
    self->wasOnEntity = self->onEntity;
    data->smokeIndex = self->spawn.settings.spawnSetting4;
    self->tint = ENTITY_TINT_NORMAL;
    (*g_ninoDefenseGunStates[self->state])(self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
            WriteOriginalStackAfterPoseDecode(0x1F800378, self, ORIGINAL_GAME_LOOP_S2); /* original stack */
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        *(volatile uint16_t *)&g_poseParts[1].pitch += self->headTurnData.aimPitch;
        g_poseParts[3].pitch = *(volatile uint16_t *)&g_poseParts[3].pitch + self->moveHeading;
        SetOriginalStackRootTransformCaller(0x1F8003B8, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
        UpdateAnimationRootTransform(self);
        stats = g_entityStats[self->type];
        if (data->hitCooldown != 0) {
            data->hitCooldown--;
        }
        if ((data->flags & 1) != 0) {
            GetPointAlongModelPart(self, 3, 168, &point);
            WriteOriginalStackAfterPartPoint(0x1F800378, self, 3); /* original stack */
            shot = CreateStageObject();
            if (shot != 0) {
                shot->flags = 1;
                shot->type = 0x11;
                shot->variant = 0xd;
                shot->spawnFlags |= 2;
                shot->position.components.x.parts.units = point.x;
                shot->position.components.y.parts.units = point.y;
                shot->position.components.z.parts.units = point.z;
                shot->rotation.pitch = self->moveHeading;
                shot->rotation.heading = self->rotation.heading;
                shot->rotation.roll = 0;
                shot->spawn.values.spawnValue = 40;
                shot->spawn.values.spawnValue2 = stats->contactDamage;
            }
            data->flags &= ~1;
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        point = *GetModelPartPosition(self, 0);
        point.y -= 80;
        AddHitSphere(&point.x, &data->hit,
                     (self->index << 24) | (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0x28)),
                     HIT_NO_DANGER_WARNING | HIT_BODY);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800EDB2C */
void NinoDefenseGun_TurnAimToward(void *self, int targetAngle, int maxStep)
{
    Actor *gun = self;
    int angleDelta;
    angleDelta = ShortestAngleDelta12(gun->headTurnData.counter, targetAngle);
    if ((uint32_t)(angleDelta + maxStep) <= (uint32_t)(maxStep * 2)) {
        gun->headTurnData.counter = gun->headTurnData.counter + (short)angleDelta;
        return;
    }
    {
        int current = gun->headTurnData.counter;
        if (angleDelta <= 0) {
            current -= maxStep;
        } else {
            current += maxStep;
        }
        gun->headTurnData.counter = current;
    }
}

/* 0x800ECB70 */
void NinoDefenseGun_RunStep(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    int damageResult;
    damageResult = NinoDefenseGun_TakeDamage(self);
    ORIGINAL_STACK_PAIR(0x1F800370, OriginalActorAddress(self), ORIGINAL_GAME_LOOP_S2); /* original stack */
    switch (damageResult) {
        case 0:
            break;
        case 1:
            if ((NINO_DEFENSE_GUN_DATA(self)->flags & 2) == 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            ENTITY_START_STATE(self, 2);
            NinoDefenseGun_ExplodeAndReleaseCrewman(self);
            break;
    }
    g_ninoDefenseGunSteps[self->step](self);
    if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
        if (--data->soundTimer == 0) {
            PlaySoundAt(SOUND_NINO_DEFENSE_GUN_DAMAGED, &self->position.coordinates);
            data->soundTimer = 27;
            return;
        }
    } else {
        data->soundTimer = 1;
    }
}

/* 0x800ED1BC */
void NinoDefenseGun_ShakeFromHit(Actor *self)
{
    uint8_t timer;
    NinoDefenseGunData *data = (NinoDefenseGunData *)&self->data;
    if (self->phase == 0) {
        data->flags = 2;
        self->animation = 0;
        data->timer = 60;
        ENTITY_START_PHASE(self, 1);
    }
    NinoDefenseGun_TurnAimToward(self, 384, 128);
    self->rotation.pitch ^= 2;
    timer = data->timer - 1;
    data->timer = timer;
    if (timer == 0) {
        self->rotation.pitch = 0;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x80104AF0 */
CollisionShape g_ninoDefenseGunCollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x80104AFC */
ActorFunc g_ninoDefenseGunStates[] = {
    NinoDefenseGun_Init,
    NinoDefenseGun_RunStep,
    NinoDefenseGun_ExplodeAndReleaseCrewman,
};

/* 0x800ED518 */
int CollectLiveEntitiesOfType(Actor *self, uint8_t *handles)
{
    int count;
    uint32_t liveMask;
    Actor *actor;
    Model *model;
    count = 0;
    switch ((signed char)self->spawn.settings.spawnSetting) {
        case 0x20:
            liveMask = g_actorLiveMask;
            actor = g_actors;
            if (liveMask == 0) {
                break;
            }
            while (liveMask != 0) {
                if ((int32_t)liveMask < 0 && actor->type == (signed char)self->spawn.settings.spawnSetting2) {
                    handles[count] = actor->index;
                    count++;
                    if (count == 8) {
                        return 8;
                    }
                }
                actor++;
                liveMask <<= 1;
            }
            return count;
        case 0x60:
            liveMask = g_modelLiveMask;
            model = g_models;
            if (liveMask != 0) {
                do {
                    if ((int32_t)liveMask < 0 && model->type == (signed char)self->spawn.settings.spawnSetting2) {
                        handles[count] = model->index;
                        count++;
                        if (count == 8) {
                            return 8;
                        }
                    }
                    model++;
                    liveMask <<= 1;
                } while (liveMask != 0);
            }
            liveMask = g_modelLiveMaskHigh;
            model = &g_models[32];
            if (liveMask == 0) {
                break;
            }
            while (liveMask != 0) {
                if ((int32_t)liveMask < 0 && model->type == (signed char)self->spawn.settings.spawnSetting2) {
                    handles[count] = model->index;
                    count++;
                    if (count == 8) {
                        return 8;
                    }
                }
                model++;
                liveMask <<= 1;
            }
            break;
    }
    return count;
}

/* 0x800ED48C */
int NinoDefenseGun_PickLiveTarget(Actor *self)
{
    int index;
    uint16_t random;
    uint32_t liveCount;
    uint8_t liveEntities[8];
    liveCount = CollectLiveEntitiesOfType(self, liveEntities);
    if (liveCount == 0) {
        return liveCount;
    }
    index = (signed char)self->spawn.settings.spawnSetting3;
    if (liveCount < (uint32_t)index) {
        random = NEXT_RANDOM2();
        return liveEntities[random % liveCount];
    }
    return liveEntities[index];
}

/* 0x800ED65C */
int NinoDefenseGun_FindNearbyFacingEntity(Actor *self, uint32_t range, uint32_t angleRange)
{
    uint32_t count;
    uint8_t list[8];
    uint32_t i;
    EntityBody *entity;
    uint16_t random;
    int angle;
    count = CollectLiveEntitiesOfType(self, list);
    if (count == 0) {
        return count;
    }
    i = count;
    while (i-- > 0) {
        entity = GetEntityByHandle(list[i]);
        if ((uint32_t)GetDistance3D(&self->position.coordinates, &entity->position.coordinates) < range) {
            angle = GetHeadingTo(&entity->position.coordinates, &self->position.coordinates);
            angle = ShortestAngleDelta12(entity->rotation.heading, angle);
            if ((uint32_t)(angle + angleRange) < (uint32_t)(angleRange * 2)) {
                return list[i];
            }
        }
    }
    random = NEXT_RANDOM2();
    return list[random % count];
}

/* 0x800ED7A0 */
int NinoDefenseGun_TakeDamage(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    EntityStats *stats;
    uint32_t hits;
    int result;
    int lifeBefore;
    int halfLife;
    uint32_t smokeHandle;
    Model *smoke;
    uint32_t damage;
    uint32_t strongHit;
    int sound;
    result = 0;
    stats = g_entityStats[self->type];
    hits = data->hit.flags;
    lifeBefore = self->life;
    halfLife = (int16_t)self->maxLife >> 1;
    if (data->hitCooldown != 0) {
        return 0;
    }
    if ((hits & HIT_WATER) != 0 && (signed char)self->spawn.settings.spawnSetting4 != 0) {
        data->healCounter += 4;
        AddEntityLife(self, data->healCounter >> 6);
        if (self->life > halfLife) {
            self->life = halfLife + 1;
        }
        if (lifeBefore >= halfLife >> 1) {
            self->spawn.settings.spawnSetting4 = 1;
        }
        if (lifeBefore >= halfLife) {
            self->spawn.settings.spawnSetting4 = 0;
        }
        if (data->smokeIndex != (signed char)self->spawn.settings.spawnSetting4) {
            smokeHandle = *(data->trackTimerData.smokeModelIds + data->smokeIndex);
            if (smokeHandle != 0) {
                smoke = &g_models[smokeHandle - MODEL_FIRST_INDEX];
                if ((smoke->flags & ENTITY_ACTIVE) != 0 && smoke->type == 0x26 &&
                    (signed char)smoke->spawn.settings.spawnSetting == self->index) {
                    smoke->spawn.settings.spawnSetting2 = 1;
                    *(data->trackTimerData.smokeModelIds + data->smokeIndex) = 0;
                }
            }
        }
    }
    damage = hits & HIT_DAMAGE;
    if (damage != 0 && (hits & (HIT_ATTACK | HIT_FROM_PLAYER | HIT_BODY)) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        strongHit = hits & HIT_HEAVY;
        data->hitCooldown = 10;
        sound = SOUND_ENEMY_HIT;
        if (strongHit != 0) {
            sound = SOUND_ENEMY_HIT_HARD;
            result = 1;
        }
        PlaySoundAt(sound, &self->position.coordinates);
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
        }
        if ((hits & HIT_FROM_PLAYER) != 0) {
            if (strongHit == 0) {
                AdjustReputation(-stats->stunDamage);
            } else {
                AdjustReputation(-stats->hitRadiusData.hitReputationCost);
            }
        }
        if (lifeBefore < halfLife) {
            self->spawn.settings.spawnSetting4 = 1;
        }
        if (lifeBefore < halfLife >> 1) {
            self->spawn.settings.spawnSetting4 = 2;
        }
        if (data->smokeIndex != (signed char)self->spawn.settings.spawnSetting4) {
            result = 1;
            smoke = NinoDefenseGun_SpawnSmoke(
                self, (uint16_t *)g_ninoDefenseGunFiringData
                          .smokeSpots[(signed char)self->spawn.settings.spawnSetting4 - 1][NEXT_RANDOM2() & 1]);
            if (smoke != 0) {
                *(data->trackTimerData.smokeModelIds + (signed char)self->spawn.settings.spawnSetting4) = smoke->index;
            } else {
                *(data->trackTimerData.smokeModelIds + (signed char)self->spawn.settings.spawnSetting4) = 0;
            }
            PlaySoundAt(SOUND_NINO_DEFENSE_GUN_HIT, &self->position.coordinates);
        }
    }
    return result;
}

/* 0x800ED258 */
void NinoDefenseGun_ExplodeAndReleaseCrewman(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    int explodeTimer;
    Actor *spawnedActor;
    Model *spawnedModel;
    Unit *spawnedUnit;
    int i;
    int again;
    if (self->phase == 0) {
        data->timer = 45;
        i = 1;
        do {
            spawnedModel = CreateCommonModel();
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                spawnedModel->type = 8;
                spawnedModel->variant = 0;
                spawnedModel->spawnFlags |= 2;
                spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
                spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
                spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
                spawnedModel->spawn.values.spawnValue = 128;
                spawnedModel->spawn.values.spawnValue2 = 45;
            }
            again = i;
            i--;
        } while (again != 0);
        ENTITY_START_PHASE(self, 1);
    }
    NinoDefenseGun_TurnAimToward(self, 384, 128);
    explodeTimer = (uint8_t)data->timer - 1;
    data->timer = explodeTimer;
    if ((uint8_t)explodeTimer == 0) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 7;
            spawnedModel->variant = 0;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->position.components.x.parts.units = self->position.components.x.parts.units;
            spawnedModel->position.components.y.parts.units = self->position.components.y.parts.units - 96;
            spawnedModel->position.components.z.parts.units = self->position.components.z.parts.units;
            spawnedModel->spawn.values.spawnValue = 192;
            spawnedModel->spawn.values.spawnValue2 = 0;
        }
        spawnedUnit = CreateCommonUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 3;
            spawnedUnit->variant = 0x11;
            spawnedUnit->position.x = self->position.components.x.parts.units;
            spawnedUnit->position.y = self->position.components.y.parts.units - 48;
            spawnedUnit->position.z = self->position.components.z.parts.units;
            spawnedUnit->spawn.values.spawnValue = 0;
        }
        ClearCollisionLinksForOwner(self);
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->type = 0x32;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0;
            spawnedActor->position.components.x.parts.units = self->position.components.x.parts.units;
            spawnedActor->position.components.y.parts.units = self->position.components.y.parts.units - 80;
            spawnedActor->position.components.z.parts.units = self->position.components.z.parts.units;
            spawnedActor->rotation.heading = self->rotation.heading;
        }
        PlaySoundAt(SOUND_NINO_DEFENSE_GUN_DESTROYED, &self->position.coordinates);
        AdjustReputation(-1500);
        RemoveActor(self);
    }
}

/* 0x800ED0B0 */
void NinoDefenseGun_PickNewTarget(Actor *self)
{
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    uint32_t areaSignal;
    data->flags = 0;
    areaSignal = ReadAreaSignal(data->areaSignal, 0);
    if ((areaSignal & 1) == 0) {
        RaiseAreaSignal(data->areaSignal, 1);
        data->foundEntity = NinoDefenseGun_FindNearbyFacingEntity(self, 4320, 1024);
        data->trackTimerData.tracking.trackTimer = 150;
        if (data->foundEntity != 0) {
            self->step = 0;
        } else {
            self->step = 2;
        }
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ED13C */
void NinoDefenseGun_CenterAimAndWait(Actor *self)
{
    char timer;
    NinoDefenseGunData *data = NINO_DEFENSE_GUN_DATA(self);
    if (self->phase == 0) {
        data->timer = 90;
        data->flags = 0;
        ENTITY_START_PHASE(self, 1);
    }
    NinoDefenseGun_TurnAimToward(self, 0, 128);
    timer = data->timer - 1;
    data->timer = timer;
    if (timer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800ECC58 */
void NinoDefenseGun_TrackAndFireAtTarget(Actor *self)
{
    EntityBody *target;
    EntityPosition *position;
    NinoDefenseGunData *data;
    int d;
    unsigned leadShift;
    unsigned targetPool;
    EntityPosition aimPoint;
    data = NINO_DEFENSE_GUN_DATA(self);
    if (self->phase == 0) {
        data->flags = 0;
        NEXT_RANDOM2();
        data->leadShift =
            g_ninoDefenseGunLeadShifts[(g_randomSeed & 7) + (signed char)self->spawn.settings.spawnSetting4 * 8];
        ENTITY_START_PHASE(self, 1);
    }
    if (data->foundEntity != 0) {
        target = GetEntityByHandle(data->foundEntity);
        targetPool = GetEntityPool(data->foundEntity);
        if ((target->flags & ENTITY_ACTIVE) == 0 || (signed char)self->spawn.settings.spawnSetting != targetPool ||
            target->type != (signed char)self->spawn.settings.spawnSetting2) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        d = GetDistance3D(&self->position.coordinates, &target->position.coordinates);
        if (data->trackTimerData.tracking.trackTimer != 0) {
            data->trackTimerData.tracking.trackTimer--;
        } else if (d > 5760) {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        }
        leadShift = data->leadShift;
        aimPoint.x.value = target->position.components.x.value - target->previousPosition.x.value;
        aimPoint.y.value = target->position.components.y.value - target->previousPosition.y.value;
        aimPoint.z.value = target->position.components.z.value - target->previousPosition.z.value;
        aimPoint.x.value = target->position.components.x.value + (aimPoint.x.value << leadShift);
        aimPoint.y.value = target->position.components.y.value;
        aimPoint.z.value = target->position.components.z.value + (aimPoint.z.value << leadShift);
        position = &self->position.coordinates;
        ORIGINAL_STACK_PAIR(0x1F800370, (uint32_t)aimPoint.x.value, (uint32_t)aimPoint.z.value); /* original stack */
        d = GetHeadingTo(&aimPoint, position);
        TurnEntityToward((EntityBody *)self, d, 48);
        d = ShortestAngleDelta12(self->moveHeading, GetPitchTo(position, &target->position.coordinates) + ANGLE_180);
        if ((unsigned)(d + 64) < 128) {
            self->moveHeading += d;
        } else {
            self->moveHeading += d > 0 ? 64 : -64;
        }
        if (self->moveHeading > 0) {
            self->moveHeading = 0;
        }
        if (self->moveHeading < -ANGLE_45) {
            self->moveHeading = -ANGLE_45;
        }
        switch (self->subPhase) {
            case 0:
                self->animation = 0;
                self->subPhase = 1;
            case 1:
                d = GetDistance3D(&self->position.coordinates, &target->position.coordinates);
                if ((uint8_t)data->timer == 0 && d < 2880 && (ReadAreaSignal(data->areaSignal, 0) & 2) == 0) {
                    self->subPhase = 2;
                    RaiseAreaSignal(data->areaSignal, 2);
                }
                break;
            case 2:
                NEXT_RANDOM2();
                data->fireTimer = g_ninoDefenseGunFireTimes[(g_randomSeed & 0xf) +
                                                            (signed char)self->spawn.settings.spawnSetting4 * 16];
                self->animation = 1;
                data->flags = 1;
                self->subPhase = 3;
                RaiseAreaSignal(data->areaSignal, 2);
                break;
            case 3:
                RaiseAreaSignal(data->areaSignal, 2);
                if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                    data->flags = 1;
                }
                if (--data->fireTimer == 0) {
                    NEXT_RANDOM2();
                    data->leadShift = g_ninoDefenseGunLeadShifts[(g_randomSeed & 7) +
                                                                 (signed char)self->spawn.settings.spawnSetting4 * 8];
                    NEXT_RANDOM2();
                    data->timer =
                        g_ninoDefenseGunFiringData
                            .cooldowns[(g_randomSeed & 0xf) + (signed char)self->spawn.settings.spawnSetting4 * 16];
                    self->subPhase = 0;
                }
                break;
        }
        if ((uint8_t)data->timer != 0) {
            data->timer--;
        }
    } else {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
        return;
    }
    NinoDefenseGun_TurnAimToward(self, self->moveHeading >> 1, 32);
}
