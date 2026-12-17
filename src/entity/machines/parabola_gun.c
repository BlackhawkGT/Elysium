#include "actor_animation_status.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

#include "machine_state_steps.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "reaverbots_small.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_variant_dispatch.h"

/* 0x800ED644 */
void ParabolaGun_Flinch(Actor *self)
{
    if (self->phase == 0) {
        self->animation = 3;
        ENTITY_START_PHASE(self, 1);
        self->spawn.settings.spawnSetting = 0;
        return;
    }
    if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
        self->animation = 0;
        self->step = 0;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EDCC4 */
void ParabolaGun_Variant1_AnimateOnCue(Actor *self)
{
    if (g_eventSceneCueTime == 320) {
        self->animation = 2;
    }
}

/* 0x800EDCE4 */
void ParabolaGun_Variant1_RiseIntoPlace(Actor *self)
{
    Model *model;
    ParabolaGunVariant1Data *data = (ParabolaGunVariant1Data *)&self->data;
    switch (self->step) {
        case 0:
            self->position.components.y.value -= 0x40000;
            if (self->position.components.y.value < -0xd600000) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 512, 32);
                data->blinkCount = 15;
                self->step = 1;
            }
            break;
        case 1:
            if ((data->blinkCount & 1) != 0) {
                self->position.components.y.parts.units = (data->blinkCount >> 2) - 3424;
            } else {
                self->position.components.y.parts.units = -3424;
            }
            if (--data->blinkCount == 0) {
                self->position.components.y.parts.units = -3424;
                self->step = 2;
            }
            break;
    }
    model = data->linkedModel;
    if (model != 0) {
        model->position.components.x.value = self->position.components.x.value + WORLD_UNITS(128);
        model->position.components.z.value = self->position.components.z.value;
        model->position.components.y.parts.units = self->position.components.y.parts.units + 1;
    }
}

/* 0x800ECF3C */
void UpdateParabolaGun(Actor *self)
{
    ResidualVector hitCenter;
    ParabolaGunData *data;
    PartPosition *barrelEnd;
    self->previousAnimation = self->animation;
    data = PARABOLA_GUN_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_parabolaGunStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        AddHitCapsule(&GetModelPartPosition(self, 1)->x, 24, &GetModelPartPosition(self, 2)->x, 24, &data->hit,
                      ((uint32_t)self->index << 24) | (HIT_NO_LOCK_ON | HIT_RECORD_CONTACT_POINT | 0x402000),
                      HIT_NO_DANGER_WARNING | HIT_BODY);
        hitCenter = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_270), 64);
        hitCenter.x += self->position.components.x.parts.units;
        hitCenter.y = self->position.components.y.parts.units;
        hitCenter.z += self->position.components.z.parts.units;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24) |
                         (HIT_NO_LOCK_ON | HIT_RECORD_CONTACT_POINT | (HIT_CLASS_OBJECT | 0x2d)),
                     HIT_NO_DANGER_WARNING | HIT_BODY);
        hitCenter = MakeHeadingVectorXZ((short)self->rotation.heading, 128);
        barrelEnd = GetModelPartPosition(self, 2);
        hitCenter.x += barrelEnd->x;
        hitCenter.y += barrelEnd->y;
        hitCenter.z += barrelEnd->z;
        AddHitSphere(&hitCenter.x, &data->hit,
                     ((uint32_t)self->index << 24) |
                         (HIT_NO_LOCK_ON | HIT_RECORD_CONTACT_POINT | (HIT_CLASS_OBJECT | 0x30)),
                     HIT_NO_DANGER_WARNING | HIT_BODY);
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800ED940 */
void ParabolaGun_ReleasePartModel(ParabolaGunData *data, int part)
{
    uint32_t handle;
    Model *smoke;
    handle = data->smokeModelHandles[part];
    if (handle != 0) {
        smoke = &g_models[handle - MODEL_FIRST_INDEX];
        if ((smoke->flags & ENTITY_ACTIVE) != 0 && smoke->type == 0x26 && (smoke->spawnFlags & SPAWN_STAGE_TYPE) != 0) {
            smoke->spawn.settings.spawnSetting2 = 1;
            data->smokeModelHandles[part] = 0;
        }
    }
}

/* 0x800ED87C */
uint8_t *ParabolaGun_SpawnPartModel(Actor *self, ParabolaGunData *data, int16_t *spot, int part)
{
    Model *smoke;
    if (data->smokeModelHandles[part] != 0) {
        return (uint8_t *)0;
    }
    smoke = CreateStageModel();
    if (smoke != 0) {
        smoke->flags = 1;
        smoke->type = 0x26;
        smoke->spawnFlags |= 2;
        smoke->subtype = 0;
        smoke->variant = 0;
        smoke->spawn.settings.spawnSetting = self->index;
        smoke->spawn.settings.spawnSetting2 = 0;
        smoke->spawn.settings.spawnSetting3 = 0x5e;
        smoke->position.components.x.parts.units = 0;
        smoke->position.components.y.parts.units = spot[2];
        smoke->position.components.z.parts.units = *spot;
        smoke->rotation.heading = spot[1];
        data->smokeModelHandles[part] = smoke->index;
    }
    return (uint8_t *)smoke;
}

/* 0x800ED184 */
void ParabolaGun_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    Actor *spawnedActor;
    SmallEntity *spawnedSmallEntity;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life * 2;
    self->maxLife = life;
    self->life = life;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_parabolaGunCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->position.components.y.parts.units = GetEntityFloorHeight(self);
    ZeroWordRange(&self->data, &self->data.words[7]);
    spawnedActor = CreateActor();
    if (spawnedActor != 0) {
        spawnedActor->spawnFlags |= 2;
        spawnedActor->flags = 1;
        spawnedActor->type = 0x60;
        spawnedActor->subtype = 0;
        spawnedActor->variant = 0;
        spawnedActor->position = self->position;
        spawnedActor->spawn.settings.spawnSetting = self->index;
    }
    spawnedSmallEntity = CreateSmallEntity();
    if (spawnedSmallEntity != 0) {
        spawnedSmallEntity->flags = 1;
        spawnedSmallEntity->type = 0xa;
        spawnedSmallEntity->variant = 3;
        spawnedSmallEntity->spawnFlags |= 6;
        spawnedSmallEntity->spawn.settings.spawnSetting = self->index;
    }
    ShowLimeBottomLifeGauge((uint8_t *)self, 0, 3);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EDA9C */
void ParabolaGun_Variant1_Init(Actor *self)
{
    int attached;
    EntityBody *spawned;
    Model *model;
    ParabolaGunVariant1Data *data = (ParabolaGunVariant1Data *)&self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->animation = g_parabolaGunVariant1Animations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_parabolaGunVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    switch (self->variant) {
        case 1:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 3;
                model->type = 0x3d;
                model->subtype = 0;
                model->variant = 0;
                model->position = self->position;
                data->linkedModel = model;
            }
        case 0:
        case 2:
            spawned = CreateActor();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 2;
                spawned->subtype = 0;
                spawned->spawnFlags |= 2;
                spawned->variant = self->variant;
                spawned->position = self->position;
                spawned->spawn.settings.spawnSetting = self->index;
            }
            break;
        case 4:
            spawned = CreateActor();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 2;
                spawned->subtype = 0;
                spawned->spawnFlags |= 2;
                spawned->variant = 3;
                spawned->position = self->position;
                spawned->spawn.settings.spawnSetting = self->index;
            }
            break;
        case 5:
            spawned = CreateActor();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 2;
                spawned->subtype = 0;
                spawned->spawnFlags |= 2;
                spawned->variant = 4;
                spawned->position = self->position;
                spawned->spawn.settings.spawnSetting = self->index;
            }
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800ED364 */
void ParabolaGun_TakeHits(Actor *self)
{
    ParabolaGunData *data;
    uint32_t hit, damage;
    int heavyHit, destroyed, sound, life, maxLife, part;
    int previousPart;
    heavyHit = 0;
    destroyed = 0;
    hit = PARABOLA_GUN_DATA(self)->hit.flags;
    data = PARABOLA_GUN_DATA(self);
    damage = hit & HIT_DAMAGE;
    if (hit & HIT_WATER) {
        data->timer -= 15;
    }
    if (data->hitCooldown == 0 && damage != 0 && (hit & (HIT_FROM_PLAYER | HIT_BODY))) {
        self->tint = ENTITY_TINT_FLASH;
        data->hitCooldown = 15;
        sound = SOUND_ENEMY_HIT;
        if (hit & (HIT_KNOCKDOWN | HIT_HEAVY)) {
            heavyHit = 1;
        }
        if (AddEntityLife(self, -damage) != 0) {
            heavyHit = 0;
            destroyed = 1;
        }
        life = self->life;
        maxLife = (short)self->maxLife;
        switch (data->mode) {
            case 0:
                if (life < maxLife - (maxLife >> 2)) {
                    ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[0], 0);
                    ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[1], 1);
                    data->timer = 200;
                    data->mode = 1;
                    heavyHit = 1;
                }
                break;
            case 1:
                ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[0], 0);
                ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[1], 1);
                if (life < maxLife >> 1) {
                    ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[2], 2);
                    ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[3], 3);
                    data->timer = 400;
                    data->mode = 2;
                    heavyHit = 1;
                }
                data->timer = 200;
                break;
            case 2:
                part = 3;
                do {
                    ParabolaGun_SpawnPartModel(self, data, g_parabolaGunSmokeSpots[part], part);
                    previousPart = part;
                    part--;
                } while (previousPart != 0);
                data->timer = 400;
                break;
        }
        if (heavyHit) {
            sound = SOUND_ENEMY_HIT_HARD;
            self->spawn.settings.spawnSetting = 1;
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
        PlaySoundAtShortPosition(sound, (const unsigned short *)&data->hitPoint);
    }
    if (destroyed) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (data->timer != 0) {
        if (--data->timer <= 0) {
            ParabolaGun_ReleasePartModel(data, 3);
            ParabolaGun_ReleasePartModel(data, 2);
            ParabolaGun_ReleasePartModel(data, 1);
            ParabolaGun_ReleasePartModel(data, 0);
            data->timer = 0;
            return;
        }
        if (data->timer < 200) {
            ParabolaGun_ReleasePartModel(data, 3);
            ParabolaGun_ReleasePartModel(data, 2);
        }
    }
}

/* 0x800ED2E8 */
void ParabolaGun_RunStep(Actor *self)
{
    ParabolaGunData *data = PARABOLA_GUN_DATA(self);
    int smokeTimer;
    g_parabolaGunSteps[self->step](self);
    smokeTimer = data->timer;
    if (smokeTimer > 200) {
        self->spawn.settings.spawnSetting2 = 2;
    } else {
        self->spawn.settings.spawnSetting2 = smokeTimer != 0;
    }
    if (data->hitCooldown != 0) {
        data->hitCooldown--;
    }
}

/* 0x800ED690 */
void ParabolaGun_Explode(Actor *self)
{
    Model *explosion;
    short blastZ;
    unsigned int count;
    const short *blastOffset;
    ParabolaGunData *data = PARABOLA_GUN_DATA(self);
    switch (self->step) {
        case 0:
            blastOffset = g_parabolaGunBlastX;
            for (count = 2; count-- > 0;) {
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 8;
                    explosion->subtype = 0;
                    explosion->variant = 0;
                    explosion->position.components.x.parts.units =
                        self->position.components.x.parts.units + blastOffset[0];
                    explosion->position.components.y.parts.units =
                        self->position.components.y.parts.units + blastOffset[1];
                    blastZ = self->position.components.z.parts.units + blastOffset[2];
                    explosion->spawn.values.spawnValue = 256;
                    explosion->spawn.values.spawnValue2 = 60;
                    explosion->position.components.z.parts.units = blastZ;
                }
            }
            data->blinkCount = 60;
            self->step++;
            break;
        case 1:
            if (--data->blinkCount == 0) {
                self->spawn.settings.spawnSetting = 2;
                self->step++;
                data->blinkCount = 3;
                return;
            }
            break;
        case 2:
            if (--data->blinkCount != 0) {
                explosion = CreateCommonModel();
                if (explosion != 0) {
                    explosion->flags = 1;
                    explosion->type = 7;
                    explosion->subtype = 0;
                    explosion->variant = 0;
                    explosion->spawnFlags |= 2;
                    explosion->position = self->position;
                    explosion->spawn.values.spawnValue = 288;
                    explosion->spawn.values.spawnValue2 = 0;
                    explosion->position.components.y.parts.units -= 180;
                    return;
                }
            } else {
                SetGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                RemoveActor(self);
            }
            break;
    }
}

/* 0x801075A8 */
CollisionShape g_parabolaGunCollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x801075B4 */
ActorFunc g_parabolaGunStates[] = {
    ParabolaGun_Init,
    ParabolaGun_RunStep,
    ParabolaGun_Explode,
};

/* 0x801075C0 */
ActorFunc g_parabolaGunSteps[] = {
    ParabolaGun_TakeHits,
    ParabolaGun_Flinch,
};

/* 0x801075C8 */
int16_t g_parabolaGunSmokeSpots[4][4] = {
    /* 0 */ { 100, 768, -128, 0 },
    /* 1 */ { 64, 2816, -128, 0 },
    /* 2 */ { 150, 3456, -128, 0 },
    /* 3 */ { 172, 2688, -128, 0 },
};

/* 0x801075F8 */
CollisionShape g_parabolaGunVariant1CollisionShape = { -16, 16, -64, 0, -16, 16 };

extern ActorFunc g_parabolaGunVariant1SceneVariants[];

/* 0x800EDC88 */
void ParabolaGun_Variant1_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_parabolaGunVariant1SceneVariants, variant)(self);
}

extern void (*g_parabolaGunVariant1States[])(Actor *self);

/* 0x800ED9B8 */
void UpdateParabolaGun_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t airborne;
    uint8_t onEntity;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    airborne = self->airborne;
    onEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = airborne;
    self->wasOnEntity = onEntity;
    g_parabolaGunVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}
