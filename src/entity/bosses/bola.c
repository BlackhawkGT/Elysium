#include "player.h"
#include "bola_fade_delays.h"
#include "angles.h"
#include "bola_kon.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "barrell_opening_work.h"
#include "barrell_scene.h"
#include "bola_calls.h"
#include "boss_functions.h"
#include "entity_helpers.h"
#include "collision_shape.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"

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

/* 0x800E9DDC */
void Bola_SetTrackOnSceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 2:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                case 27:
                case 77:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    return;
                case 16:
                case 67:
                case 138:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    return;
                case 10:
                    self->animation = 1;
                    return;
                case 40:
                    self->animation = 2;
                    return;
                case 90:
                    self->animation = 3;
                    break;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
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
