#include "actor_state_dispatch.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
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
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "puurian_callbacks.h"
#include "puurian_harin_miroc.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"

/* 0x800F4734 */
void Puurian_Init(Actor *self)
{
    short heading;
    PuurianData *data;
    EntityStats *stats;
    uint16_t life;
    int result;
    result = AttachEntityModelDefault(self);
    if (result == 0) {
        RemoveActor(self);
        return;
    }
    data = PUURIAN_DATA(self);
    stats = g_entityStats[self->type];
    data->flagData.flags = 0;
    heading = self->rotation.heading;
    *(uint32_t *)&data->headTurn = 0;
    data->hit.flags = 0;
    data->sideHit.flags = 0;
    data->timer = (heading >> 4) + 1;
    life = (uint16_t)stats->life;
    self->life = life;
    self->maxLife = life;
    self->animation = 7;
    self->spawn.settings.spawnSetting4 = 0;
    result = IsGameFlagSet(FLAG_MANDA_RUINS_MAIN_SYSTEM_ACTIVATED);
    if (result != 0) {
        PUURIAN_DATA(self)->flagData.flags |= PUURIAN_AWAKE;
    }
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                      (int)(signed char)self->spawn.settings.spawnSetting4);
    self->state = 1;
    self->step = 1;
    self->spawn.settings.spawnSetting2 = 0;
}

/* 0x800F4FA8 */
void Puurian_StartSpitting(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    if (self->animationFrame == 14) {
        PlaySoundAt(SOUND_PUURIAN_SPIT_POD, &self->position.coordinates);
    }
    if ((signed char)self->animationPose >= 14) {
        Puurian_SpawnExplosivePodFromMouth(self, 16 - data->timer);
    }
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->flagData.flags |= PUURIAN_AIMING;
        data->timer = 16;
        self->step = 3;
        PlaySoundAt(0x124, &self->position.coordinates);
    }
}

/* 0x800F4CF8 */
void Puurian_Die(Actor *self)
{
    EntityStats *stats;
    Model *deathEffect;
    ShortVector partPoint;
    EntityPosition dropPosition = {0}; /* original stack */
    stats = g_entityStats[self->type];
    GetPointAlongModelPart(self, 1, 128, &partPoint);
    deathEffect = CreateCommonModel();
    if (deathEffect != 0) {
        deathEffect->flags = 1;
        deathEffect->type = 7;
        deathEffect->variant = 0;
        deathEffect->spawnFlags |= 2;
        deathEffect->position.components.x.parts.units = partPoint.x;
        deathEffect->position.components.y.parts.units = partPoint.y;
        deathEffect->position.components.z.parts.units = partPoint.z;
        deathEffect->spawn.values.spawnValue = 0x100;
        deathEffect->spawn.values.spawnValue2 = 0x20;
    }
    dropPosition.x.parts.units = partPoint.x;
    dropPosition.y.parts.units = partPoint.y;
    dropPosition.z.parts.units = partPoint.z;
    DropPickups(&dropPosition, (uint32_t)stats->dropTable);
    RemoveActor(self);
}

/* 0x800F5260 */
void Puurian_GuardAfterHit(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    data->timer--;
    if (data->timer == 0) {
        data->flagData.flags = data->flagData.flags & ~(PUURIAN_IGNORES_HITS | PUURIAN_GUARDING) | PUURIAN_AIMING;
        self->animation = 2;
        self->spawn.settings.spawnSetting4 = 0;
        self->spawn.settings.spawnSetting3++;
        self->step = 2;
        PlaySoundAt(0x122, &self->position.coordinates);
    }
}

/* 0x800F4DD4 */
void Puurian_PlayIdleAnimation(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->timer++;
        if (data->timer == 2) {
            data->timer = 240;
            self->animation = 7;
            self->step = 1;
        }
        if ((data->playerDistance <= 1024) && ((PUURIAN_DATA(self)->flagData.flags & PUURIAN_AWAKE) != 0)) {
            PUURIAN_DATA(self)->flagData.flags |= PUURIAN_ALERTED;
            NEXT_RANDOM2();
            if ((g_randomSeed & 7) == 0) {
                self->animation = 2;
                PlaySoundAt(0x122, &self->position.coordinates);
            } else {
                self->animation = 6;
                PlaySoundAt(SOUND_PUURIAN_SPIT_POD, &self->position.coordinates);
            }
            self->spawn.settings.spawnSetting4 = 0;
            self->spawn.settings.spawnSetting3 = 0;
            self->step = 2;
        }
    }
}

/* 0x800F52D0 */
void Puurian_ExplodeBeforeDeath(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    self->tint = 0x3198;
    if ((data->timer & 7) == 0) {
        Puurian_SpawnExplosionAlongPart(self);
    }
    data->timer--;
    if (data->timer == 0) {
        self->state = 2;
    }
}

/* 0x800F520C */
void Puurian_RecoverFromStagger(Actor *self)
{
    PuurianData *data = (PuurianData *)&self->data;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        data->flagData.flags = data->flagData.flags & ~PUURIAN_IGNORES_HITS | PUURIAN_AIMING;
        data->timer = 32;
        self->animation = 0;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 4;
        self->spawn.settings.spawnSetting3++;
    }
}

/* 0x800F517C */
void Puurian_StartNextAttack(Actor *self)
{
    int sound;
    if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) == 0) {
            self->animation = 2;
            sound = 0x122;
        } else {
            self->animation = 6;
            sound = SOUND_PUURIAN_SPIT_POD;
        }
        PlaySoundAt(sound, &self->position.coordinates);
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 2;
    }
}

/* 0x800F4EC8 */
void Puurian_WaitForPlayer(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    data->timer--;
    if (data->timer == 0) {
        self->animation = 1;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 0;
        return;
    }
    if ((data->playerDistance <= 1024) && ((data->flagData.flags & PUURIAN_AWAKE) != 0)) {
        data->flagData.flags |= PUURIAN_ALERTED;
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) == 0) {
            self->animation = 2;
            PlaySoundAt(0x122, &self->position.coordinates);
        } else {
            self->animation = 6;
            PlaySoundAt(SOUND_PUURIAN_SPIT_POD, &self->position.coordinates);
        }
        self->spawn.settings.spawnSetting4 = 0;
        self->spawn.settings.spawnSetting3 = 0;
        self->step = 2;
    }
}

/* 0x800F5340 */
void Puurian_TakeDamage(Actor *self)
{
    uint16_t flags;
    uint32_t mainHit;
    uint32_t sideHit;
    int damage;
    int staggered;
    PuurianData *data = (PuurianData *)&self->data;
    damage = 0;
    staggered = 0;
    flags = data->flagData.flags;
    mainHit = data->hit.flags;
    sideHit = data->sideHit.flags;
    if ((flags & PUURIAN_GUARDING) == 0) {
        if ((mainHit & 0xc0000) != 0 && (flags & PUURIAN_ARMORED) == 0) {
            damage = mainHit & HIT_DAMAGE;
            self->tint = ENTITY_TINT_FLASH;
        }
        if ((sideHit & 0xc0000) != 0 && (data->flagData.flags & PUURIAN_ARMORED) == 0) {
            damage += sideHit & HIT_DAMAGE;
            self->tint = ENTITY_TINT_FLASH;
        }
    } else if ((mainHit & HIT_FROM_PLAYER) != 0 || (sideHit & HIT_FROM_PLAYER) != 0) {
        data->timer = 150;
    }
    if ((mainHit & HIT_HEAVY) != 0) {
        damage += (mainHit & HIT_DAMAGE) * 2;
        self->tint = ENTITY_TINT_FLASH;
    }
    if ((sideHit & HIT_HEAVY) != 0) {
        damage += (sideHit & HIT_DAMAGE) * 2;
        self->tint = ENTITY_TINT_FLASH;
    }
    if (damage != 0) {
        data->flagData.flags &= ~PUURIAN_GUARDING;
        if (AddEntityLife(self, -damage) != 0) {
            data->flagData.flags |= PUURIAN_IGNORES_HITS;
            if ((data->flagData.flags & PUURIAN_ALERTED) != 0) {
                self->step = 8;
                self->animation = 4;
                self->spawn.settings.spawnSetting4 = 0;
                data->timer = 60;
                return;
            }
            self->state = 2;
            return;
        }
        flags = data->flagData.flags;
        if ((flags & PUURIAN_ALERTED) != 0) {
            flags |= PUURIAN_IGNORES_HITS;
            data->flagData.flags = flags;
            if ((flags & PUURIAN_BELOW_HALF_LIFE) == 0 && self->life < (short)((short)self->maxLife >> 1)) {
                self->step = 6;
                self->animation = 3;
                self->spawn.settings.spawnSetting4 = 0;
                data->flagData.flags |= PUURIAN_BELOW_HALF_LIFE;
                staggered = 1;
            }
            if ((data->flagData.flags & PUURIAN_BELOW_QUARTER_LIFE) == 0 &&
                self->life < (short)((short)self->maxLife >> 2)) {
                self->step = 6;
                self->animation = 3;
                self->spawn.settings.spawnSetting4 = 0;
                data->flagData.flags |= PUURIAN_BELOW_QUARTER_LIFE;
                staggered = 1;
            }
            if ((data->flagData.flags & PUURIAN_BELOW_EIGHTH_LIFE) == 0 &&
                self->life < (short)((short)self->maxLife >> 3)) {
                self->step = 6;
                self->animation = 3;
                self->spawn.settings.spawnSetting4 = 0;
                data->flagData.flags |= PUURIAN_BELOW_EIGHTH_LIFE;
                staggered = 1;
            }
            if (staggered == 0) {
                self->step = 7;
                self->animation = 5;
                self->spawn.settings.spawnSetting4 = 0;
                data->timer = 150;
                data->flagData.flags =
                    (data->flagData.flags | PUURIAN_GUARDING) & ~(PUURIAN_AIMING | PUURIAN_IGNORES_HITS);
            }
        }
    }
}

/* 0x800F46F8 */
void UpdatePuurian(Actor *self)
{
    g_puurianStates[self->state](self);
}

/* 0x800F5048 */
void Puurian_SpitPods(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    if (data->timer > 11) {
        Puurian_SpawnExplosivePodFromMouth(self, 16 - data->timer);
    }
    data->timer--;
    if (data->timer == 0) {
        NEXT_RANDOM2();
        if ((g_randomSeed & 1) != 0) {
            data->timer = 32;
            self->animation = 0;
            self->spawn.settings.spawnSetting4 = 0;
            self->step = 4;
            self->spawn.settings.spawnSetting3++;
        } else {
            self->animation = 5;
            self->spawn.settings.spawnSetting4 = 0;
            self->step = 5;
            self->spawn.settings.spawnSetting3++;
        }
    }
}

/* 0x800F510C */
void Puurian_PauseBetweenAttacks(Actor *self)
{
    PuurianData *data = PUURIAN_DATA(self);
    if (data->playerDistance > 2560) {
        PUURIAN_DATA(self)->flagData.flags &= ~(PUURIAN_ALERTED | PUURIAN_AIMING);
        data->timer = 240;
        self->animation = 5;
        self->spawn.settings.spawnSetting4 = 0;
        self->step = 1;
    } else {
        data->timer--;
        if (data->timer == 0) {
            self->animation = 5;
            self->spawn.settings.spawnSetting4 = 0;
            self->step = 5;
        }
    }
}

/* 0x800F4804 */
void Puurian_RunStep(Actor *self)
{
    EntityStats *stats;
    EntityPosition aimPoint;
    EntityPosition headPoint;
    PaddedShortVector partPoint;
    PaddedShortVector onPart;
    PartPosition *partPosition;
    uint16_t modeFlags;
    HitRecord *sideHits;
    uint8_t animation;
    int32_t hitKind;
    uint32_t noLockOn;
    uint32_t bodyFlags;
    PuurianData *data;
    Player *player = &g_player;
    PartAngles *headAngles;

    data = (PuurianData *)&self->data;
    stats = g_entityStats[self->type];
    partPosition = GetModelPartPosition(self, 1);
    aimPoint.x.value = player->position.components.x.value;
    aimPoint.y.value = player->position.components.y.value - WORLD_UNITS(128);
    aimPoint.z.value = player->position.components.z.value;
    headPoint.x.value = (uint32_t)partPosition->x << 16;
    headPoint.y.value = (uint32_t)partPosition->y << 16;
    headPoint.z.value = (uint32_t)partPosition->z << 16;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    data->playerDistance = GetDistanceXZ(&aimPoint, &headPoint);
    data->aimHeading = (short)GetHeadingTo(&aimPoint, &headPoint) - self->rotation.heading;
    data->aimPitch = ANGLE_180 - GetPitchTo(&aimPoint, &headPoint);
    if (data->aimHeading < -ANGLE_180) {
        data->aimHeading += ANGLE_360;
    }
    if (data->aimHeading >= ANGLE_180) {
        data->aimHeading -= ANGLE_360;
    }
    g_puurianSteps[self->step](self);
    modeFlags = PUURIAN_DATA(self)->flagData.flags;
    if (modeFlags & PUURIAN_AIMING) {
        hitKind = data->aimHeading - data->headTurn;
        if (hitKind > 64) {
            if (data->headTurn < 640) {
                data->headTurn += 64;
            } else {
                data->headTurn = 640;
            }
        } else if (hitKind < -64) {
            if (data->headTurn > -640) {
                data->headTurn -= 64;
            } else {
                data->headTurn = -640;
            }
        } else {
            if (data->headTurn < 640 && data->headTurn > -640) {
                data->headTurn = data->aimHeading;
            }
        }
        data->headPitch = data->aimPitch;
    } else {
        if (data->headTurn > 64) {
            data->headTurn -= 64;
        } else if (data->headTurn < -64) {
            data->headTurn += 64;
        } else {
            data->headTurn = 0;
        }
        if (data->headPitch > 64) {
            data->headPitch -= 64;
        } else if (data->headPitch < -64) {
            data->headPitch += 64;
        } else {
            data->headPitch = 0;
        }
    }
    if ((data->flagData.flags & PUURIAN_IGNORES_HITS) == 0) {
        Puurian_TakeDamage(self);
    }
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrame(self, self->animation, (signed char)self->spawn.settings.spawnSetting4);
    } else {
        AdvancePrimaryAnimationFrame(self);
    }
    headAngles = &g_poseParts[1];
    headAngles->heading += data->headTurn;
    headAngles->pitch += data->headPitch >> 1;
    UpdateAnimationRootTransform(self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->sideHit.flags = 0;
    data->sideHit.x = self->previousPosition.x.parts.units;
    data->sideHit.z = self->previousPosition.z.parts.units;
    animation = self->animation;
    if (animation == 0 || animation == 2 || animation == 6) {
        hitKind = HIT_BODY;
        data->flagData.flags &= ~PUURIAN_ARMORED;
    } else if (self->step == 8) {
        hitKind = HIT_TOUCH;
        data->flagData.flags &= ~PUURIAN_ARMORED;
    } else {
        data->flagData.flags |= PUURIAN_ARMORED;
        hitKind = HIT_ARMOR;
    }
    if ((data->flagData.flags & PUURIAN_AWAKE) == 0) {
        noLockOn = HIT_NO_LOCK_ON;
        hitKind |= HIT_NO_DANGER_WARNING;
    } else {
        noLockOn = 0;
    }
    partPosition = GetModelPartPosition(self, 1);
    bodyFlags = noLockOn | HIT_CLASS_ENEMY;
    AddHitSphere(&partPosition->x, &data->hit, (self->index << 24) | bodyFlags | 0xe, hitKind | stats->contactDamage);
    if ((data->flagData.flags & PUURIAN_ARMORED) == 0) {
        hitKind = HIT_NO_DANGER_WARNING | HIT_BODY;
        if (self->step == 8) {
            hitKind = HIT_NO_DANGER_WARNING | HIT_TOUCH;
        }
    } else {
        hitKind = HIT_NO_DANGER_WARNING | HIT_ARMOR;
    }
    onPart.x = 0;
    onPart.y = -32;
    onPart.z = -144;
    TransformPointByModelPart(self, 2, &onPart, &partPoint);
    sideHits = &data->sideHit;
    AddHitSphere(&partPoint.x, sideHits, self->index << 24 | (HIT_NO_LOCK_ON | 0x40000e),
                 hitKind | stats->contactDamage);
    onPart.x = 0;
    onPart.y = 32;
    onPart.z = -144;
    TransformPointByModelPart(self, 3, &onPart, &partPoint);
    AddHitSphere(&partPoint.x, sideHits, self->index << 24 | (HIT_NO_LOCK_ON | 0x40000e),
                 hitKind | stats->contactDamage);
}

typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t z;
} ShortPoint;

/* 0x800F55E0 */
void Puurian_SpawnExplosivePodFromMouth(Actor *self, int variant)
{
    ShortPoint mouthPoint;
    int riseJitter;
    int headingJitter;
    PuurianData *data;
    SceneObject *pod;
    pod = CreateStageObject();
    if (pod != 0) {
        data = PUURIAN_DATA(self);
        GetPointAlongModelPart(self, 1, 16, &mouthPoint);
        riseJitter = (NEXT_RANDOM2() & 0x1ff) - 256;
        headingJitter = ((NEXT_RANDOM2() & 0x7f80) >> 6) - 256;
        pod->flags = 1;
        pod->type = 0xd;
        pod->variant = variant;
        pod->spawnFlags |= 2;
        pod->position.components.x.parts.units = mouthPoint.x;
        pod->position.components.y.parts.units = mouthPoint.y;
        pod->position.components.z.parts.units = mouthPoint.z;
        pod->rotation.pitch = 0;
        pod->rotation.heading = (headingJitter + (self->rotation.heading + data->headTurn)) & ANGLE_MASK;
        pod->rotation.roll = 0;
        pod->velocity.x = 0;
        pod->velocity.y = riseJitter + (rcossin_tbl[(data->headPitch & ANGLE_MASK) * 2] * 0x380 >> 12);
        /* rcossin_tbl holds sine, cosine pairs; this reads the cosine. */
        pod->velocity.z = (&rcossin_tbl[1])[(data->headPitch & ANGLE_MASK) * 2] * -0x380 >> 12;
        if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
            pod->velocity.y += 512;
        } else if (data->playerDistance > 512) {
            pod->velocity.y -= 128;
        }
        pod->acceleration.x = 0;
        pod->acceleration.y = 16;
        pod->acceleration.z = 0;
        pod->spawn.spawnSettings = 0;
    }
}

/* 0x800F57A0 */
void Puurian_SpawnExplosionAlongPart(Actor *self)
{
    short pos[3];
    Model *model;
    GetPointAlongModelPart(self, 1, 128, pos);
    pos[0] += (NEXT_RANDOM2() & 0x7f) - 64;
    pos[1] += ((NEXT_RANDOM2() & 0x7f0) >> 4) - 64;
    pos[2] += ((NEXT_RANDOM2() & 0x7f00) >> 8) - 64;
    model = CreateCommonModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 7;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = pos[0];
        model->position.components.y.parts.units = pos[1];
        model->position.components.z.parts.units = pos[2];
        model->spawn.values.spawnValue = 0x40;
        model->spawn.values.spawnValue2 = 0;
    }
}
