#include "actor_animation_status.h"
#include "angles.h"
#include "barrell_opening_work.h"
#include "barrell_scene.h"
#include "bola_attack_tables.h"
#include "bola_calls.h"
#include "bola_fade_delays.h"
#include "bola_kon.h"
#include "bola_phase_tables.h"
#include "bola_pokte.h"
#include "bola_pokte_steps.h"
#include "bola_shared_fade.h"
#include "bola_states.h"
#include "bola_train_scenes.h"
#include "bola_variant2_collision.h"
#include "boss_functions.h"
#include "boss_master_tables2.h"
#include "boss_scene_master_callbacks.h"
#include "cached_player_position.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_model_parts.h"
#include "entity_stats.h"
#include "entity_variant_dispatch.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "jagd_krabbe.h"
#include "life_and_energy.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "part_swap_sequence.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_struct.h"
#include "player_views.h"
#include "pose.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "reporter_scene_callbacks.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"

/* 0x800F1784 */
void Bola_MandaRuinsB_SceneCueAnimation18Then19(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BolaData *data = BOLA_DATA(self);
    if (scene->cue == 1) {
        switch (self->phase) {
            case 0:
                data->bobMode = 1;
                ENTITY_START_PHASE(self, 1);
            case 1:
                if (scene->cueTime == 15) {
                    self->animation = 18;
                    ENTITY_START_PHASE(self, 2);
                    return;
                }
                break;
            case 2:
                if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 19;
                    ENTITY_START_PHASE(self, 3);
                    return;
                }
                break;
            case 3:
                if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 28;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
        }
    }
}

/* 0x800F4C84 */
void Bola_PlayAnimation20OnCue3(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 3) {
        if (scene->cueTime == 0) {
            self->animation = 20;
        }
        if ((self->animation == 20) && ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0)) {
            self->animation = 28;
        }
    }
}

/* 0x800F0C50 */
void Bola_StopBobbingOnCue5(Actor *self)
{
    BolaData *data;
    data = BOLA_DATA(self);
    if (g_eventSceneCue == 5) {
        data->bobMode = 0;
    }
}

/* 0x800E8940 */
uint32_t Bola_TrainScenes_FadeOutParts(Actor *self, BolaSceneData *data)
{
    int partDelay;
    PartPosition *part;
    uint32_t brightness;
    uint32_t color;
    signed char *delays;
    int partsRemaining;
    int level;
    int fadeStart;
    level = (int)data->brightnessData.brightness;
    partsRemaining = 13;
    delays = (signed char *)(&g_bolaTrainScenesFadeDelays);
    self->tint = 0;
    fadeStart = level + 16;
    do {
        partDelay = *delays;
        delays++;
        part = GetModelPartPosition(self, 13 - partsRemaining);
        if (level <= partDelay) {
            brightness = fadeStart - partDelay;
            if ((int)brightness < 0) {
                brightness = 0;
            }
            color = brightness | (brightness << 5) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = (uint16_t)color;
    } while (--partsRemaining != 0);
    if (--level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    data->brightnessData.brightness = (short)level;
    return 0;
}

/* 0x800EBEAC */
uint32_t BolaShared_NinoRuins_FadeOutParts(Actor *self, short *fadeLevel)
{
    int partDelay;
    PartPosition *part;
    int brightness;
    uint16_t blend;
    signed char *delays;
    int partIndex;
    int level;
    int maximumBrightness;
    level = (int)*fadeLevel;
    partIndex = 13;
    delays = (signed char *)&g_bolaNinoRuinsFadeDelays;
    self->tint = 0;
    maximumBrightness = level + 16;
    do {
        partDelay = *delays;
        delays++;
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= partDelay) {
            brightness = maximumBrightness - partDelay;
            if (brightness < 0) {
                brightness = 0;
            }
            blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            blend = ENTITY_TINT_NORMAL;
        }
        part->blend = blend;
        partIndex--;
    } while (partIndex != 0);
    level--;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    *fadeLevel = (short)level;
    return 0;
}

/* 0x800F5398 */
void SpawnDustPuffRingScaled(Actor *self, int angle, uint8_t variant)
{
    Unit *unit;
    uint32_t i;
    i = 3;
    do {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 3;
            unit->variant = variant;
            unit->position.x = self->position.components.x.parts.units << g_mapScaleShift;
            unit->position.y = self->position.components.y.parts.units << g_mapScaleShift;
            unit->position.z = self->position.components.z.parts.units << g_mapScaleShift;
            unit->spawn.values.spawnValue = (short)(i << 10) + angle;
        }
    } while (i-- > 0);
}

/* 0x800F4664 */
uint8_t *BolaShared_FireShotAtPlayer(Actor *self, int turn, int variant)
{
    PartPosition *muzzle;
    SceneObject *shot;
    uint32_t pitch;
    ShortVector target;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &g_player;

    muzzle = GetModelPartPosition(self, 5);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 3;
        shot->type = 0xe;
        shot->variant = variant;
        shot->position.components.x.parts.units = muzzle->x;
        shot->position.components.y.parts.units = muzzle->y;
        shot->position.components.z.parts.units = muzzle->z;
        shot->rotation.heading = self->rotation.heading + turn;
        target.x = player->position.components.x.parts.units;
        target.y = player->position.components.y.parts.units - 150;
        target.z = player->position.components.z.parts.units;
        pitch = GetPitchToShort(&muzzle->x, &target.x);
        {
            int clampedPitch = pitch + ANGLE_180 & ANGLE_MASK;
            if (clampedPitch < ANGLE_180) {
                if (clampedPitch > ANGLE_45)
                    clampedPitch = ANGLE_45;
            } else if (clampedPitch < ANGLE_315) {
                clampedPitch = -ANGLE_45;
            }
            shot->rotation.pitch = clampedPitch;
        }
    }
    return (uint8_t *)shot;
}

#define BOLA_NARROW_SHOT_MAX_PITCH 0x100

/* Limits the pitch to 22.5 degrees, where the copy in the other Bola stage allows 45. */
/* 0x800F2194 */
uint8_t *BolaShared_FireShotAtPlayerNarrow(Actor *self, int turn, int variant)
{
    PartPosition *muzzle;
    SceneObject *shot;
    uint32_t pitch;
    ShortVector target;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    Player *player = &g_player;

    muzzle = GetModelPartPosition(self, 5);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 3;
        shot->type = 0xe;
        shot->variant = variant;
        shot->position.components.x.parts.units = muzzle->x;
        shot->position.components.y.parts.units = muzzle->y;
        shot->position.components.z.parts.units = muzzle->z;
        shot->rotation.heading = self->rotation.heading + turn;
        target.x = player->position.components.x.parts.units;
        target.y = player->position.components.y.parts.units - 150;
        target.z = player->position.components.z.parts.units;
        pitch = GetPitchToShort(&muzzle->x, &target.x);
        {
            int clampedPitch = pitch + ANGLE_180 & ANGLE_MASK;
            if (clampedPitch < ANGLE_180) {
                if (clampedPitch > BOLA_NARROW_SHOT_MAX_PITCH)
                    clampedPitch = BOLA_NARROW_SHOT_MAX_PITCH;
            } else if (clampedPitch < ANGLE_360 - BOLA_NARROW_SHOT_MAX_PITCH) {
                clampedPitch = -BOLA_NARROW_SHOT_MAX_PITCH;
            }
            shot->rotation.pitch = clampedPitch;
        }
    }
    return (uint8_t *)shot;
}

/* Bit (31 - brightness) is set for the fade levels that spawn a dust ring. */
#define FADE_RING_FRAMES 0x8212c0

/* 0x800F2D24 */
void Bola_Variant0_FollowerReappearAndChooseAttack(Actor *self)
{
    Player *player;
    BolaData *data;
    int heading;
    EntityPosition center;
    LongVector step;

    data = BOLA_DATA(self);
    player = &g_player;
    switch (self->phase) {
        case 0:
            data->bobMode = 1;
            self->animation = 4;
            if (self->life < *(short *)&self->maxLife >> 1 && data->isBoss != 0) {
                data->isBoss--;
            }
            Bola_StartMotion1AtRestHeight(self, data);
            center.x.value = 0;
            center.z.value = -0x2000000;
            if (data->isBoss != 0) {
                heading = GetHeadingTo(&player->position.coordinates, &center);
                if (GetDistanceXZ(&center, &player->position.coordinates) > 768) {
                    RotateVectorY(&step, heading, 0, 0, -8192);
                } else {
                    RotateVectorY(&step, heading, 0, 0, 8192);
                }
                self->position.components.x.value = center.x.value + step.x;
                self->position.components.y.value = -0x1000000;
                self->position.components.z.value = center.z.value + step.z;
            } else {
                self->position.components.x.value = 0;
                self->position.components.y.value = -0x18c0000;
                self->position.components.z.value = center.z.value;
            }
            self->rotation.heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
            data->status = 0x92;
            data->ringCountData.ringCount = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingAtEntity(self, data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            if (Bola_FadeInParts(self, data) != 0) {
                data->status &= ~BOLA_HARMLESS;
                if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) > 768 &&
                    data->volleysInARow < 3) {
                    self->step = 2;
                } else {
                    self->step = 3;
                }
                if (data->isBoss == 0) {
                    self->step = 4;
                }
                ENTITY_RESET_PHASE(self);
            }
            break;
        case 2:
            break;
    }
    TurnEntityTowardPoint(self, &player->position.coordinates, 128);
}

/* 0x80107B9C */
CollisionShape g_bolaGoalCollisionShape = { -128, 128, -32, 0, -128, 128 };

/* 0x80107BA8 in DAT/ST12T.BIN - five x, z spots (the center and four corners 768 away), for each
   spot the other four, and four 8-byte records */
uint32_t g_unusedBolaBossData[18] = { 0x00000000, 0x03000300, 0xFD000300, 0x0300FD00, 0xFD00FD00, 0x04030201,
                                      0x04030200, 0x04030100, 0x04020100, 0x03020100, 0xFF400100, 0x00000100,
                                      0xFF400100, 0x00010100, 0xFF400100, 0x00020100, 0xFF400100, 0x00030100 };

/* 0x800F29F0 */
void Bola_SetPlayerRelativeGoal(Actor *self, EntityPosition *goal, int blockedDistance, int clearDistance)
{
    LongVector offset;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    Player *player = &g_player;

    RotateVectorY(&offset, player->rotation.heading, 0, 0, -4096);
    goal->x.value = player->position.components.x.value + offset.x;
    goal->y.value = player->position.components.y.value;
    goal->z.value = player->position.components.z.value + offset.z;
    if (TestLineMapCollision(goal, &player->position.coordinates, &g_bolaGoalCollisionShape, 2) >= 0) {
        RotateVectorY(&offset, player->rotation.heading, 0, 0, -blockedDistance * 16);
    } else {
        RotateVectorY(&offset, player->rotation.heading, 0, 0, clearDistance * 16);
    }
    goal->x.value = player->position.components.x.value + offset.x;
    goal->y.value = player->position.components.y.value;
    goal->z.value = player->position.components.z.value + offset.z;
    if (BOLA_DATA(self)->contact & 1) {
        goal->x.value = -0x2000000;
        goal->z.value = -0x2000000;
    }
    if (ShortestAngleDelta12(self->moveHeading, GetHeadingTo(goal, &self->position.coordinates)) > 0) {
        self->moveHeading += 48;
    } else {
        self->moveHeading -= 48;
    }
}

/* 0x800F1770 */
void Bola_StartBobbing(Actor *self)
{
    BOLA_DATA(self)->bobMode = 1;
    self->step = 1;
    ENTITY_RESET_PHASE(self);
}

/* 0x800F4028 */
void Bola_StartMotion1WithSound(Actor *self, BolaData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->brightness = 26;
    SetPrimaryMotionModeBits(self, 1, 1);
    data->status |= BOLA_NO_HIT_SHAPES;
    PlaySoundAt(SOUND_BOLA_APPEAR, &self->position.coordinates);
}

/* 0x800F1C38 */
void BolaShared_StartMotion1(Actor *self, BolaData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->brightness = 26;
    SetPrimaryMotionModeBits(self, 1, 1);
    data->status |= BOLA_NO_HIT_SHAPES;
}

/* 0x800E8464 */
void Bola_TrainScenes_Init(Actor *self, BolaSceneData *data, EventScene *scene)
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
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_bolaTrainScenesCollisionShape;
    self->previousAnimation = ANIMATION_NONE;
    ENTITY_START_STATE(self, 1);
    Bola_TrainScenes_RunAction(self, data, scene);
}

/* 0x800F2B64 */
void Bola_Variant0_RunFollowerStep(Actor *self)
{
    int damageResult;
    damageResult = Bola_TakeDamage(self);
    if (damageResult == 2) {
        SetGameFlag(FLAG_MANDA_RUINS_A_BOLA_DEFEATED);
        return;
    }
    g_bolaFollowerSteps[self->step](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
}

/* 0x800F3BC8 */
void BolaShared_DefeatAndVanish(Actor *self)
{
    BolaData *data;
    SmallEntity *spawned;
    uint8_t animation;
    data = (BolaData *)&self->data;
    switch (self->step) {
        case 0:
            CountEnemyDefeat();
            spawned = CreateSmallEntity();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 0x18;
                spawned->spawnFlags |= 6;
                spawned->variant = 0x2c;
                spawned->spawn.values.spawnValue = 300;
            }
            animation = self->animation;
            if (animation == 10) {
                self->step = 1;
                return;
            }
            if (animation == 9) {
                self->animation = 11;
                self->step = 2;
                return;
            }
            self->step = animation == 0xb ? 2 : 3;
            return;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 11;
                self->step = 2;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 7;
                self->step = 3;
                return;
            }
            break;
        case 3:
            data->bobMode = 1;
            Bola_StartMotion1WithSound(self, data);
            self->step = 4;
        case 4:
            if (Bola_FadeOutParts(self, data) != 0) {
                SetGameFlag(FLAG_MANDA_RUINS_B_BOLA_DEFEATED);
                self->step = 5;
            }
    }
}

/* 0x800F3D28 */
void BolaShared_BobUpAndDown(Actor *self)
{
    switch (BOLA_DATA(self)->bobMode) {
        case 0:
            break;
        case 1:
            self->velocity.y += self->acceleration.y;
            if (16 < self->velocity.y) {
                self->velocity.y = 16;
                self->acceleration.y = -1;
            }
            if (self->velocity.y < -16) {
                self->velocity.y = -16;
                self->acceleration.y = 1;
            }
            self->position.coordinates.y.value += self->velocity.y * 4096;
    }
}

/* 0x800E873C */
void Bola_TrainScenes_FadeOutOnCues(Actor *self, BolaSceneData *data, EventScene *scene)
{
    int fadedOut;
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->step = 0;
            self->animation = 1;
            break;
        case 20:
            Bola_TrainScenes_StartMotion1(self, (struct BolaData *)data);
            self->step = 1;
            break;
    }
    switch (self->step) {
        case 1:
            if ((int32_t)(0x8040040u << data->brightnessData.brightness) < 0) {
                SpawnDustPuffRingScaledRaised(self, data->stageRingCount << 8, 0xf);
                data->stageRingCount++;
            }
            fadedOut = Bola_TrainScenes_FadeOutParts(self, data);
            if (fadedOut != 0) {
                self->step++;
            }
            break;
    }
}

/* 0x800EDAAC */
void Bola_Pokte_AppearInDustRings(Actor *self)
{
    int faded;
    BolaData *data = BOLA_DATA(self);
    switch (self->phase) {
        case 0:
            data->bobMode = 1;
            data->status = 0x4e;
            BolaShared_StartMotion1AndClearFallSpeed(self, data);
            data->ringCountData.ringCount = 0;
            self->phase++;
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingScaled(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            faded = Bola_Pokte_FadeInParts(self, data);
            if (faded != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F4B9C */
void BolaShared_MandaRuinsA_FadeInWithRings(Actor *self)
{
    BolaData *data;
    int fadedIn;
    data = BOLA_DATA(self);
    switch (self->phase) {
        case 0:
            data->ringCountData.ringCount = 0;
            data->status = 0x5e;
            data->bobMode = 1;
            Bola_StartMotion1AndStopFalling(self, data);
            BolaShared_MandaRuinsA_FadeInParts(self, data);
            self->phase = 1;
            break;
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingScaled(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            fadedIn = BolaShared_MandaRuinsA_FadeInParts(self, data);
            if (fadedIn != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F2C04 */
void Bola_Variant0_FollowerVanish(Actor *self)
{
    uint8_t currentPhase;
    int fadedOut;
    BolaData *data = (BolaData *)&self->data;
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->status = 0x4e;
            data->bobMode = 1;
            data->ringCountData.ringCount = 0;
            Bola_StartMotion1WithSound(self, data);
            data->status = data->status & ~BOLA_NO_HIT_SHAPES | BOLA_HARMLESS;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingAtEntity(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            fadedOut = Bola_FadeOutParts(self, data);
            if (fadedOut != 0) {
                data->waitTimer = 60;
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            data->waitTimer--;
            if (data->waitTimer != 0) {
                return;
            }
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800F20B4 */
void Bola_Variant0_LeaderVanish(Actor *self)
{
    uint8_t currentPhase;
    int fadedOut;
    SmallEntity *spawned;
    BolaData *data = BOLA_DATA(self);
    currentPhase = self->phase;
    switch (currentPhase) {
        case 0:
            data->status = 0x4e;
            self->animation = 8;
            data->bobMode = 1;
            self->phase = 1;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                return;
            }
            self->animation = 4;
            Bola_StartMotion1WithSound(self, data);
            data->ringCountData.ringCount = 0;
            ENTITY_START_PHASE(self, 2);
        case 2:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingAtEntity(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            fadedOut = Bola_FadeOutParts(self, data);
            if (fadedOut != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                spawned = CreateSmallEntity();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 0xa;
                    spawned->variant = 0;
                    spawned->spawnFlags |= 2;
                    spawned->spawn.settings.spawnSetting = self->index;
                    return;
                }
            }
            break;
    }
}

/* 0x800EBC68 */
void BolaShared_NinoRuins_FadeOutWithRings(Actor *self, short *data)
{
    switch (self->step) {
        case 1:
            self->animation = 1;
            self->animationPose = 0;
            self->step++;
            return;
        case 2:
            if (*(signed char *)&self->animationStatus == -1) {
                self->animation = 0;
                self->animationPose = 0;
                self->step = 0;
                return;
            }
            break;
        case 3:
            self->animation = 2;
            self->animationPose = 0;
            self->step = 0;
            return;
        case 4:
            Bola_NinoRuins_StartMotion1(self, data);
            self->step++;
        case 5:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data[0]) < 0) {
                SpawnDustPuffRingScaledRaised(self, data[1] << 8, 0xf);
                data[1]++;
            }
            if (BolaShared_NinoRuins_FadeOutParts(self, data) != 0) {
                self->step = 0;
            }
    }
}

/* 0x800F1E5C */
void Bola_InitMotionList(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    {
        BolaData *data = (BolaData *)&self->data;
        ZeroWordRange(data, &data->hitCooldown);
    }
    self->animation = 24;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->acceleration = 0;
    *(uint32_t *)&self->acceleration.z = 0;
    self->collisionShape = &g_bolaMotionListCollisionShape;
    self->spawn.settings.spawnSetting4 = 0;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    self->step = 0;
    self->state++;
}

/* 0x800F4288 */
void BolaShared_AimPitchAtTarget(Actor *self, short *targetPoint)
{
    int pitch;
    int targetPitch;
    int diff;
    pitch = self->headPitchData.headPitch;
    if ((BOLA_DATA(self)->status & BOLA_NO_AIMING) != 0) {
        targetPitch = 0;
    } else {
        targetPitch = GetPitchToShort(&GetModelPartPosition(self, 1)->x, targetPoint) + ANGLE_180;
    }
    diff = ShortestAngleDelta12(pitch, targetPitch);
    if ((uint32_t)(diff + 128) < 256) {
        pitch = targetPitch;
    } else {
        pitch += (diff > 0 ? 128 : -128);
    }
    pitch = ShortestAngleDelta12(0, pitch);
    if (pitch > 512) {
        pitch = 512;
    }
    if (pitch < -128) {
        pitch = -128;
    }
    self->headPitchData.headPitch = (short)pitch;
}

/* 0x800F1E78 */
void Bola_InitBossWithLifeGauge(Actor *self)
{
    BolaData *data = (BolaData *)&self->data;
    EntityStats *stats;
    int areaSignal;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_bolaBossCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(data, &self->data.words[7]);
    self->acceleration.y = -1;
    switch (self->variant) {
        case 0:
            break;
        case 1:
            data->isBoss = self->variant;
            break;
    }
    areaSignal = FindAreaSignalForEntity(self, 0);
    data->areaSignal = areaSignal;
    ShowTopLifeGauge((struct EntityBody *)self, 3, 3, 0x20a0ff);
    ENTITY_START_STATE(self, 1);
    self->parts[5].display &= ~PART_HIDDEN;
    self->parts[13].display |= PART_HIDDEN;
}

/* 0x800F3E04 */
void BolaShared_SteerTowardTarget(Actor *self, int target)
{
    int pitch;
    int roll;
    int pitchSpeed;
    int rollSpeed;
    int headingDiff;
    int diff;
    int targetPitch;
    int targetRoll;
    pitchSpeed = (short)self->pitchSpeed;
    pitch = self->rotation.pitch;
    rollSpeed = BOLA_DATA(self)->rollSpeedData.rollSpeed;
    roll = self->rotation.roll;
    headingDiff = ShortestAngleDelta12(self->rotation.heading, target);
    if ((uint32_t)(headingDiff + ANGLE_90) < ANGLE_180)
        targetPitch = 96;
    else
        targetPitch = -96;
    targetRoll = (((headingDiff <= 0) - 1) & -192) + 96;
    diff = ShortestAngleDelta12(pitch, targetPitch);
    if (diff > 0) {
        pitchSpeed += 4;
        if (pitchSpeed > 384) {
            pitchSpeed = 384;
        }
    }
    if (diff < 0) {
        pitchSpeed -= 4;
        if (pitchSpeed < -384) {
            pitchSpeed = -384;
        }
    }
    pitch += pitchSpeed >> 4;
    if (pitch > 96) {
        pitch = 96;
    }
    if (pitch < -96) {
        pitch = -96;
    }
    diff = ShortestAngleDelta12(roll, targetRoll);
    if (diff > 0) {
        rollSpeed += 4;
        if (rollSpeed > 384) {
            rollSpeed = 384;
        }
    }
    if (diff < 0) {
        rollSpeed -= 4;
        if (rollSpeed < -384) {
            rollSpeed = -384;
        }
    }
    roll += rollSpeed >> 4;
    if (roll > 96) {
        roll = 96;
    }
    if (roll < -96) {
        roll = -96;
    }
    self->pitchSpeed = pitchSpeed;
    self->rotation.pitch = pitch;
    BOLA_DATA(self)->rollSpeedData.rollSpeed = rollSpeed;
    self->rotation.roll = roll;
}

/* 0x800EBB44 */
void Bola_InitHidden(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    oldFlags = self->flags;
    self->rotation.pitch = 0;
    self->rotation.roll = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->animation = 0;
    self->animationPose = 0;
    ENTITY_SET_STATE(self, 1);
    self->flags = oldFlags & ~ENTITY_VISIBLE;
}

/* 0x800F0B88 */
void Bola_FadeInOnCue4(Actor *self)
{
    EventScene *scene = &g_eventScene;
    int faded;
    BolaData *data = BOLA_DATA(self);
    if (scene->cue == 4) {
        switch (self->step) {
            case 0:
                if (scene->cueTime != 30) {
                    return;
                }
                self->animation = 28;
                data->bobMode = 1;
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.value = -0x2000000;
                self->position.components.y.value = -0x1000000;
                self->position.components.z.value = -0x1800000;
                Bola_StartMotion1AndStopFalling(self, data);
                self->step = 1;
                break;
            case 1:
                break;
            default:
                return;
        }
        faded = Bola_MandaRuinsB_Variant1_FadeInParts(self, data);
        if (faded != 0) {
            self->variant = 3;
            self->step = 0;
        }
        return;
    }
}

/* 0x800E8558 */
void Bola_TrainScenes_FadeInOnCues(Actor *self, BolaSceneData *data, EventScene *scene)
{
    int fadedIn;
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->step = 0;
            self->animation = 1;
            self->flags &= ~ENTITY_VISIBLE;
            break;
        case 143:
            Bola_TrainScenes_StartMotion1(self, (struct BolaData *)data);
            self->step = 1;
            break;
        case 183:
            break;
        case 223:
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 351:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
    switch (self->step) {
        case 1:
            if ((int32_t)((uint32_t)0x8040040 << data->brightnessData.brightness) < 0) {
                SpawnDustPuffRingScaledRaised(self, (uint32_t)data->stageRingCount << 8, 0xf);
                data->stageRingCount++;
            }
            fadedIn = Bola_TrainScenes_FadeInParts(self, data);
            if (fadedIn != 0) {
                self->step++;
            }
            break;
    }
}

/* 0x800F1854 */
void BolaShared_MandaRuinsB_FadeOutOnCue2(Actor *self)
{
    EventScene *scene = &g_eventScene;
    int fadedOut;
    BolaData *data = BOLA_DATA(self);
    if (scene->cue == 2) {
        switch (self->phase) {
            case 0:
                data->bobMode = 1;
                if (scene->cueTime != 235) {
                    return;
                }
                BolaShared_StartMotion1(self, data);
                data->ringCountData.ringCount = 0;
                ENTITY_START_PHASE(self, 1);
                break;
            case 1:
                break;
            default:
                return;
        }
        if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
            SpawnDustPuffRingScaled(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
            data->ringCountData.ringCount++;
        }
        fadedOut = BolaShared_MandaRuinsB_Variant2_FadeOutParts(self, data);
        if (fadedOut != 0) {
            ENTITY_START_PHASE(self, 2);
        }
        return;
    }
}

/* 0x800F40BC */
uint32_t Bola_FadeOutParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int color;
    int level;
    int lightLevel;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    lightLevel = level + 16;
    delays = g_bolaFadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = lightLevel - *delays;
            if (brightness < 0) {
                brightness = 0;
            }
            color = brightness | (brightness << 5) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    return 0;
}

/* 0x800E8850 */
uint32_t Bola_TrainScenes_FadeInParts(Actor *self, BolaSceneData *data)
{
    int partDelay;
    PartPosition *part;
    signed char *delays;
    int partIndex;
    int brightness;
    int level;
    level = (int)data->brightnessData.brightness;
    partIndex = 13;
    delays = g_bolaTrainScenesFadeDelays;
    self->tint = 0;
    do {
        partDelay = *delays;
        delays++;
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= partDelay) {
            brightness = partDelay - level;
            if (16 < (int)brightness) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        partIndex--;
    } while (partIndex != 0);
    level--;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    data->brightnessData.brightness = (short)level;
    return 0;
}

/* 0x800F0FD4 */
void Bola_StartMotion1AndStopFalling(Actor *self, BolaData *data)
{
    Bola_StartMotion1WithSound(self, data);
    self->velocity.y = 0;
}

/* 0x800F1C88 */
void BolaShared_StartMotion1AndClearFallSpeed(Actor *self, BolaData *data)
{
    BolaShared_StartMotion1(self, data);
    self->velocity.y = 0;
}

/* 0x800F10E4 */
uint32_t Bola_MandaRuinsB_Variant1_FadeInParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int level;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    delays = g_bolaMandaRuinsBVariant1FadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = *delays - level;
            if (brightness > 16) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    return 0;
}

/* 0x800EE264 */
uint32_t Bola_Pokte_FadeInParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int level;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    delays = g_bolaFadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = *delays - level;
            if (brightness > 16) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    return 0;
}

/* 0x800F0958 */
void Bola_MandaRuinsB_FadeWithRings(Actor *self)
{
    BolaData *data;
    EventScene *scene = &g_eventScene;
    int faded;
    data = BOLA_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cueTime == 64) {
                data->ringCountData.ringCount = 0;
                data->status = 0x4e;
                data->bobMode = 1;
                Bola_StartMotion1AndStopFalling(self, data);
                Bola_MandaRuinsB_Variant1_FadeInParts(self, data);
                self->step = 1;
            }
            break;
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingScaled(self, (uint32_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            faded = Bola_MandaRuinsB_Variant1_FadeInParts(self, data);
            if (faded != 0) {
                self->variant = 1;
                self->step = 0;
                return;
            }
            break;
    }
}

/* 0x800EDCCC */
void Bola_Pokte_ShowThenVanishOnCues(Actor *self)
{
    EventScene *scene = &g_eventScene;
    int faded;
    BolaData *data = BOLA_DATA(self);
    switch (self->phase) {
        case 0:
            data->bobMode = 1;
            self->flags |= ENTITY_VISIBLE;
            self->phase++;
        case 1:
            if (scene->cueTime == 200) {
                self->animation = 6;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (scene->cueTime != 234) {
                return;
            }
            BolaShared_StartMotion1(self, data);
            data->ringCountData.ringCount = 0;
            self->phase++;
        case 3:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingScaled(self, (uint32_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            faded = Bola_FadeOutParts(self, data);
            if (faded != 0) {
                self->phase++;
            }
    }
}

/* 0x800F4EA0 */
void BolaShared_MandaRuinsA_FadeOutOnCue2(Actor *self)
{
    int fadedOut;
    EventScene *scene = &g_eventScene;
    BolaData *data = BOLA_DATA(self);
    if (scene->cue == 2) {
        switch (self->phase) {
            case 0:
                if (scene->cueTime == 0) {
                    self->animation = 20;
                    self->phase++;
                    return;
                }
                break;
            case 1:
                if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 28;
                    self->phase++;
                    return;
                }
                break;
            case 2:
                if (scene->cueTime != 40) {
                    return;
                }
                Bola_StartMotion1WithSound(self, data);
                data->ringCountData.ringCount = 0;
                self->phase++;
            case 3:
                if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                    SpawnDustPuffRingScaled(self, (uint32_t)data->ringCountData.ringCount << 8, 0xf);
                    data->ringCountData.ringCount++;
                }
                fadedOut = BolaShared_MandaRuinsA_FadeOutParts(self, data);
                if (fadedOut != 0) {
                    self->phase++;
                }
        }
    }
}

/* 0x800F0A44 */
void BolaShared_MandaRuinsB_FadeOutOnCue3(Actor *self)
{
    int fadedOut;
    EventScene *scene = &g_eventScene;
    BolaData *data = BOLA_DATA(self);
    if (scene->cue == 3) {
        switch (self->step) {
            case 0:
                if (scene->cueTime == 15) {
                    self->animation = 18;
                    self->step = 1;
                    return;
                }
                break;
            case 1:
                if (scene->cueTime == 120) {
                    self->animation = 19;
                    self->step = 2;
                    return;
                }
                break;
            case 2:
                if (scene->cueTime != 200) {
                    return;
                }
                data->bobMode = 1;
                self->animation = 7;
                Bola_StartMotion1WithSound(self, data);
                data->ringCountData.ringCount = 0;
                self->step = 3;
            case 3:
                if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                    SpawnDustPuffRingScaled(self, (uint32_t)data->ringCountData.ringCount << 8, 0xf);
                    data->ringCountData.ringCount++;
                }
                fadedOut = BolaShared_MandaRuinsB_Variant1_FadeOutParts(self, data);
                if (fadedOut != 0) {
                    self->variant = 2;
                    self->step = 0;
                }
        }
    }
}

/* 0x800F07CC */
void Bola_InitVariantAnimation4(Actor *self)
{
    int variant;
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_bolaVariantAnimation4CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    variant = self->variant;
    self->acceleration.y = -1;
    if (variant == 0) {
        self->animation = 7;
        self->flags &= ~ENTITY_VISIBLE;
    }
    ENTITY_START_STATE(self, 1);
    self->parts[5].display &= ~PART_HIDDEN;
    self->parts[13].display |= PART_HIDDEN;
}

/* 0x800F1620 */
void Bola_InitVariantAnimation7(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 7;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_bolaVariantAnimation7CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->acceleration.y = -1;
    if (self->variant == 0) {
        self->animation = 28;
    }
    ENTITY_START_STATE(self, 1);
    self->parts[5].display &= ~PART_HIDDEN;
    self->parts[13].display |= PART_HIDDEN;
}

/* 0x800F4A20 */
void Bola_InitVariantAnimation28(Actor *self)
{
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 28;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life << 4;
    self->acceleration.y = -1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_bolaVariantAnimation28CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    self->parts[5].display &= ~PART_HIDDEN;
    self->parts[13].display |= PART_HIDDEN;
}

/* 0x800F4D1C */
void Bola_MandaRuinsA_SceneCueAnimation18Then21(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BolaData *data = BOLA_DATA(self);
    switch (self->phase) {
        case 0:
            data->status = 0x5e;
            data->bobMode = 1;
            self->phase++;
        case 1:
            if (scene->cueTime == 15) {
                self->animation = 18;
                self->phase++;
                return;
            }
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 21;
                self->phase++;
                return;
            }
            break;
        case 3:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 22;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F4DF0 */
void Bola_SceneCueAnimation23To27(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (scene->cue == 1) {
        switch (self->phase) {
            case 0:
                self->animation = 23;
                self->phase++;
                break;
            case 1:
                if (scene->cueTime == 30) {
                    self->animation = 27;
                    ENTITY_START_PHASE(self, 2);
                    return;
                }
                break;
            case 2:
                if (((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0)) {
                    self->animation = 28;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                    return;
                }
                break;
        }
        return;
    }
}

/* 0x800F3B8C */
void BolaShared_RunDefeatUpdate(Actor *self)
{
    ENTITY_HANDLER(self, g_bolaDefeatUpdates, variant)(self);
}

/* 0x800E8E2C */
void SetSceneMotionTrackIndices(PartSwapSequence *trackData, unsigned firstIndex, unsigned secondIndex)
{
    /* The opening scene uses these bytes for its part-swap sequence. */
    *(uint32_t *)&trackData->set = 0;
    trackData->set = (uint8_t)firstIndex;
    trackData->step = (uint8_t)secondIndex;
}

/* 0x800F2180 */
void BolaShared_BeginFadeOutParts(Actor *self, BolaData *data)
{
    data->hitData.level.partLevel = 26;
    SetPrimaryMotionModeBits(self, 1, 1);
}

/* 0x800E8810 */
void Bola_TrainScenes_StartMotion1(Actor *self, BolaData *data)
{
    self->flags |= ENTITY_VISIBLE;
    data->rollSpeedData.animationStart = 26;
    *(uint16_t *)&data->status = 0;
    SetPrimaryMotionModeBits(self, 1, 1);
}

/* 0x800EBD7C */
void Bola_NinoRuins_StartMotion1(Actor *self, short *fade)
{
    self->flags |= ENTITY_VISIBLE;
    *fade = 26;
    fade[1] = 0;
    SetPrimaryMotionModeBits(self, 1, 1);
}

/* 0x800EBF9C */
void SpawnDustPuffRingScaledRaised(Actor *self, int angle, uint8_t variant)
{
    Unit *unit;
    int i;
    i = 0;
    do {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 3;
            unit->type = 3;
            unit->variant = variant;
            unit->position.x = self->position.components.x.parts.units << g_mapScaleShift;
            unit->position.y = self->position.components.y.parts.units + 0x40 << g_mapScaleShift;
            unit->position.z = self->position.components.z.parts.units << g_mapScaleShift;
            unit->spawn.values.spawnValue = (short)(i << 10) + angle;
        }
        i++;
    } while (i < 4);
}

/* 0x800F4404 */
void BolaShared_SpawnDustPuff(Actor *self, int angle, uint8_t variant)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = 3;
        unit->type = 3;
        unit->variant = variant;
        unit->position.x = self->position.components.x.parts.units;
        unit->position.y = self->position.components.y.parts.units - 64;
        unit->position.z = self->position.components.z.parts.units;
        unit->spawn.values.spawnValue = (uint16_t)angle;
    }
}

/* 0x800F2008 */
void Bola_Variant0_RunLeaderStep(Actor *self)
{
    int damageResult;
    damageResult = Bola_TakeDamage(self);
    if (damageResult == 2) {
        ENTITY_START_STATE(self, 2);
        BolaShared_RunDefeatUpdate((struct Actor *)self);
        return;
    }
    g_bolaLeaderSteps[self->step](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
}

/* 0x800F3F74 */
void LevelBolaTilt(Actor *self)
{
    int diff;
    int pitch;
    int roll;
    pitch = (int)self->rotation.pitch;
    roll = (int)self->rotation.roll;
    diff = ShortestAngleDelta12(pitch, 0);
    if (0 < diff) {
        pitch += 8;
    }
    if (diff < 0) {
        pitch -= 8;
    }
    if ((uint32_t)(pitch * 16 + 128) < 256) {
        pitch = 0;
    }
    diff = ShortestAngleDelta12(roll, 0);
    if (0 < diff) {
        roll += 8;
    }
    if (diff < 0) {
        roll -= 8;
    }
    if ((uint32_t)(roll * 16 + 128) < 256) {
        roll = 0;
    }
    self->rotation.pitch = (short)pitch;
    self->rotation.roll = (short)roll;
}

/* 0x800F4578 */
int Bola_TakeDamage(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    uint32_t hit;
    int damage;
    int result;
    short damageSoFar;
    result = 0;
    hit = BOLA_DATA(self)->hitData.hit.flags;
    damage = hit & 0xfff;
    if (data->hitCooldown != 0) {
        return 0;
    }
    if (damage != 0 && (data->status & (BOLA_NO_HIT_SHAPES | BOLA_ARMORED | BOLA_HARMLESS)) == 0) {
        if ((hit & (HIT_FROM_PLAYER | HIT_ATTACK)) != 0) {
            result = 1;
        }
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
        if (AddEntityLife(self, -damage) != 0) {
            result = 2;
        }
        damageSoFar = data->damageTaken;
        if (damage + damageSoFar > 4096) {
            data->damageTaken = 4096;
        } else {
            data->damageTaken += damage;
        }
        if ((hit & HIT_HEAVY) != 0) {
            data->hitCooldown = 8;
        }
    }
    return result;
}

/* 0x800F022C */
uint32_t BolaShared_MoveWithCollision(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    int mapCollision;
    uint32_t collision;
    int bounced;
    data->contact = 0;
    mapCollision = TestEntityMapCollision(self);
    if ((mapCollision & COLLISION_OFF_MAP) != 0) {
        data->contact |= 8;
    }
    if (mapCollision < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((int)collision < 0) {
            self->position.coordinates = self->previousPosition;
        }
        if ((collision & COLLISION_WALL) != 0) {
            data->contact |= 1;
        }
        if ((collision & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
            data->contact |= 0x10;
        }
        if ((data->status & BOLA_BOUNCES) != 0) {
            bounced = ReflectAnglesOnCollision(&self->rotation, collision);
            if (bounced != 0) {
                data->contact |= 2;
            }
        }
    }
    return 0;
}

/* 0x800F4C74 */
void Bola_SkipToSceneCue3Step(Actor *self)
{
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EBA58 */
void UpdateBola_NinoRuinsA_Variant1(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_bolaNinoRuinsAVariant1States[self->state](self, &self->data);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (int)(signed char)self->animationPose);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 128, 352, 0);
    }
}

/* 0x800F555C */
void UpdateBola_MandaRuinsA_Variant2(Actor *self)
{
    uint16_t floorHeight;
    int attached;
    uint8_t *data = self->data.bytes;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_bolaMandaRuinsAVariant2CollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        self->animation = 7;
        self->state++;
        self->previousAnimation = ANIMATION_NONE;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data[1]);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800EDC70 */
void Bola_Pokte_HideOnCue3(Actor *self)
{
    EventScene *scene = &g_eventScene;
    if (self->phase == 0) {
        if (scene->cue == 3) {
            self->phase++;
            return;
        }
    } else {
        self->flags &= ~ENTITY_VISIBLE;
        if (scene->cue == 4) {
            self->step = 3;
            ENTITY_RESET_PHASE(self);
        }
    }
}

/* 0x800EBBB0 */
void BolaShared_FadeInWithRaisedRings(Actor *self, BolaSceneData *fade)
{
    int fadedIn;
    switch (self->step) {
        case 0:
            Bola_NinoRuins_StartMotion1(self, (short *)fade);
            self->step++;
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << *(short *)fade) < 0) {
                SpawnDustPuffRingScaledRaised(self, fade->ringCount << 8, 0xf);
                fade->ringCount++;
            }
            fadedIn = BolaShared_NinoRuins_FadeInParts(self, (short *)fade);
            if (fadedIn != 0) {
                ENTITY_SET_STATE(self, 2);
            }
            break;
    }
}

/* 0x800EBDBC */
uint32_t BolaShared_NinoRuins_FadeInParts(Actor *self, short *fadeLevel)
{
    int partDelay;
    PartPosition *part;
    signed char *delays;
    int partCount;
    int partsLeft;
    uint32_t brightness;
    int level;
    level = (int)*fadeLevel;
    partsLeft = 13;
    delays = g_bolaNinoRuinsFadeDelays;
    partCount = partsLeft;
    self->tint = 0;
    do {
        partDelay = *delays;
        delays++;
        part = GetModelPartPosition(self, partCount - partsLeft);
        if (level <= partDelay) {
            brightness = partDelay - level;
            if (16 < (int)brightness) {
                brightness = 16;
            }
            part->blend = (uint16_t)(brightness | brightness << 5 | brightness << 10);
        } else {
            part->blend = 0;
        }
        partsLeft--;
    } while (partsLeft != 0);
    level--;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    *fadeLevel = (short)level;
    return 0;
}

/* 0x800EDB7C */
void Bola_Pokte_PlayCue2Animations(Actor *self)
{
    EventScene *scene = &g_eventScene;
    BolaData *data = (BolaData *)&self->data;
    if (scene->cue == 2) {
        switch (self->phase) {
            case 0:
                data->bobMode = 0;
                data->status = 0x4e;
                self->animation = 1;
                self->phase++;
            case 1:
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 2;
                    self->phase++;
                    return;
                }
                break;
            case 2:
                if (scene->cueTime == 90) {
                    self->animation = 3;
                    self->phase++;
                    return;
                }
                break;
            case 3:
                if (scene->cueTime == 111) {
                    self->animation = 4;
                    self->phase++;
                    return;
                }
                break;
            case 4:
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->animation = 5;
                    self->step = 2;
                    ENTITY_RESET_PHASE(self);
                }
        }
    }
}

/* 0x800ED934 */
void Bola_Pokte_Init(Actor *self)
{
    int oldFlags;
    int part5Display;
    int part13Display;
    EntityStats *stats;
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
    life = (uint16_t)stats->life << 4;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = g_bolaPokteCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    oldFlags = self->flags;
    part5Display = self->parts[5].display;
    part13Display = self->parts[13].display;
    self->acceleration.y = -1;
    self->flags = oldFlags & ~ENTITY_VISIBLE;
    self->parts[5].display = part5Display & ~PART_HIDDEN;
    self->parts[13].display = part13Display | PART_HIDDEN;
    ENTITY_START_STATE(self, 1);
}

/* 0x800E8350 */
void UpdateBola_TrainScenes(Actor *self)
{
    BolaSceneData *data = BOLA_SCENE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_bolaTrainScenesStates[(uint32_t)self->state](self, data, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
        } else {
            if ((data->animationFlags & 1) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800E8674 */
void Bola_ApplySceneCues(Actor *self, BolaSceneData *data, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->step = 0;
            self->animation = 1;
            self->turnSpeed = 0;
            break;
        case 10:
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 160:
            self->animation = 2;
            break;
        case 236:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 256:
            scene->actorTimeData.actor.speaker = 4;
            self->animation = 3;
            break;
        case 286:
            self->animation = 1;
            break;
        case 297:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800F21AC */
uint32_t BolaShared_MandaRuinsC_FadeOutParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    uint16_t blend;
    int level;
    int maximumBrightness;
    int partIndex;
    signed char *delays;
    level = (int)data->hitData.level.partLevel;
    delays = g_bolaMandaRuinsCFadeDelays;
    partIndex = 13;
    self->tint = 0;
    maximumBrightness = level + 16;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = maximumBrightness - *delays;
            if (brightness < 0) {
                brightness = 0;
            }
            blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            blend = ENTITY_TINT_NORMAL;
        }
        part->blend = blend;
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->hitData.level.partLevel = (char)level;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    return 0;
}

/* 0x800F2290 */
void Bola_Variant0_LeaderAppearAndBurstFloor(Actor *self)
{
    uint8_t oldValue;
    uint32_t result;
    BolaData *data = (BolaData *)&self->data;
    Unit *unit;
    uint32_t heading;
    switch (self->phase) {
        case 0:
            data->status = 0x4e;
            data->bobMode = 1;
            self->animation = 4;
            Bola_StartMotion1AtRestHeight(self, data);
            FIObjectPlaced(self); /* frame interpolation */
            self->position.components.x.parts.units = -512;
            self->position.components.z.parts.units = -512;
            heading = GetHeadingTo(&g_cachedPlayerPosition, &self->position.coordinates);
            self->rotation.heading = (short)heading;
            data->ringCountData.ringCount = 0;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if ((int32_t)((uint32_t)FADE_RING_FRAMES << data->brightness) < 0) {
                SpawnDustPuffRingAtEntity(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            result = Bola_FadeInParts(self, data);
            if (result != 0) {
                ENTITY_START_PHASE(self, 2);
                oldValue = data->status;
                data->waitTimer = 45;
                data->status = oldValue & ~BOLA_NO_HIT_SHAPES;
            }
            break;
        case 2:
            data->waitTimer--;
            if (data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                self->subPhase = 1;
                data->waitTimer = 45;
                result = ReadAreaSignal(data->areaSignal, 0);
                if ((result & 0x40) != 0) {
                    data->waitTimer = 1;
                }
            }
            RaiseAreaSignal(data->areaSignal, 4);
            data->waitTimer--;
            if (data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            break;
        case 4:
            if (self->subPhase == 0) {
                self->animation = 0;
                self->subPhase = 1;
                break;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            result = ReadAreaSignal(data->areaSignal, 0);
            if ((result & 0x40) == 0) {
                ENTITY_START_PHASE(self, 5);
                break;
            }
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            break;
        case 5:
            RaiseAreaSignal(data->areaSignal, 4);
            if (self->subPhase == 0) {
                self->subPhase = 1;
                self->animation = 10;
                PlaySoundAt(SOUND_BOLA_FLOOR_BURST_START, &self->position.coordinates);
                data->soundTimer = 24;
                data->status |= BOLA_NO_AIMING;
                break;
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 6);
            }
            data->soundTimer--;
            if (data->soundTimer != 0)
                break;
            PlaySoundAt(SOUND_BOLA_FLOOR_BURST, &self->position.coordinates);
            data->soundTimer = 17;
            break;
        case 6:
            self->animation = 9;
            data->waitTimer = 45;
            ENTITY_START_PHASE(self, 7);
            data->damageTaken = 0;
        case 7:
            RaiseAreaSignal(data->areaSignal, 1);
            if (((uint16_t)data->waitTimer & 3) == 0 && (unit = CreateStageUnit()) != 0) {
                unit->flags = 1;
                unit->type = 0xc;
                unit->variant = 0;
                unit->spawnFlags |= SPAWN_LATE_UPDATE;
                unit->position.x = self->position.components.x.parts.units;
                unit->position.y = self->position.components.y.parts.units - 32;
                unit->position.z = self->position.components.z.parts.units;
                unit->spawn.settings.spawnSetting = self->subPhase;
                unit->spawn.settings.spawnSetting2 = g_bolaFloorBurstSizes[NEXT_RANDOM2() & 0xf];
            }
            self->subPhase = ((NEXT_RANDOM2() & 0xf) + self->subPhase) & 0x7f;
            data->waitTimer--;
            if (data->waitTimer == 0) {
                self->animation = 11;
                ENTITY_START_PHASE(self, 8);
            }
            data->soundTimer--;
            if (data->soundTimer == 0) {
                PlaySoundAt(SOUND_BOLA_FLOOR_BURST, &self->position.coordinates);
                data->soundTimer = 17;
            }
            break;
        case 8:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) == 0)
                break;
            self->step = 3;
            ENTITY_RESET_PHASE(self);
    }
    TurnEntityTowardPoint(self, &g_cachedPlayerPosition, 128);
}

/* 0x80107C7C */
CollisionShape g_bolaVariantAnimation28CollisionShape = { -32, 32, -32, 0, -32, 32 };

/* 0x801068E4 */
CollisionShape g_bolaMotionListCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x80107C08 */
ActorFunc g_bolaLeaderSteps[] = {
    Bola_Variant0_LeaderVanish,
    Bola_WaitForAreaSignal,
    Bola_Variant0_LeaderAppearAndBurstFloor,
    Bola_Variant0_LeaderFireVolleys,
};

/* 0x800F4360 */
void SpawnDustPuffRingAtEntity(Actor *self, int angle, uint8_t variant)
{
    Unit *unit;
    uint32_t i;
    uint32_t ringAngle;
    int unitKind;

    i = 3;
    unitKind = 3;
    ringAngle = (uint32_t)angle + ANGLE_270;
    do {
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = unitKind;
            unit->type = unitKind;
            unit->variant = variant;
            unit->position.x = self->position.components.x.parts.units;
            unit->position.y = self->position.components.y.parts.units;
            unit->position.z = self->position.components.z.parts.units;
            unit->spawn.values.spawnValue = ringAngle;
        }
        ringAngle -= ANGLE_90;
    } while (i-- > 0);
}

/* 0x800ED82C */
void UpdateBola_Pokte(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bolaPokteStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

/* 0x800F2698 */
void Bola_Variant0_LeaderFireVolleys(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    int angleToPlayer;
    uint32_t fadedOut;
    uint32_t heading;
    BolaData *data = BOLA_DATA(self);
    Player *player = &g_player;
    switch (self->phase) {
        case 0:
            data->status = 2;
            data->bobMode = 1;
            self->animation = 13;
            data->waitTimer = 720;
            data->ringCountData.volleysLeft = 3;
            ENTITY_START_PHASE(self, 2);
            break;
        case 1:
            self->animation = 13;
            NEXT_RANDOM2();
            data->ringCountData.volleysLeft = g_bolaVolleyCounts[g_randomSeed & 0xf];
            ENTITY_START_PHASE(self, 2);
        case 2:
            if ((self->animationEvents & 1) != 0) {
                heading = GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                angleToPlayer = ShortestAngleDelta12(self->rotation.heading, heading);
                BolaShared_FireShotAtPlayer(self, 0, 0);
                if (angleToPlayer < 0) {
                    BolaShared_FireShotAtPlayer(self, -128, 0);
                    BolaShared_FireShotAtPlayer(self, -256, 0);
                } else {
                    BolaShared_FireShotAtPlayer(self, 128, 0);
                    BolaShared_FireShotAtPlayer(self, 256, 0);
                }
                self->parts[5].display |= PART_HIDDEN;
                self->parts[13].display &= ~PART_HIDDEN;
                data->ringCountData.volleysLeft--;
            }
            if ((self->animationEvents & 2) != 0) {
                self->parts[5].display &= ~PART_HIDDEN;
                self->parts[13].display |= PART_HIDDEN;
            }
            if (data->waitTimer != 0) {
                data->waitTimer--;
            }
            if (data->ringCountData.volleysLeft == 0) {
                ENTITY_START_PHASE(self, 3);
            }
            break;
        case 3:
            if (self->subPhase == 0) {
                if (ACTOR_ANIMATION_POSE(self) == 0x13) {
                    self->animation = 14;
                    self->parts[5].display &= ~PART_HIDDEN;
                    self->parts[13].display |= PART_HIDDEN;
                    self->subPhase = 1;
                }
            } else if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if (data->waitTimer != 0) {
                    ENTITY_START_PHASE(self, 4);
                } else {
                    ENTITY_START_PHASE(self, 5);
                }
            }
            break;
        case 4:
            if (self->subPhase == 0) {
                self->animation = 7;
                data->ringCountData.pauseTimer = 60;
                self->subPhase = 1;
            }
            if (--data->ringCountData.pauseTimer == 0) {
                ENTITY_START_PHASE(self, 1);
            }
            break;
        case 5:
            data->bobMode = 1;
            self->animation = 7;
            RaiseAreaSignal(data->areaSignal, 2);
            Bola_StartMotion1WithSound(self, data);
            data->ringCountData.ringCount = 0;
            ENTITY_START_PHASE(self, 6);
        case 6:
            if (FADE_RING_FRAMES << data->brightness < 0) {
                SpawnDustPuffRingAtEntity(self, (uint16_t)data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            fadedOut = Bola_FadeOutParts(self, data);
            if (fadedOut != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
    TurnEntityTowardPoint(self, &g_playerEntity.position.coordinates, 128);
}

/* 0x800F068C */
void UpdateBola_MandaRuinsB_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bolaMandaRuinsBVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else if (self->animation != 7) {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 31);
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        UpdateAnimationRootTransform(self);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

/* 0x800F2F48 */
void Bola_Variant0_FollowerFireVolleys(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    int angleToPlayer;
    BolaData *data = BOLA_DATA(self);
    Player *player = &g_player;
    PaddedShortVector *muzzle;
    switch (self->phase) {
        case 0:
            data->status = 10;
            data->bobMode = 1;
            data->waitTimer = 60;
            data->volleysInARow++;
            self->animation = 4;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (--data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            if (self->subPhase == 0) {
                self->animation = 0;
                self->subPhase = 1;
            } else if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                data->status &= ~BOLA_ARMORED;
            }
            break;
        case 3:
            data->waitTimer = 3;
        case 4:
            self->animation = 13;
            data->ringCountData.volleysLeft = 3;
            ENTITY_START_PHASE(self, 5);
        case 5:
            if ((self->animationEvents & 1) != 0) {
                angleToPlayer = ShortestAngleDelta12(
                    self->rotation.heading, GetHeadingTo(&player->position.coordinates, &self->position.coordinates));
                muzzle = g_bolaVolleyPoints;
                if (angleToPlayer + 128U >= 256) {
                    if (angleToPlayer < 0) {
                        BolaShared_FireShotAtPlayerFromOffset(self, -256, &muzzle++->x, 1);
                        BolaShared_FireShotAtPlayerFromOffset(self, -256, &muzzle++->x, 1);
                        BolaShared_FireShotAtPlayerFromOffset(self, -256, &muzzle->x, 1);
                    } else {
                        BolaShared_FireShotAtPlayerFromOffset(self, 256, &muzzle++->x, 1);
                        BolaShared_FireShotAtPlayerFromOffset(self, 256, &muzzle++->x, 1);
                        BolaShared_FireShotAtPlayerFromOffset(self, 256, &muzzle->x, 1);
                    }
                } else {
                    BolaShared_FireShotAtPlayerFromOffset(self, 0, &muzzle++->x, 1);
                    BolaShared_FireShotAtPlayerFromOffset(self, 0, &muzzle++->x, 1);
                    BolaShared_FireShotAtPlayerFromOffset(self, 0, &muzzle->x, 1);
                }
                self->parts[5].display |= PART_HIDDEN;
                self->parts[13].display &= ~PART_HIDDEN;
                data->ringCountData.volleysLeft--;
            }
            if ((self->animationEvents & 2) != 0) {
                self->parts[5].display &= ~PART_HIDDEN;
                self->parts[13].display |= PART_HIDDEN;
            }
            if (data->ringCountData.volleysLeft == 0) {
                ENTITY_START_PHASE(self, 6);
            }
            break;
        case 6:
            if (self->subPhase == 0) {
                if (ACTOR_ANIMATION_POSE(self) == 0x13) {
                    self->animation = 14;
                    self->parts[5].display &= ~PART_HIDDEN;
                    self->parts[13].display |= PART_HIDDEN;
                    self->subPhase = 1;
                }
            } else if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if (--data->waitTimer == 0) {
                    ENTITY_START_PHASE(self, 8);
                } else {
                    ENTITY_START_PHASE(self, 7);
                }
            }
            break;
        case 7:
            if (self->subPhase == 0) {
                self->animation = 7;
                data->ringCountData.ringCount = 30;
                self->subPhase = 1;
            }
            if (--data->ringCountData.ringCount == 0) {
                ENTITY_START_PHASE(self, 4);
            }
            if (GetDistanceXZ(&self->position.coordinates, &player->position.coordinates) < 256) {
                self->step = 3;
                ENTITY_START_PHASE(self, 3);
                data->status = 0x13;
            }
            break;
        case 8:
            data->bobMode = 1;
            self->animation = 7;
            RaiseAreaSignal(data->areaSignal, 2);
            Bola_StartMotion1WithSound(self, data);
            data->ringCountData.ringCount = 0;
            data->status = data->status & ~BOLA_NO_HIT_SHAPES | BOLA_HARMLESS;
            ENTITY_START_PHASE(self, 9);
        case 9:
            if ((0x8212c0 << data->brightness) < 0) {
                SpawnDustPuffRingAtEntity(self, data->ringCountData.ringCount << 8, 0xf);
                data->ringCountData.ringCount++;
            }
            if (Bola_FadeOutParts(self, data) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
    }
    TurnEntityTowardPoint(self, &g_cachedPlayerPosition, 128);
}

extern ActorFunc g_bolaMandaRuinsAAppearSteps[];

/* 0x800F4B60 */
void Bola_MandaRuinsA_RunAppearSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_bolaMandaRuinsAAppearSteps, step)(self);
}

extern ActorFunc g_bolaMandaRuinsADefeatedSceneSteps[];

/* 0x800F4CE0 */
void Bola_MandaRuinsA_RunDefeatedSceneSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_bolaMandaRuinsADefeatedSceneSteps, step)(self);
}

extern BolaSceneAction g_bolaTrainScenesActions[];

/* 0x800E8508 */
void Bola_TrainScenes_RunAction(Actor *self, BolaSceneData *track, EventScene *scene)
{
    BolaSceneAction action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_bolaTrainScenesActions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

extern ActorFunc g_bolaMandaRuinsCVariant1States[];

/* 0x800F1E20 */
void UpdateBola_MandaRuinsC_Variant1(Actor *self)
{
    g_bolaMandaRuinsCVariant1States[self->state](self);
}

extern void (*g_bolaMandaRuinsAVariant1States[])(struct Actor *);

/* 0x800F48E0 */
void UpdateBola_MandaRuinsA_Variant1(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bolaMandaRuinsAVariant1States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else if (self->animation != 7) {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 31);
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        UpdateAnimationRootTransform(self);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

extern void (*g_bolaMandaRuinsBVariant2States[])(struct Actor *);

/* 0x800F14E0 */
void UpdateBola_MandaRuinsB_Variant2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bolaMandaRuinsBVariant2States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else if (self->animation != 7) {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 31);
        }
        g_poseParts[1].pitch += self->headPitchData.headPitch;
        UpdateAnimationRootTransform(self);
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 256, 0);
        }
    }
}

/* 0x800F41A4 in DAT/ST12T.BIN */
uint32_t Bola_FadeInParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int level;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    delays = g_bolaFadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = *delays - level;
            if (brightness > 16) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    return 0;
}

/* 0x800F0FFC in DAT/ST13T.BIN */
uint32_t BolaShared_MandaRuinsB_Variant1_FadeOutParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int color;
    int level;
    int lightLevel;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    lightLevel = level + 16;
    delays = g_bolaMandaRuinsBVariant1FadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = lightLevel - *delays;
            if (brightness < 0) {
                brightness = 0;
            }
            color = brightness | (brightness << 5) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    return 0;
}

/* 0x800F1CB0 in DAT/ST13T.BIN */
uint32_t BolaShared_MandaRuinsB_Variant2_FadeOutParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int color;
    int level;
    int lightLevel;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    lightLevel = level + 16;
    delays = g_bolaMandaRuinsBVariant2FadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = lightLevel - *delays;
            if (brightness < 0) {
                brightness = 0;
            }
            color = brightness | (brightness << 5) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    return 0;
}

/* 0x800F1D98 in DAT/ST13T.BIN - nothing calls it */
uint32_t Bola_MandaRuinsB_Variant2_FadeInParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int level;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    delays = g_bolaMandaRuinsBVariant2FadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = *delays - level;
            if (brightness > 16) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    return 0;
}

/* 0x800F50F4 in DAT/ST12T.BIN */
uint32_t BolaShared_MandaRuinsA_FadeOutParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int color;
    int level;
    int lightLevel;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    lightLevel = level + 16;
    delays = g_bolaMandaRuinsAFadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = lightLevel - *delays;
            if (brightness < 0) {
                brightness = 0;
            }
            color = brightness | (brightness << 5) | (brightness << 10);
        } else {
            color = ENTITY_TINT_NORMAL;
        }
        part->blend = color;
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        self->flags &= ~ENTITY_VISIBLE;
        return 1;
    }
    return 0;
}

/* 0x800F51DC in DAT/ST12T.BIN */
uint32_t BolaShared_MandaRuinsA_FadeInParts(Actor *self, BolaData *data)
{
    PartPosition *part;
    int brightness;
    int level;
    int partIndex;
    signed char *delays;
    level = (int)data->brightness;
    delays = g_bolaMandaRuinsAFadeDelays;
    partIndex = 13;
    self->tint = 0;
    do {
        part = GetModelPartPosition(self, 13 - partIndex);
        if (level <= *delays) {
            brightness = *delays - level;
            if (brightness > 16) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
        delays++;
        partIndex--;
    } while (partIndex != 0);
    level--;
    data->brightness = (char)level;
    if (level < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    return 0;
}

/* 0x800F408C */
void Bola_StartMotion1AtRestHeight(Actor *self, BolaData *data)
{
    Bola_StartMotion1WithSound(self, data);
    self->position.components.y.parts.units = -256;
    self->velocity.y = 0;
}

/* 0x800F338C */
void Bola_Variant0_LeapAtPlayer(Actor *self)
{
    Player *player = &g_player;
    BolaData *data;
    SceneObject *impact;
    int distance;

    data = (BolaData *)&self->data;
    switch (self->phase) {
        case 0:
            data->status = 0x13;
            data->bobMode = 1;
            self->animation = 0;
            ENTITY_START_PHASE(self, 1);
            return;
        case 1:
            TurnEntityTowardPoint(self, &player->position.coordinates, 128);
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 2);
            }
            return;
        case 2:
            TurnEntityTowardPoint(self, &player->position.coordinates, 128);
            if (self->subPhase == 0) {
                self->animation = 7;
                data->waitTimer = 75;
                self->subPhase = 1;
                return;
            }
            if (data->waitTimer != 0) {
                data->waitTimer--;
            }
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) && data->waitTimer == 0) {
                ENTITY_START_PHASE(self, 3);
            }
            return;
        case 3: {
            EntityPosition *position;
            self->animation = 1;
            data->volleysInARow = 0;
            data->bobMode = 0;
            position = &self->position.coordinates;
            distance = GetDistanceXZ(position, &player->position.coordinates);
            if (distance > 512) {
                self->velocity.z = -512;
                self->velocity.y = CalcArcSpeedY(position, &player->position.coordinates, 512, 64, 1024);
            } else if (distance < 256) {
                self->velocity.z = 0;
                self->velocity.y = -1024;
            } else {
                self->velocity.z = -160;
                self->velocity.y = CalcArcSpeedY(position, &player->position.coordinates, 160, 64, 512);
            }
            ENTITY_START_PHASE(self, 4);
            return;
        }
        case 4:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                self->animation = 2;
                PlaySoundAt(SOUND_BOLA_JUMP, &self->position.coordinates);
                ENTITY_START_PHASE(self, 5);
            }
            return;
        case 5:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 64;
            if (self->velocity.y >= 0) {
                self->animation = 3;
                ENTITY_START_PHASE(self, 6);
                data->status |= BOLA_ARM_ATTACK;
            }
            return;
        case 6: {
            EntityPosition *position;
            if (!(data->contact & 2)) {
                MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
                self->velocity.y += 64;
                if (self->subPhase == 0 && self->position.components.y.parts.units >= -448) {
                    self->animation = 12;
                    self->subPhase = 1;
                }
                return;
            }
            ENTITY_START_PHASE(self, 7);
            self->animation = 5;
            position = &self->position.coordinates;
            StartCameraShakeAt(7680, 768, 512, 4096, position);
            impact = CreateStageObject();
            if (impact != 0) {
                impact->flags = 1;
                impact->spawnFlags |= 2;
                impact->type = 3;
                impact->variant = 9;
                impact->spawn.settings.spawnSetting = 1;
                impact->spawn.settings.spawnSetting2 = 0;
                impact->position.coordinates = *position;
            }
            PlaySoundAt(SOUND_BOLA_LAND, position);
            return;
        }
        case 7:
            if (*(signed char *)&self->animationStatus & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 8);
            }
            return;
        case 8:
            self->animation = 6;
            self->velocity.y = -512;
            self->velocity.z = 256;
            Bola_StartMotion1WithSound(self, data);
            data->ringCountData.ringCount = 0;
            data->status = (data->status & ~BOLA_NO_HIT_SHAPES) | BOLA_HARMLESS;
            ENTITY_START_PHASE(self, 9);
        case 9:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y += 32;
            if (self->velocity.y >= 0) {
                self->velocity.z += 64;
            }
            /* The fade tests brightness 26 through 0 before changing the state. */
            if ((int32_t)(0x1115c0u << data->brightness) < 0) {
                BolaShared_SpawnDustPuff(self, self->rotation.heading + ANGLE_180, 0x10);
                data->ringCountData.ringCount++;
            }
            if (Bola_FadeOutParts(self, data) != 0) {
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
            return;
    }
}

/* 0x800F1BC8 */
void UpdateBola_Variant0(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    PaddedShortVector a;
    PaddedShortVector b;
    EntityStats *stats;
    uint32_t hitOptions;
    uint32_t attackKind;
    uint32_t attack;
    uint32_t noLockOn;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bolaVariant0States[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else if (self->animation != 7) {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 31);
    }
    g_poseParts[1].pitch += self->headPitchData.headPitch;
    UpdateAnimationRootTransform(self);
    data->hitData.hit.flags = 0;
    data->hitData.hit.x = self->previousPosition.x.parts.units;
    data->hitData.hit.z = self->previousPosition.z.parts.units;
    hitOptions = data->status;
    if ((self->flags & ENTITY_VISIBLE) && !(hitOptions & BOLA_NO_HIT_SHAPES)) {
        stats = g_entityStats[self->type];
        a.x = b.x = self->position.components.x.parts.units;
        a.z = b.z = self->position.components.z.parts.units;
        a.y = self->position.components.y.parts.units - 180;
        b.y = self->position.components.y.parts.units - 64;
        attackKind = (hitOptions & BOLA_ARMORED) ? 0x200000 : 0x20000;
        attack = stats->contactDamage;
        if (hitOptions & BOLA_HARMLESS) {
            attackKind = 0x10000;
            attack = 0;
        }
        if (hitOptions & BOLA_NO_LOCK_ON) {
            noLockOn = 1;
        } else {
            noLockOn = 0;
        }
        AddHitCapsule(&a.x, 8, &b.x, 8, &data->hitData.hit,
                      (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | (noLockOn << 19) | 0x1e00, attackKind | attack);
        if (hitOptions & BOLA_ARM_ATTACK) {
            b.x = 0;
            b.y = 16;
            b.z = -48;
            TransformPointByModelPart(self, 3, &b.x, &a.x);
            AddHitSphere(&a.x, &data->armHit, (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | 0x600008,
                         stats->attackDamage | HIT_KNOCKDOWN | HIT_ATTACK | HIT_NO_DANGER_WARNING);
        }
        AddShadow((EntityBody *)self, 96, 256, 0);
    }
}

/* 0x800F170C */
void Bola_MandaRuinsB_Variant2_RunSceneStep(Actor *self)
{
    g_bolaMandaRuinsBVariant2SceneSteps[self->step](self);
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F4AFC */
void Bola_MandaRuinsA_Variant1_RunVariant(Actor *self)
{
    g_bolaMandaRuinsAVariant1Variants[self->variant](self);
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F1FA0 */
void Bola_Variant0_RunVariant(Actor *self)
{
    g_bolaVariant0Variants[self->variant](self);
    if (BOLA_DATA(self)->hitCooldown != 0) {
        BOLA_DATA(self)->hitCooldown = BOLA_DATA(self)->hitCooldown - 1;
    }
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F08C4 */
void Bola_MandaRuinsB_Variant1_RunVariant(Actor *self)
{
    g_bolaMandaRuinsBVariant1Variants[self->variant](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x800F3DAC */
int TurnEntityTowardPoint(Actor *self, const EntityPosition *point, int turnSpeed)
{
    int turnLeft;
    uint32_t heading;
    heading = GetHeadingTo(point, &self->position.coordinates);
    turnLeft = TurnEntityToward((struct EntityBody *)self, heading, turnSpeed);
    return (turnLeft != 0) - 1;
}

/* 0x800F21EC */
void Bola_WaitForAreaSignal(Actor *self)
{
    BolaData *data = BOLA_DATA(self);
    if (self->phase == 0) {
        data->status = 0x4e;
        data->bobMode = 1;
        data->waitTimer = 600;
        self->animation = 4;
        RaiseAreaSignal((int)data->areaSignal, 0x20);
        ENTITY_START_PHASE(self, 1);
        return;
    }
    data->waitTimer--;
    if (data->waitTimer != 0 && (ReadAreaSignal((int)data->areaSignal, 1) & 0x40) == 0) {
        return;
    }
    self->step = 2;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EDA18 */
void Bola_Pokte_RunSceneStep(Actor *self)
{
    g_bolaPokteSceneSteps[self->step](self);
    if ((BOLA_DATA(self)->status & BOLA_NO_STEERING) == 0) {
        BolaShared_SteerTowardTarget(self, (int)self->moveHeading);
    } else {
        LevelBolaTilt(self);
    }
    BolaShared_BobUpAndDown(self);
    BolaShared_MoveWithCollision(self);
    BolaShared_AimPitchAtTarget(self, g_playerUpperBodyPosition);
}

/* 0x80107C90 */
ActorFunc g_bolaMandaRuinsAVariant1Variants[] = {
    Bola_MandaRuinsA_RunAppearSteps,
    Bola_MandaRuinsA_RunDefeatedSceneSteps,
};

/* 0x800F45D4 */
ActorFunc g_bolaPokteSceneSteps[] = {
    Bola_Pokte_AppearInDustRings,
    Bola_Pokte_PlayCue2Animations,
    Bola_Pokte_HideOnCue3,
    Bola_Pokte_ShowThenVanishOnCues,
};

/* 0x800F477C */
uint8_t *BolaShared_FireShotAtPlayerFromOffset(Actor *self, int aimTurn, short *muzzle, int shotKind)
{
    short heading;
    PartPosition *modelPartPosition;
    SceneObject *shot;
    int pitch;
    short target[3];
    LongVector rotatedMuzzle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityBody *player = &g_playerEntity;

    modelPartPosition = GetModelPartPosition(self, 5);
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 3;
        shot->type = 0xe;
        shot->variant = shotKind;
        heading = self->rotation.heading + aimTurn;
        shot->rotation.heading = heading;
        RotateVectorY(&rotatedMuzzle, heading, (int)*muzzle << 4, (int)muzzle[1] << 4, (int)muzzle[2] << 4);
        shot->position.components.x.parts.units = (rotatedMuzzle.x >> 16) + (uint16_t)modelPartPosition->x;
        shot->position.components.y.parts.units = (rotatedMuzzle.y >> 16) + (uint16_t)modelPartPosition->y;
        shot->position.components.z.parts.units = (rotatedMuzzle.z >> 16) + (uint16_t)modelPartPosition->z;
        target[0] = player->position.components.x.parts.units;
        target[1] = (uint16_t)player->position.components.y.parts.units - 150;
        target[2] = player->position.components.z.parts.units;
        pitch = GetPitchToShort(&modelPartPosition->x, target) + ANGLE_180 & ANGLE_MASK;
        if (pitch < ANGLE_180) {
            if (pitch > 256) {
                pitch = 256;
            }
        } else if (pitch < 3840) {
            pitch = -256;
        }
        shot->rotation.pitch = pitch;
    }
    return (uint8_t *)shot;
}
