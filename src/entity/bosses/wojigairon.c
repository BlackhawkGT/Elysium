#include "actor_animation_status.h"
#include "actor_animation_views.h"
#include "actor_part_flags.h"
#include "angles.h"
#include "boss_functions.h"
#include "boss_master_tables2.h"
#include "callbacks_entity.h"
#include "character_attack_tables.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "life_and_energy.h"
#include "looping_model_collision.h"
#include "map_piece.h"
#include "map_streams.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_transform_views.h"
#include "player.h"
#include "player_data.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "wojigairon.h"
#include "wojigairon_attack_tables.h"
#include "wojigairon_contact_animations.h"
#include "wojigairon_debris.h"
#include "wojigairon_front_stats.h"
#include "wojigairon_movement.h"
#include "wojigairon_return_area.h"
#include "wojigairon_root_angles.h"
#include "wojigairon_side_animations.h"
#include "wojigairon_spark_parts.h"
#include "wojigairon_tables.h"
#include "wojigairon_variant2_states.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

CellArea g_wojigaironReturnArea = { -5, -6, 10, 10 };

uint8_t g_wojigaironFrontModelStatsRows[4] = {
    0,
    0,
    1,
    0,
};

extern int16_t g_wojigaironWaypoints[];

extern ActorFunc g_wojigaironVariant1Steps[];

extern ActorFunc g_wojigaironVariant2Steps[];

uint8_t g_wojigaironSparkParts[8] = {
    1, 2, 3, 4, 6, 7, 9, 10,
};

CellArea g_wojigaironPlayerAreas[9] = {
    { -5, -6, 10, 10 }, { -9, -10, 4, 4 }, { -5, -10, 10, 4 }, { 5, -10, 4, 4 }, { -9, -6, 4, 10 },
    { 5, -6, 4, 10 },   { -9, 4, 4, 4 },   { -5, 4, 10, 4 },   { 5, 4, 4, 4 },
};

/* The pitch speed doubles as a signed sound timer. */
#define WOJIGAIRON_PITCH_TIMER(actor) (*(int16_t *)&(actor)->pitchSpeed)

/* 0x800EB940 */
signed char Wojigairon_SetAnimationFromContact(Actor *self, signed char move, uint8_t startFrame)
{
    uint32_t events;
    WojigaironData *data = WOJIGAIRON_DATA(self);
    events = ACTOR_ANIMATION_DATA(self)->primaryAnimation.state.word;
    if ((events & 0x40000) != 0 && (events & 0x200000) == 0) {
        self->spawn.settings.spawnSetting3 = 47;
        if (move >= 0) {
            self->animation = g_wojigaironContactAnimations[move][0];
            data->animationStartFrame = startFrame;
        }
        return 0;
    }
    if ((events & 0x80000) != 0 && (events & 0x200000) == 0) {
        self->spawn.settings.spawnSetting3 = 0;
        if (move >= 0) {
            self->animation = g_wojigaironContactAnimations[move][1];
            data->animationStartFrame = startFrame;
        }
        return 0;
    }
    return 1;
}

/* 0x800ECD68 */
void Wojigairon_Variant2_Init(Actor *self)
{
    int attached;
    WojigaironData *data = WOJIGAIRON_DATA(self);
    Unit *spawned;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 11;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->previousAnimation = ANIMATION_NONE;
    data->headHitData.partEffects.animationStartFrame = 0;
    self->scale.x = 1152;
    self->scale.y = 1152;
    self->scale.z = 1152;
    self->collisionShape = &g_wojigaironVariant2CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->headHitData.partEffects.holdAnimation = 0;
    data->headHitData.partEffects.unusedStartupByte = 0;
    self->state = 1;
    self->step = 0;
    spawned = CreateStageUnit();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 6;
        spawned->variant = 2;
        spawned->spawn.owner = (EntityBody *)self;
        spawned->phase = 30;
        spawned->subPhase = 0;
        spawned->position.x = 24;
        spawned->position.y = -60;
        spawned->position.z = -54;
        spawned->extra.part = 3;
        WOJIGAIRON_DATA(self)->headHitData.partEffects.effects[0] = (uint8_t *)spawned;
    }
    spawned = CreateStageUnit();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 6;
        spawned->variant = 2;
        spawned->spawn.owner = (EntityBody *)self;
        spawned->phase = 30;
        spawned->subPhase = 0;
        spawned->position.x = -24;
        spawned->position.y = -60;
        spawned->position.z = -54;
        spawned->extra.part = 3;
        data->headHitData.partEffects.effects[1] = (uint8_t *)spawned;
    }
}

/* 0x800ECF14 */
void Wojigairon_Variant2_ActInCutscene(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 8;
                data->headHitData.partEffects.animationStartFrame = 0;
                self->phase = 1;
                self->spawn.settings.spawnSetting = 0;
                return;
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus < 0) &&
                (*(signed char *)&self->spawn.settings.spawnSetting != 0)) {
                *(data->headHitData.partEffects.effects[0] + 9) = 1;
                *(data->headHitData.partEffects.effects[1] + 9) = 1;
                self->phase = 0xff;
                return;
            }
            break;
        case 2:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 9;
                data->headHitData.partEffects.animationStartFrame = 0;
                self->phase = 4;
                return;
            }
            break;
        case 3:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 10;
                data->headHitData.partEffects.animationStartFrame = 0;
                self->phase = 5;
                return;
            }
            break;
        case 4:
            if (self->animationFrame == 15) {
                StartCameraShakeAt(24576, 1024, 256, 4096, &self->position.coordinates);
                self->phase = 0xff;
                PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            if (self->animationFrame == 21) {
                StartCameraShakeAt(24576, 1024, 256, 4096, &self->position.coordinates);
                self->phase = 0xff;
                PlaySoundAt(0x14c, &self->position.coordinates);
            }
    }
}

/* 0x800EB29C */
void Wojigairon_CloseRangeAttack(Actor *self)
{
    short soundTimer;
    WojigaironData *data = (WojigaironData *)&self->data;
    soundTimer = self->pitchSpeed;
    if (soundTimer == 0) {
        PlaySoundAt(SOUND_WOJIGAIRON_CLOSE_RANGE_ATTACK, &self->position.coordinates);
#if MML2_REGION_US
        self->pitchSpeed--;
#endif
    } else {
        /* The US timer stops at -1. */
#if MML2_REGION_US
        if (soundTimer > 0)
#endif
        {
            self->pitchSpeed = soundTimer - 1;
        }
    }
    switch (self->phase) {
        case 0:
            if (*(signed char *)&self->animationStatus < 0) {
                if (self->animation == 21) {
                    self->animation = 22;
                    data->animationStartFrame = 0;
                } else {
                    self->animation = 24;
                    data->animationStartFrame = 0;
                }
                self->phase = 1;
            }
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus < 0)) {
                self->animation = 11;
                data->animationStartFrame = 0;
                self->step = 5;
                self->phase = 2;
                self->subPhase = 0;
                break;
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}

/* 0x800EBE24 */
uint8_t Wojigairon_GetTurnStartFrame(Actor *self)
{
    short heading;
    int playerHeading;
    heading = self->rotation.heading;
    playerHeading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    TurnEntityToward((struct EntityBody *)self, playerHeading, 8);
    if (heading - self->rotation.heading > 0) {
        self->rotation.heading = heading;
        return 47;
    }
    self->rotation.heading = heading;
    return 0;
}

/* 0x800EC81C */
void Wojigairon_Variant1_Init(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    int attached;
    uint8_t *animation = &self->animation;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    (*animation) = 0;
    self->previousAnimation = ANIMATION_NONE;
    data->headHitData.small.animationStartFrame = 0;
    self->scale.x = 1152;
    self->scale.y = 1152;
    self->scale.z = 1152;
    self->collisionShape = &g_wojigaironWindowsCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->headHitData.small.flags = 1;
    data->headHitData.small.timer = 0;
    self->state = 1;
    self->step = 0;
}

/* 0x800F04C0 */
uint8_t Wojigairon_PickAnimationBySide(Actor *self, uint8_t move, uint8_t startFrame)
{
    WojigaironData *data;
    data = WOJIGAIRON_DATA(self);
    if ((self->animationEvents & 4) != 0) {
        self->animation = g_wojigaironSideAnimations[move][0];
        data->headHitData.windows.animationStartFrame = startFrame;
        return 0;
    }
    if ((self->animationEvents & 8) != 0) {
        self->animation = g_wojigaironSideAnimations[move][1];
        data->headHitData.windows.animationStartFrame = startFrame;
        return 0;
    }
    return 1;
}

/* 0x800EB904 */
signed char Wojigairon_IsTargetBehind(Actor *self, const EntityPosition *target, int unusedThreshold)
{
    short angle;
    (void)unusedThreshold;
    angle = GetHeadingTo(&self->position.coordinates, target);
    angle -= self->rotation.heading;
    angle += ANGLE_360 - 1920;
    angle &= ANGLE_MASK;
    if (angle <= 256)
        return 1;
    return 0;
}

/* 0x800EC3F8 */
void Wojigairon_AimPitchAtPlayer(Actor *self)
{
    uint32_t pitch;
    int turn;
    short targetPitch;
    struct {
        PaddedShortVector point;
        PaddedShortVector aimFrom;
    } points;
    Player *player;
    points.point.x = 0;
    points.point.y = 0;
    points.point.z = -256;
    TransformPointByModelPart(self, 3, &points.point, &points.aimFrom);
    player = &g_player;
    points.point.x = player->position.components.x.parts.units;
    points.point.y = player->position.components.y.parts.units;
    points.point.z = player->position.components.z.parts.units;
    pitch = GetPitchToShort(&points.aimFrom.x, &points.point.x);
    targetPitch = (short)pitch + ANGLE_180;
    turn = ShortestAngleDelta12(self->moveHeading, targetPitch);
    if ((short)turn + 32 > 64) {
        if ((short)turn > 0) {
            self->moveHeading += 32;
        } else {
            self->moveHeading -= 32;
        }
    } else {
        self->moveHeading = targetPitch;
    }
    turn = ShortestAngleDelta12(0, self->moveHeading);
    if (512 < (short)turn) {
        self->moveHeading = ANGLE_45;
        return;
    }
    if ((short)turn < -512) {
        self->moveHeading = -ANGLE_45;
    }
}

/* 0x800EF164 */
void UpdateWojigairon_SaulKadaWindows_Variant2(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_wojigaironWindowsStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->headHitData.windows.flags & WOJIGAIRON_HOLD_ANIMATION) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation,
                                 (uint32_t)data->headHitData.windows.animationStartFrame);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800EC714 */
void UpdateWojigairon_Variant1(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_wojigaironVariant1States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->headHitData.small.flags & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation,
                                 (uint32_t)data->headHitData.small.animationStartFrame);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800ECC60 */
void UpdateWojigairon_Variant2(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_wojigaironVariant2States[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->headHitData.partEffects.holdAnimation & 1) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation,
                                 (uint32_t)data->headHitData.partEffects.animationStartFrame);
    }
    UpdateAnimationRootTransform(self);
}

/* 0x800E9DB0 */
void UpdateLoopingAnimatedModel(Actor *self)
{
    uint8_t animation;
    int attached;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_loopingAnimatedModelCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        animation = self->spawn.settings.spawnSetting;
        ENTITY_START_STATE(self, 1);
        self->animation = animation;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 1;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((uint32_t)self->animation != (int)(signed char)self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (int)(signed char)self->spawn.settings.spawnSetting2);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

void UpdateLoopingAnimatedModel_FlutterA(Actor *self)
{
    uint8_t animation;
    int attached;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_flutterALoopingAnimatedModelCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        animation = self->spawn.settings.spawnSetting;
        ENTITY_START_STATE(self, 1);
        self->animation = animation;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 1;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((uint32_t)self->animation != (int)(signed char)self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (int)(signed char)self->spawn.settings.spawnSetting2);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

void UpdateLoopingAnimatedModel_Stage46(Actor *self)
{
    uint8_t animation;
    int attached;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_stage46LoopingAnimatedModelCollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        animation = self->spawn.settings.spawnSetting;
        ENTITY_START_STATE(self, 1);
        self->animation = animation;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 1;
    }
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((uint32_t)self->animation != (int)(signed char)self->spawn.settings.spawnSetting) {
            self->animation = self->spawn.settings.spawnSetting;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              (int)(signed char)self->spawn.settings.spawnSetting2);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E77BC */
void UpdateWojigairon(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    ModelRootAngles *rootAngles;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_wojigaironStates[self->state](self);
    if (self->animation == self->previousAnimation) {
        if ((data->status & WOJIGAIRON_HOLD_ANIMATION) == 0) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            ProcessPrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, (uint32_t)data->animationStartFrame);
    }
    rootAngles = g_modelRootAngles;
    rootAngles->heading += self->moveHeading;
    rootAngles->headTurn += data->headTurn;
    UpdateAnimationRootTransform(self);
}

/* 0x800EBCA8 */
void Wojigairon_SpawnFireBreath(Actor *self)
{
    Model *child;
    ResidualVector ahead;
    child = CreateStageModel();
    if (child != 0) {
        child->flags = 1;
        child->type = 0x3c;
        child->subtype = 0;
        child->variant = 0;
        child->statsRow = 0;
        ahead = MakeHeadingVectorXZ(self->rotation.heading, 640);
        child->position.components.x.parts.units = self->position.components.x.parts.units + (int16_t)ahead.x;
        child->position.components.y.parts.units = self->position.components.y.parts.units;
        child->position.components.z.parts.units = self->position.components.z.parts.units + (int16_t)ahead.z;
        child->rotation.heading = self->rotation.heading;
        child->rotation.roll = 0;
        child->rotation.pitch = 0;
        if (self->statsRow != 0) {
            child->spawn.settings.spawnSetting2 =
                g_entityStats[self->type][g_wojigaironFrontModelStatsRows[self->statsRow] * 2 + 1]
                    .hitRadiusData.hitRadius;
        } else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0) {
            child->spawn.settings.spawnSetting2 =
                g_entityStats[self->type][g_wojigaironFrontModelStatsRows[self->statsRow] * 2].hitRadiusData.hitRadius;
        } else {
            child->spawn.settings.spawnSetting2 =
                g_entityStats[self->type][g_wojigaironFrontModelStatsRows[self->statsRow] * 2 + 1]
                    .hitRadiusData.hitRadius;
        }
        *(MatrixCopy *)&child->matrix = *(MatrixCopy *)&self->matrix;
    }
}

/* 0x800E9F28 */
void Wojigairon_PoundDebrisOntoPlayer(Actor *self)
{
    char phase;
    Model *debris;
    Player *player;
    WojigaironData *data = (WojigaironData *)&self->data;
    phase = self->phase;
    switch ((uint8_t)phase) {
        case 0:
            if ((self->animationEvents & 0x20) != 0) {
                StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 4096, 128);
                PlaySoundAt(SOUND_WOJIGAIRON_GROUND_POUND, &self->position.coordinates);
            }
            if (*(signed char *)&self->animationStatus < 0) {
                data->timer = 5;
                data->debrisRounds = 15;
                self->phase++;
            }
            break;
        case 1:
            if (data->debrisRounds == 0) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                self->animation = 37;
                data->animationStartFrame = 0;
                self->phase++;
                break;
            }
            if (data->timer == 0) {
                debris = CreateStageModel();
                if (debris != 0) {
                    player = &g_player;
                    debris->flags = 1;
                    debris->type = 0x3b;
                    debris->spawnFlags |= 2;
                    debris->subtype = 1;
                    debris->variant = 0;
                    debris->statsRow = 0;
                    debris->rotation.roll = 0;
                    debris->rotation.pitch = 0;
                    debris->rotation.heading = ANGLE_180;
                    debris->position.components.x.parts.units =
                        ((uint16_t)NEXT_RANDOM2() & 0x3ff) + player->position.components.x.parts.units - 511;
                    debris->position.components.y.parts.units = -2048;
                    debris->position.components.z.parts.units =
                        ((uint16_t)NEXT_RANDOM2() & 0x3ff) + player->position.components.z.parts.units - 511;
                }
                data->timer = 5;
                data->debrisRounds--;
                break;
            }
            data->timer--;
            break;
        case 2:
            if ((*(signed char *)&self->animationStatus < 0)) {
                self->animation = 0;
                data->animationStartFrame = 0;
                self->step = 0;
                self->phase = 6;
                self->subPhase = 0;
                break;
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}

/* 0x800E91A0 */
void Wojigairon_BreatheFireAndBackAway(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;
    Model *debris;
    uint16_t random;
    signed char i;
    struct {
        PaddedShortVector partPoint;
        PaddedShortVector spot;
    } points;

    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
            } else if ((self->animationEvents & 0x20) != 0) {
                StartCameraShakeAt(24576, 1024, 256, 4096, &self->position.coordinates);
                Wojigairon_SpawnFireBreath(self);
                PlaySoundAt(SOUND_WOJIGAIRON_FIRE_BREATH, &self->position.coordinates);
            }
            break;
        case 1:
            if (data->timer == 0) {
                self->animation = 26;
                data->animationStartFrame = 0;
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -7488);
                self->phase++;
            } else {
                data->timer--;
                if (self->statsRow != 2 && (g_frameCounter & 3) == 0) {
                    for (i = 0; i < 3; i++) {
                        debris = CreateStageModel();
                        if (debris != 0) {
                            debris->flags = 1;
                            debris->type = 0x3b;
                            debris->subtype = 1;
                            debris->variant = 0;
                            debris->statsRow = 0;
                            debris->spawn.settings.spawnSetting = 1;
                            debris->rotation.roll = 0;
                            debris->rotation.pitch = 0;
                            debris->rotation.heading = ANGLE_180;
                            points.partPoint.x = 0;
                            points.partPoint.y = 16;
                            points.partPoint.z = -64;
                            TransformPointByModelPart(self, 3, &points.partPoint, &points.spot);
                            random = (uint16_t)NEXT_RANDOM2();
                            debris->position.components.x.parts.units = (random & 0x1fff) + points.spot.x - 2047;
                            debris->position.components.y.parts.units = -2048;
                            random = (uint16_t)NEXT_RANDOM2();
                            debris->position.components.z.parts.units = (random & 0x1fff) + points.spot.z - 2047;
                            debris->velocity.z = 0;
                            debris->velocity.x = 0;
                        }
                    }
                }
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if ((data->status & WOJIGAIRON_LIFE_RAN_OUT) == 0) {
                    self->animation = 15;
                    data->animationStartFrame = 0;
                    self->phase++;
                } else {
                    self->step = 2;
                    self->phase = 0;
                }
            }
            break;
        case 3:
            if ((signed char)self->animationStatus < 0) {
                if (IsInCellArea(&g_player.position.coordinates, &g_wojigaironReturnArea)) {
                    self->step = 0;
                    self->phase = 2;
                    self->subPhase = 0;
                    self->animation = 0;
                    data->animationStartFrame = 0;
                } else {
                    self->step = 0;
                    self->phase = 6;
                    self->subPhase = 0;
                    self->animation = 0;
                    data->animationStartFrame = 0;
                }
            } else if (self->subPhase != 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, 288);
            } else if ((self->animationEvents & 0x10) != 0) {
                self->subPhase = 1;
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}

/* 0x800EC918 */
void Wojigairon_Variant1_ActInCutscene(Actor *self)
{
    Unit *spawned;
    WojigaironData *data = (WojigaironData *)&self->data;
    switch (self->phase) {
        case 0:
            self->animation = 39;
            data->headHitData.small.animationStartFrame = 0;
            *(uint8_t *)data = *(uint8_t *)data & 0xfe;
            self->phase = *(signed char *)&self->phase + 1;
            break;
        case 1:
            if ((self->animationEvents & 0x20) != 0) {
                *(uint8_t *)data = *(uint8_t *)data | 2;
                data->headHitData.small.timer = 30;
                StartCameraShake(CAMERA_SHAKE_FORCE, 8192, 0);
                PlaySoundAt(SOUND_WOJIGAIRON_FIRE_BREATH, &self->position.coordinates);
            }
            break;
        case 2:
            self->animation = 26;
            data->headHitData.small.animationStartFrame = 0;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -8160);
            self->phase = 3;
            break;
        case 3:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 11;
                data->headHitData.small.animationStartFrame = 0;
                self->phase = 1;
            }
            break;
        case 4:
            if (*(signed char *)&self->animationStatus < 0) {
                self->animation = 32;
                data->headHitData.small.animationStartFrame = 0;
                PlaySoundAt(0x150, &self->position.coordinates);
                self->phase = 5;
                data->headHitData.small.timer = 90;
                self->spawn.settings.spawnSetting = 1;
                spawned = CreateStageUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 6;
                    spawned->variant = 0;
                    spawned->spawn.owner = (EntityBody *)self;
                    spawned->phase = 40;
                    spawned->subPhase = 0;
                    spawned->position.x = 64;
                    spawned->position.y = -12;
                    spawned->position.z = -13;
                    spawned->extra.part = 3;
                }
                spawned = CreateStageUnit();
                if (spawned != 0) {
                    spawned->flags = 1;
                    spawned->type = 6;
                    spawned->variant = 0;
                    spawned->spawn.owner = (EntityBody *)self;
                    spawned->phase = 40;
                    spawned->subPhase = 0;
                    spawned->position.x = -64;
                    spawned->position.y = -12;
                    spawned->position.z = -13;
                    spawned->extra.part = 3;
                }
            }
            break;
        case 5:
            if (*(signed char *)&self->animationStatus < 0) {
                if ((signed char)data->headHitData.small.timer != 0) {
                    --*(signed char *)&data->headHitData.small.timer;
                } else {
                    self->animation = 40;
                    data->headHitData.small.animationStartFrame = 0;
                    self->phase = 6;
                    self->subPhase = 0;
                }
            } else if ((self->animationEvents & 0x40) != 0) {
                *(signed char *)&self->parts[4].display |= PART_HIDDEN;
                *(signed char *)&self->parts[5].display |= PART_HIDDEN;
            }
            break;
        case 6:
            if (*(signed char *)&self->animationStatus < 0) {
                *(uint8_t *)data = *(uint8_t *)data & 0xfe;
                self->phase = 1;
            } else if (((signed char)self->animationEvents & 0x80) != 0) {
                if (self->subPhase == 0) {
                    self->subPhase++;
                    self->parts[4].display &= ~PART_HIDDEN;
                } else {
                    self->parts[5].display &= ~PART_HIDDEN;
                }
            }
    }
    if ((*(uint8_t *)data & 2) != 0) {
        if ((signed char)data->headHitData.small.timer != 0) {
            --*(signed char *)&data->headHitData.small.timer;
            return;
        }
        StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
    }
}

/* The saved position is one complete object. */
/* 0x800EC630 */
void Wojigairon_SetPositionAndSpawnFlameTrail(Actor *self, short *position)
{
    EntityPosition saved;
    short y;
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0 && self->statsRow != 2) {
        saved = self->position.coordinates;
        self->position.components.x.parts.units = position[0];
        self->position.components.y.parts.units = position[1];
        y = self->position.coordinates.y.value >> 16;
        self->position.components.z.parts.units = position[2];
        if (y > -74) {
            if (GetEntityFloorHeight(self) >= 16) {
                position[1] = 16;
                if ((g_frameCounter & 7) == 0) {
                    SpawnFlameTrail((EntityBody *)self, 1, position);
                }
            }
        }
        self->position.coordinates = saved;
    }
}

/* 0x800EB9D8 */
void Wojigairon_SetAnimationAndMove(Actor *self, uint8_t animation, short distance, uint8_t startFrame)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    WojigaironData *data = WOJIGAIRON_DATA(self);
    if (animation != 0xff) {
        self->animation = animation;
        data->animationStartFrame = startFrame;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, distance);
}

/* 0x800F0534 */
void Wojigairon_SaulKadaWindows_SetAnimationAndMove(Actor *self, uint8_t animation, short distance, uint8_t startFrame)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    if (animation != 0xff) {
        self->animation = animation;
        data->headHitData.windows.animationStartFrame = startFrame;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, distance);
}

/* 0x800EC504 */
void Wojigairon_EaseRotationToZero(Actor *self)
{
    WojigaironData *data;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    data = WOJIGAIRON_DATA(self);
    if (self->moveHeading > ANGLE_360) {
        self->moveHeading -= 32;
    } else {
        self->moveHeading = 0;
    }
    if (data->headTurn > 0) {
        data->headTurn -= 32;
        if (data->headTurn <= 0) {
            data->headTurn = 0;
        }
    } else if (data->headTurn < 0) {
        data->headTurn += 32;
        if (data->headTurn >= 0) {
            data->headTurn = 0;
        }
    }
}

/* 0x800EBA1C */
signed char Wojigairon_FindNearestPoint(Actor *self)
{
    PaddedShortVector point;
    PaddedShortVector partPosition;
    signed char i;
    signed char best;
    int distance;
    int nearest;
    point.x = 0;
    point.y = 16;
    point.z = -64;
    TransformPointByModelPart(self, 3, &point, &partPosition);
    nearest = 32767;
    best = 0;
    partPosition.y = 0;
    for (i = 0; i < 11; i++) {
        point.x = g_wojigaironWaypoints[i * 2];
        point.z = g_wojigaironWaypoints[i * 2 + 1];
        distance = GetDistanceXZShort(&partPosition.x, &point.x);
        if (nearest > distance) {
            nearest = distance;
            best = i;
        }
    }
    return best;
}

/* 0x800E78F0 */
void Wojigairon_Init(Actor *self)
{
    short life;
    int attached;
    SmallEntity *companion;
    WojigaironData *data = WOJIGAIRON_DATA(self);
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->scale.x = 1152;
    self->scale.y = 1152;
    self->scale.z = 1152;
    self->collisionShape = &g_wojigaironCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ACTOR_DATA(self)->velocity.xy = 0;
    ACTOR_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->headHitData.head.headHit.flags = 0;
    data->headHitData.head.bodyHit = 0;
    data->status = 0;
    data->debrisRounds = 0;
    data->shotTimer = 0;
    data->headTurn = 0;
    data->damageCooldown = 0;
    self->state = 1;
    /* Each stats row has two sets of stats, one for before the boss fight is won and one for after. */
    if (self->statsRow != 0) {
        self->step = 5;
        self->animation = 2;
        data->animationStartFrame = 0;
        self->previousAnimation = ANIMATION_NONE;
        life = g_entityStats[self->type][g_wojigaironStatsRows[self->statsRow] * 2 + 1].life << 5;
        self->maxLife = life;
        self->life = life;
        ShowTopLifeGauge((struct EntityBody *)self, 1, 5, 0x2222aa);
    } else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0) {
        self->step = 0;
        self->animation = 1;
        data->animationStartFrame = 0;
        self->previousAnimation = ANIMATION_NONE;
        life = g_entityStats[self->type][g_wojigaironStatsRows[self->statsRow] * 2].life << 5;
        self->maxLife = life;
        self->life = life;
    } else {
        self->step = 5;
        self->animation = 2;
        data->animationStartFrame = 0;
        self->previousAnimation = ANIMATION_NONE;
        life = g_entityStats[self->type][g_wojigaironStatsRows[self->statsRow] * 2 + 1].life << 5;
        self->maxLife = life;
        self->life = life;
        ShowTopLifeGauge((struct EntityBody *)self, 1, 5, 0x2222aa);
    }
    companion = CreateSmallEntity();
    data->companion = companion;
    companion->type = 0;
    data->companion->spawnFlags |= 4;
    data->companion->spawn.owner = (EntityBody *)self;
}

/* 0x800E8314 */
void Wojigairon_StompTowardPlayer(Actor *self)
{
    WojigaironData *data;
    Unit *unit;
    EntityPosition spot;
    PaddedShortVector footPoint;
    PaddedShortVector footPosition;
    int heading;
    data = WOJIGAIRON_DATA(self);
    switch (self->phase) {
        case 0:
            if (self->animationEvents & 1) {
                data->timer = 4;
                data->status |= WOJIGAIRON_HOLD_ANIMATION;
                self->phase++;
                break;
            }
            if ((data->status & WOJIGAIRON_LIFE_RAN_OUT) && Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                self->phase = 4;
                self->spawn.settings.spawnSetting = 5;
                self->spawn.settings.spawnSetting2 = 0x10;
                self->spawn.settings.spawnSetting4 = 0;
                self->spawn.settings.spawnSetting3 = 0;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironArenaCells)) {
                if (self->animationEvents & 2)
                    break;
                if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                    if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                        if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                            Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                            self->phase = 4;
                            self->spawn.settings.spawnSetting = 2;
                            self->spawn.settings.spawnSetting2 = 0x26;
                            self->spawn.settings.spawnSetting4 = 0;
                            self->spawn.settings.spawnSetting3 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    } else if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                        Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                        self->phase = 13;
                        self->spawn.settings.spawnSetting = 10;
                        self->spawn.settings.spawnSetting2 = 0x29;
                        self->spawn.settings.spawnSetting3 = Wojigairon_GetTurnStartFrame(self);
                        self->spawn.settings.spawnSetting4 = 0;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        break;
                    }
                }
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 8);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -178);
                break;
            }
            spot = PickPointForPlayerArea();
            if (self->animationEvents & 2)
                break;
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                        Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                        self->phase = 4;
                        self->spawn.settings.spawnSetting = 2;
                        self->spawn.settings.spawnSetting2 = 0x26;
                        self->spawn.settings.spawnSetting4 = 0;
                        self->spawn.settings.spawnSetting3 = 0;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        break;
                    }
                } else if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                    Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                    self->phase = 13;
                    self->spawn.settings.spawnSetting = 10;
                    self->spawn.settings.spawnSetting2 = 0x29;
                    self->spawn.settings.spawnSetting4 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
            }
            if (GetDistanceXZ(&spot, &self->position.coordinates) < 768) {
                if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                    Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                    self->phase = 13;
                    self->spawn.settings.spawnSetting = 10;
                    self->spawn.settings.spawnSetting2 = 0x29;
                    self->spawn.settings.spawnSetting4 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                break;
            }
            heading = GetHeadingTo(&spot, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 16);
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -178);
            break;
        case 1:
        case 8:
            if (data->timer == 0) {
                self->phase--;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
            } else {
                data->timer--;
            }
            break;
        case 2:
            if (data->status & WOJIGAIRON_LIFE_RAN_OUT) {
                self->phase = 12;
                break;
            }
            if ((uint32_t)GetDistance3D(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0) {
                    if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 10;
                        self->animation = 41;
                        data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    }
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                }
                break;
            }
            if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                self->phase = 6;
                break;
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 10;
                self->animation = 41;
                data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            break;
        case 13:
            if ((signed char)self->spawn.settings.spawnSetting2 == 0x29 &&
                (signed char)self->spawn.settings.spawnSetting3 != Wojigairon_GetTurnStartFrame(self)) {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 8);
            }
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) >= 0)
                break;
            if ((signed char)self->spawn.settings.spawnSetting2 == 0x26) {
                self->step = 1;
                self->phase = 0;
                self->subPhase = 0;
            } else {
                self->phase = self->spawn.settings.spawnSetting;
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting4 != 0) {
                Wojigairon_SetAnimationAndMove(self, self->spawn.settings.spawnSetting2,
                                               -(signed char)self->spawn.settings.spawnSetting4 * 16,
                                               self->spawn.settings.spawnSetting3);
                break;
            }
            if (self->phase == 13) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0) {
                    if ((signed char)self->spawn.settings.spawnSetting2 != self->animation) {
                        self->animation = self->spawn.settings.spawnSetting2;
                        data->animationStartFrame = self->spawn.settings.spawnSetting3;
                    }
                } else {
                    self->phase = 6;
                }
                break;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != self->animation) {
                self->animation = self->spawn.settings.spawnSetting2;
                data->animationStartFrame = self->spawn.settings.spawnSetting3;
            }
            break;
        case 5:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->step = 2;
                self->phase = 0;
                self->subPhase = 0;
            } else if (self->subPhase != 0) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -352);
            } else if (self->animationEvents & 0x10) {
                self->subPhase = 1;
            }
            break;
        case 6:
            if ((data->status & WOJIGAIRON_LIFE_RAN_OUT) && ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 5;
                self->animation = 16;
                data->animationStartFrame = 0;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            Wojigairon_SpawnShotAtPlayer(self);
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironArenaCells)) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                        Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                        Wojigairon_ChooseNextAction(self);
                        break;
                    }
                } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 10;
                    self->animation = 41;
                    data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                    self->phase = 4;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 1;
                    self->spawn.settings.spawnSetting3 = 0;
                    self->spawn.settings.spawnSetting4 = 64;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                break;
            }
            if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) &&
                GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                Wojigairon_ChooseNextAction(self);
                break;
            }
            spot = PickPointForPlayerArea();
            if (GetDistanceXZ(&spot, &self->position.coordinates) > 1536) {
                if (Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                    self->phase = 4;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 1;
                    self->spawn.settings.spawnSetting3 = 0;
                    self->spawn.settings.spawnSetting4 = 64;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                break;
            }
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) >= 3072 &&
                Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    self->step = 3;
                    self->phase = 0;
                    self->subPhase = 0;
                }
            } else {
                if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 10;
                    self->animation = 41;
                    data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                }
            }
            break;
        case 7:
            if (self->animationEvents & 1) {
                data->timer = 4;
                data->status |= WOJIGAIRON_HOLD_ANIMATION;
                ++self->phase;
                break;
            }
            if ((data->status & WOJIGAIRON_LIFE_RAN_OUT) && Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                self->phase = 4;
                self->spawn.settings.spawnSetting = 5;
                self->spawn.settings.spawnSetting2 = 0x10;
                self->spawn.settings.spawnSetting4 = 0;
                self->spawn.settings.spawnSetting3 = 0;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironArenaCells)) {
                self->phase = 6;
                self->subPhase = 0;
                break;
            }
            spot = PickPointForPlayerArea();
            if (self->animationEvents & 2)
                break;
            heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 16);
            if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0)
                break;
            if (GetDistanceXZ(&spot, &self->position.coordinates) < 1536) {
                if (Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                    Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                    self->phase = 4;
                    self->spawn.settings.spawnSetting = 6;
                    self->spawn.settings.spawnSetting2 = self->animation;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->spawn.settings.spawnSetting3 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                break;
            }
            self->phase = 0;
            self->subPhase = 0;
            break;
        case 9:
            self->phase = 4;
            self->spawn.settings.spawnSetting = 10;
            self->spawn.settings.spawnSetting2 = 0x29;
            self->spawn.settings.spawnSetting3 = 1;
            self->spawn.settings.spawnSetting4 = 64;
            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
            break;
        case 10:
            if ((data->status & WOJIGAIRON_LIFE_RAN_OUT) && Wojigairon_SetAnimationFromContact(self, 4, 0) == 0) {
                self->phase = 5;
                self->animation = 16;
                data->animationStartFrame = 0;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            if ((self->animationEvents & 2) == 0) {
                heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 12);
            }
            if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0)
                break;
            if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                }
                break;
            }
            if ((self->animationEvents & 4) && (self->animationEvents & 0x20) == 0) {
                self->phase = 6;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            if ((self->animationEvents & 8) && (self->animationEvents & 0x20) == 0) {
                self->phase = 6;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            break;
        case 11:
            spot.x.parts.units = -256;
            spot.z.parts.units = -256;
            spot.y.parts.units = g_player.position.components.y.parts.units;
            if (self->animationEvents & 2)
                break;
            if (Wojigairon_IsTargetBehind(self, &spot, 0x80)) {
                MoveEntityLocal((struct EntityBody *)self, 0, 0, -178);
                if (IsInCellArea(&self->position.coordinates, g_wojigaironArenaCells) &&
                    Wojigairon_SetAnimationFromContact(self, 0, 0) == 0) {
                    Wojigairon_SetAnimationAndMove(self, 0xff, -1584, 0);
                    self->phase = 4;
                    self->spawn.settings.spawnSetting = 6;
                    self->spawn.settings.spawnSetting2 = self->animation;
                    self->spawn.settings.spawnSetting4 = 0;
                    self->spawn.settings.spawnSetting3 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                break;
            }
            heading = GetHeadingTo(&spot, &self->position.coordinates);
            TurnEntityToward((struct EntityBody *)self, heading, 16);
            break;
        case 12:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 5;
                self->animation = 16;
                data->animationStartFrame = 0;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            break;
    }
    if (self->phase != 11 && (data->status & WOJIGAIRON_LIFE_RAN_OUT) == 0 &&
        IsInCellArea(&self->position.coordinates, g_wojigaironArenaCells) == 0) {
        self->position.coordinates = self->previousPosition;
    }
    if (self->animationEvents & 0x20) {
        StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
        if (self->animationEvents & 4) {
            footPoint.x = 0;
            footPoint.y = 64;
            footPoint.z = -96;
            TransformPointByModelPart(self, 14, &footPoint, &footPosition);
        } else {
            footPoint.x = 0;
            footPoint.y = 64;
            footPoint.z = -96;
            TransformPointByModelPart(self, 17, &footPoint, &footPosition);
        }
        unit = CreateCommonUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->spawnFlags |= SPAWN_LATE_UPDATE;
            unit->type = 7;
            unit->position.x = footPosition.x;
            unit->position.y = 0;
            unit->position.z = footPosition.z;
            unit->spawn.values.spawnValue = 512;
            unit->spawn.settings.spawnSetting3 = 0x10;
            unit->spawn.settings.spawnSetting4 = 0;
        }
        PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
    }
    Wojigairon_AimPitchAtPlayer(self);
    Wojigairon_TurnHeadTowardPlayer(self);
}

/* 0x800F0578 */
void Wojigairon_SpawnModelsAtMapPiece(Actor *self)
{
    Model *shard;
    Model *spawned;
    uint32_t cellInfo;
    MapPiece *piece;
    MapPieceDef *pieceType;
    signed char i;
    int height;
    int width;
    short piecePoint[4];

    if (self->subPhase == 0) {
        cellInfo = g_mapCells[68 - g_mapCellMinX + g_mapCellCountX * (64 - g_mapCellMinZ)].attribute;
    } else {
        cellInfo = g_mapCells[60 - g_mapCellMinX + g_mapCellCountX * (64 - g_mapCellMinZ)].attribute;
    }
    piece = &g_mapPieces->pieces[cellInfo & MAP_ATTR_PIECE_MASK];
    pieceType = MAP_PIECE_DEF(piece->def);
    GetMapPiecePointPosition(piece, pieceType, piecePoint, &width, &height);
    for (i = 0; i < 16; i++) {
        shard = CreateCommonModel();
        if (shard != 0) {
            shard->flags = 1;
            shard->type = 0xc;
            shard->variant = pieceType->breakEffect & 0xf;
            shard->spawnFlags |= SPAWN_LATE_UPDATE;
            shard->position.components.x.parts.units = piecePoint[0] - g_wojigaironShardSpread[i * 2];
            shard->position.components.y.parts.units = piecePoint[1] - g_wojigaironShardSpread[i * 2 + 1];
            shard->position.components.z.parts.units = piecePoint[2];
            shard->spawn.pieceDefinition = pieceType;
            spawned = CreateStageModel();
            if (spawned != 0) {
                spawned->flags = 1;
                spawned->type = 3;
                spawned->variant = 10;
                spawned->spawnFlags |= 2;
                spawned->position.components.x.parts.units = shard->position.components.x.parts.units;
                spawned->position.components.y.parts.units = shard->position.components.y.parts.units;
                spawned->position.components.z.parts.units = shard->position.components.z.parts.units;
                spawned->spawn.settings.spawnSetting = 0;
                spawned->spawn.settings.spawnSetting2 = 0;
                spawned->spawn.values.spawnValue2 = 1;
            }
        }
    }
}

/* 0x800EFF84 */
void Wojigairon_SaulKadaWindows_Variant2_SmashWindow(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                if (self->subPhase == 0) {
                    self->animation = 65;
                } else {
                    self->animation = 68;
                }
                data->headHitData.windows.animationStartFrame = 0;
                self->phase++;
                data->headHitData.windows.timer = 60;
                return;
            }
            if (self->animationFrame == 15) {
                if (!(data->headHitData.windows.flags & WOJIGAIRON_HOLD_ANIMATION)) {
                    data->headHitData.windows.flags |= WOJIGAIRON_HOLD_ANIMATION;
                    data->headHitData.windows.timer = 8;
                } else if (data->headHitData.windows.timer != 0) {
                    data->headHitData.windows.timer--;
                } else {
                    data->headHitData.windows.flags &= ~WOJIGAIRON_HOLD_ANIMATION;
                }
            }
            if (self->animationFrame >= 16 && self->animationFrame < 36) {
                if (self->subPhase == 0) {
                    self->rotation.heading -= 51;
                } else {
                    self->rotation.heading += 51;
                }
                return;
            }
            if (self->animationFrame == 36) {
                self->rotation.heading = ANGLE_180;
                return;
            }
            if (self->animationFrame == 52) {
                if (self->subPhase == 0) {
                    if (!(data->headHitData.windows.flags & WOJIGAIRON_SMASHED_WINDOW_A)) {
                        if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_A_SMASHED) == 0) {
                            SetMapPieceState(
                                g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (68 - g_mapCellMinX)].attribute, 1);
                            Wojigairon_SpawnModelsAtMapPiece(self);
                            SetGameFlag(FLAG_SAUL_KADA_RUINS_WINDOW_A_SMASHED);
                            PlaySoundAt(SOUND_SAUL_KADA_WINDOW_SMASH, &self->position.coordinates);
                        }
                        data->headHitData.windows.flags |= WOJIGAIRON_SMASHED_WINDOW_A;
                    }
                } else if (!(data->headHitData.windows.flags & WOJIGAIRON_SMASHED_WINDOW_B)) {
                    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_WINDOW_B_SMASHED) == 0) {
                        SetMapPieceState(
                            g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (60 - g_mapCellMinX)].attribute, 1);
                        Wojigairon_SpawnModelsAtMapPiece(self);
                        SetGameFlag(FLAG_SAUL_KADA_RUINS_WINDOW_B_SMASHED);
                        PlaySoundAt(SOUND_SAUL_KADA_WINDOW_SMASH, &self->position.coordinates);
                    }
                    data->headHitData.windows.flags |= WOJIGAIRON_SMASHED_WINDOW_B;
                }
            }
            return;
        case 1:
            if (data->headHitData.windows.timer != 0) {
                data->headHitData.windows.timer--;
                return;
            }
            if (self->subPhase == 0) {
                self->animation = 66;
                data->headHitData.windows.animationStartFrame = 0;
                self->phase++;
                return;
            }
            self->animation = 69;
            data->headHitData.windows.animationStartFrame = 0;
            self->phase++;
            return;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
                Wojigairon_SaulKadaWindows_SetAnimationAndMove(self, 1, -1958, 0);
                self->animation = 1;
                if (self->subPhase == 0) {
                    self->rotation.heading = ANGLE_270;
                    data->headHitData.windows.animationStartFrame = 61;
                } else {
                    self->rotation.heading = ANGLE_90;
                    data->headHitData.windows.animationStartFrame = 14;
                }
                return;
            }
            if (self->animationFrame == 45) {
                if (!(data->headHitData.windows.flags & WOJIGAIRON_HOLD_ANIMATION)) {
                    data->headHitData.windows.flags |= WOJIGAIRON_HOLD_ANIMATION;
                    data->headHitData.windows.timer = 5;
                    self->rotation.heading += g_wojigaironWindowTurnByFrame[self->animationFrame - 33];
                    return;
                }
                if (data->headHitData.windows.timer != 0) {
                    data->headHitData.windows.timer--;
                    return;
                }
                data->headHitData.windows.flags &= ~WOJIGAIRON_HOLD_ANIMATION;
                return;
            }
            if (self->animationFrame >= 33 && self->animationFrame < 67) {
                if (self->subPhase == 0) {
                    self->rotation.heading += 32;
                } else {
                    self->rotation.heading -= 32;
                }
                return;
            }
            if (self->animationFrame == 67) {
                if (self->subPhase == 0) {
                    self->rotation.heading = ANGLE_270;
                } else {
                    self->rotation.heading = ANGLE_90;
                }
            }
            return;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -178);
            if (self->subPhase == 0) {
                if (self->position.components.x.parts.units >= 4750) {
                    self->position.components.x.parts.units = 4750;
                    self->step = 0;
                    self->phase = 6;
                }
            } else if (self->position.components.x.parts.units <= -3214) {
                self->position.components.x.parts.units = -3214;
                self->step = 0;
                self->phase = 6;
            }
            data->headHitData.windows.flags &= ~WOJIGAIRON_HOLD_ANIMATION;
            return;
    }
}

/* 0x800EC8D4 */
void Wojigairon_Variant1_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_wojigaironVariant1Steps, step)(self);
}

/* 0x800ECED8 */
void Wojigairon_Variant2_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_wojigaironVariant2Steps, step)(self);
}

/* 0x800EF26C */
void Wojigairon_SaulKadaWindows_Variant2_Init(Actor *self)
{
    int attached;
    short life;
    WojigaironData *data = WOJIGAIRON_DATA(self);
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->animation = 1;
    data->headHitData.windows.animationStartFrame = 0;
    self->previousAnimation = ANIMATION_NONE;
    life = g_entityStats[self->type]->life;
    self->scale.x = 1152;
    self->scale.y = 1152;
    self->scale.z = 1152;
    self->collisionShape = &g_wojigaironWindowsCollisionShape;
    *(signed char *)&self->parts[0].display |= PART_HIDDEN;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(signed char *)&self->parts[12].display |= PART_HIDDEN;
    *(signed char *)&self->parts[13].display |= PART_HIDDEN;
    *(signed char *)&self->parts[14].display |= PART_HIDDEN;
    self->maxLife = life << 2;
    *(signed char *)&self->parts[15].display |= PART_HIDDEN;
    *(signed char *)&self->parts[16].display |= PART_HIDDEN;
    self->life = life << 2;
    *(signed char *)&self->parts[17].display |= PART_HIDDEN;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    WOJIGAIRON_DATA(self)->headHitData.windows.hit = 0;
    data->headHitData.windows.flags = 0;
    data->headHitData.windows.enteredAlone = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    if (self->rotation.heading == ANGLE_90) {
        self->subPhase = 1;
        return;
    }
    self->subPhase = 0;
}

/* 0x800EB74C */
void Wojigairon_SparkAfterDefeat(Actor *self)
{
    Unit *spark;
    struct {
        short partPoint[4];
        short spot[4];
    } vectors;

    if ((g_frameCounter & 1) != 0) {
        spark = CreateCommonUnit();
        if (spark != 0) {
            spark->flags = 1;
            spark->type = 0;
            spark->subtype = 0;
            spark->variant = 0;
            spark->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            vectors.partPoint[0] = 0;
            vectors.partPoint[1] = 0;
            vectors.partPoint[2] = 0;
            NEXT_RANDOM2();
            TransformPointByModelPart(self, (uint32_t)(uint8_t)g_wojigaironSparkParts[g_randomSeed & 7],
                                      vectors.partPoint, vectors.spot);
            NEXT_RANDOM2();
            spark->position.x = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[0];
            NEXT_RANDOM2();
            spark->position.y = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[1];
            NEXT_RANDOM2();
            spark->position.z = (short)(((g_randomSeed & 0xff) - 128) * 384 >> 8) + vectors.spot[2];
            spark->spawn.settings.spawnSetting = ((uint8_t)NEXT_RANDOM2() & 0x7f) + 64;
        }
    }
    SetGameFlag(FLAG_MOTHER_ZONE_WOJIGAIRON_DEFEATED);
}

/* 0x800EAFF8 */
void Wojigairon_BreatheFireStanding(Actor *self)
{
    Model *debris;
    signed char debrisCount;
    struct {
        PaddedShortVector partPoint;
        PaddedShortVector spot;
    } points;
    WojigaironData *data = WOJIGAIRON_DATA(self);

    switch (self->phase) {
        case 0:
            if ((signed char)self->animationStatus < 0) {
                data->timer = 30;
                self->phase++;
            } else if ((self->animationEvents & 0x20) != 0) {
                StartCameraShakeAt(24576, 1024, 256, 4096, &self->position.coordinates);
                Wojigairon_SpawnFireBreath(self);
                PlaySoundAt(SOUND_WOJIGAIRON_FIRE_BREATH, &self->position.coordinates);
            }
            break;
        case 1:
            if (data->timer == 0) {
                self->animation = 26;
                data->animationStartFrame = 0;
                self->phase++;
            } else {
                data->timer--;
                if (self->statsRow != 2 && (g_frameCounter & 3) == 0) {
                    for (debrisCount = 0; debrisCount < 3; debrisCount++) {
                        debris = CreateStageModel();
                        if (debris != 0) {
                            debris->flags = 1;
                            debris->type = 0x3b;
                            debris->subtype = 1;
                            debris->variant = 0;
                            debris->statsRow = 0;
                            debris->spawn.settings.spawnSetting = 1;
                            debris->rotation.roll = 0;
                            debris->rotation.pitch = 0;
                            debris->rotation.heading = ANGLE_180;
                            points.partPoint.x = 0;
                            points.partPoint.y = 16;
                            points.partPoint.z = -64;
                            TransformPointByModelPart(self, 3, &points.partPoint, &points.spot);
                            debris->position.components.x.parts.units =
                                points.spot.x + (NEXT_RANDOM2() & 0x1fff) - 2047;
                            debris->position.components.y.parts.units = -2048;
                            debris->position.components.z.parts.units =
                                points.spot.z + (NEXT_RANDOM2() & 0x1fff) - 2047;
                            debris->velocity.z = 0;
                            debris->velocity.x = 0;
                        }
                    }
                }
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                if (IsInCellArea(&g_player.position.coordinates, &g_wojigaironStandingFireReturnArea) != 0) {
                    self->step = 5;
                    self->phase = 2;
                    self->subPhase = 0;
                    self->animation = 11;
                    data->animationStartFrame = 0;
                } else {
                    self->step = 5;
                    self->phase = 6;
                    self->subPhase = 0;
                    self->animation = 11;
                    data->animationStartFrame = 0;
                }
            }
            break;
    }
    Wojigairon_EaseRotationToZero(self);
}

/* 0x800EBAFC */
/* The fractional halves stay uninitialized. */
EntityPosition PickPointForPlayerArea(void)
{
    EntityPosition point;
    signed char area;
    signed char i;
    area = 0;
    for (i = 0; i < 9; i++) {
        if (IsInCellArea(&g_player.position.coordinates, &g_wojigaironPlayerAreas[i]) != 0) {
            area = i;
            i = 9;
        }
    }
    switch (area) {
        case 1:
            point.x.parts.units = -2304;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 2:
            point.x.parts.units = g_player.position.components.x.parts.units;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 3:
            point.x.parts.units = 2304;
            point.z.parts.units = -2816;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 4:
            point.x.parts.units = -2304;
            point.z.parts.units = g_player.position.components.z.parts.units;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 5:
            point.x.parts.units = 2304;
            point.z.parts.units = g_player.position.components.z.parts.units;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 6:
            point.x.parts.units = -2304;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 7:
            point.x.parts.units = g_player.position.components.x.parts.units;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
        case 8:
            point.x.parts.units = 2304;
            point.z.parts.units = 1792;
            point.y.parts.units = g_player.position.components.y.parts.units;
            break;
    }
    return point;
}

/* 0x800E94D8 */
void Wojigairon_RetreatAndRecover(Actor *self)
{
    WojigaironData *data;
    EntityPosition target = {0}; /* original stack */
    PaddedShortVector position;
    PaddedShortVector waypoint;
    int heading;
    short waypointHeading;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];

    data = WOJIGAIRON_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 12;
            data->animationStartFrame = 0;
            self->phase++;
            self->subPhase = 0;
            data->waypoint = Wojigairon_FindNearestPoint(self);
            break;
        case 1:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 2;
                self->subPhase = 0;
                self->animation = 3;
                data->animationStartFrame = 28;
            } else {
                if ((self->animationEvents & 2) != 0) {
                    self->subPhase = 0;
                }
                if (self->subPhase != 0) {
                    position.x = self->position.components.x.parts.units;
                    position.y = self->position.components.y.parts.units;
                    position.z = self->position.components.z.parts.units;
                    waypoint.x = g_wojigaironRetreatWaypoints[data->waypoint * 2];
                    waypoint.z = g_wojigaironRetreatWaypoints[data->waypoint * 2 + 1];
                    waypoint.y = 0;
                    waypointHeading = GetHeadingToShort(&position.x, &waypoint.x);
                    if ((short)((short)(waypointHeading - self->rotation.heading) + (ANGLE_180 + 16) & ANGLE_MASK) <=
                        32) {
                        MoveEntityLocal((struct EntityBody *)self, 0, 0, -640);
                    }
                    heading = GetHeadingToShort(&waypoint.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 8);
                } else if ((self->animationEvents & 0x10) != 0) {
                    self->subPhase = 1;
                }
            }
            break;
        case 2:
            if ((self->animationEvents & 2) == 0) {
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                waypoint.x = g_wojigaironRetreatWaypoints[data->waypoint * 2];
                waypoint.z = g_wojigaironRetreatWaypoints[data->waypoint * 2 + 1];
                waypoint.y = 0;
                waypointHeading = GetHeadingToShort(&position.x, &waypoint.x);
                if ((short)((short)(waypointHeading - self->rotation.heading) + (ANGLE_180 + 16) & ANGLE_MASK) <= 32 ||
                    self->subPhase != 0) {
                    MoveEntityLocal((struct EntityBody *)self, 0, 0, -320);
                    self->subPhase = 1;
                } else {
                    heading = GetHeadingToShort(&waypoint.x, &position.x);
                    TurnEntityToward((struct EntityBody *)self, heading, 8);
                }
                if (GetDistanceXZShort(&position.x, &waypoint.x) < 1024 &&
                    Wojigairon_SetAnimationFromContact(self, 3, 0) == 0) {
                    self->phase++;
                }
            }
            break;
        case 3:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 30;
                data->animationStartFrame = 0;
                self->phase++;
                data->timer = 180;
                WOJIGAIRON_PITCH_TIMER(self) = 16;
            }
            break;
        case 4:
            if (data->timer != 0) {
                if (WOJIGAIRON_PITCH_TIMER(self) != 0) {
                    WOJIGAIRON_PITCH_TIMER(self)--;
                } else {
                    PlaySoundAt(SOUND_WOJIGAIRON_RECOVERING, &self->position.coordinates);
                    WOJIGAIRON_PITCH_TIMER(self) = 30;
                }
                data->timer--;
                if (data->timer < 165) {
                    position.x = 0;
                    position.y = 16;
                    position.z = -64;
                    TransformPointByModelPart(self, 3, &position, &waypoint);
                    waypoint.y = 16;
                    if ((g_frameCounter & 7) == 0) {
                        SpawnFlameTrail((EntityBody *)self, 1, &waypoint.x);
                    }
                }
            } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 31;
                data->animationStartFrame = 0;
                self->phase++;
            }
            break;
        case 5:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->animation = 32;
                data->animationStartFrame = 0;
                self->phase++;
                data->timer = 30;
            }
            break;
        case 6:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                if (data->timer != 0) {
                    data->timer--;
                } else {
                    self->animation = 40;
                    data->animationStartFrame = 0;
                    self->subPhase = 0;
                    self->phase++;
                }
            } else if ((self->animationEvents & 0x40) != 0) {
                ACTOR_PART_DATA(self->parts[4])->signedFlags.display |= PART_HIDDEN;
                ACTOR_PART_DATA(self->parts[5])->signedFlags.display |= PART_HIDDEN;
            }
            break;
        case 7:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase++;
            } else if ((*(signed char *)&self->animationEvents & 0x80) != 0) {
                if (self->subPhase == 0) {
                    self->subPhase++;
                    ACTOR_PART_DATA(self->parts[4])->signedFlags.display &= ~PART_HIDDEN;
                } else {
                    ACTOR_PART_DATA(self->parts[5])->signedFlags.display &= ~PART_HIDDEN;
                }
            }
            break;
        case 8:
            if (Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                self->animation = 41;
                data->animationStartFrame = Wojigairon_GetTurnStartFrame(self);
                self->phase = 9;
                self->life = self->maxLife;
                data->status &= ~(WOJIGAIRON_HOLD_ANIMATION | WOJIGAIRON_LIFE_RAN_OUT);
                MoveEntityLocal((struct EntityBody *)self, 0, 0, 7728);
            }
            break;
        case 9:
            /* Only the whole units are set; the fractions keep whatever is on the stack. */
            if ((self->animationEvents & 2) == 0) {
                target.x.parts.units = -256;
                target.z.parts.units = -256;
                target.y.parts.units = g_player.position.components.y.parts.units;
                heading = GetHeadingTo(&target, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, heading, 8);
            }
            if (FixingOriginalBugs()) target.x.parts.units = target.z.parts.units = -0x100; /* bug fix */
            if (Wojigairon_IsTargetBehind(self, &target, 0x80) != 0 &&
                Wojigairon_SetAnimationFromContact(self, 1, 0) == 0) {
                self->phase = 10;
            }
            break;
        case 10:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->step = 0;
                self->phase = 11;
                self->subPhase = 0;
                Wojigairon_SetAnimationAndMove(self, 1, -1024, 0);
            }
            break;
    }
    if (self->animation == 12) {
        if (self->animationFrame == 27) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        }
    }
    if (self->animation == 3) {
        if (self->animationFrame == 12) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        } else if (self->animationFrame == 68) {
            PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
        }
    }
    if ((self->animation == 4 || self->animation == 5) && (self->animationFrame == 22 || self->animationFrame == 50)) {
        PlaySoundAt(SOUND_WOJIGAIRON_STOMP, &self->position.coordinates);
    }
}

/* 0x800E7AD8 */
void Wojigairon_Fight(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    HitRecord *bodyHit;
    short *previousX;
    short *previousZ;
    uint8_t attack;
    EntityStats *stats;
    int result;
    int lifeRanOut = 0;
    PaddedShortVector partPoint;
    short spherePosition[4];
    short capsuleEnd[4];
    if (data->damageCooldown != 0) {
        data->damageCooldown--;
    }
    if ((self->statsRow) != 0) {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2 + 1];
    } else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0) {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2];
    } else {
        stats = &g_entityStats[self->type][g_wojigaironFightStatsRows[self->statsRow] * 2 + 1];
    }
    if ((data->headHitData.head.headHit.flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        if (self->step != 2) {
            if (data->damageCooldown == 0) {
                lifeRanOut = AddEntityLife(self, -(int)(data->headHitData.head.headHit.flags & HIT_DAMAGE));
                data->damageCooldown = 4;
            }
            if (lifeRanOut != 0) {
                if (self->statsRow != 0) {
                    CountEnemyDefeat();
                    self->state = 3;
                    g_playerInvincibleSigned = -1;
                } else {
                    result = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON);
                    if (result != 0) {
                        SetGameFlag(FLAG_WOJIGAIRON_DEFEATED);
                        CountEnemyDefeat();
                    } else {
                        data->status |= WOJIGAIRON_LIFE_RAN_OUT;
                    }
                }
            } else if (self->statsRow == 0) {
                result = IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON);
                if ((result != 0) && (self->life < ((int16_t)self->maxLife / 3) * 2)) {
                    result = IsGameFlagSet(FLAG_WOJIGAIRON_BELOW_TWO_THIRDS_LIFE);
                    if (result == 0) {
                        SetGameFlag(FLAG_WOJIGAIRON_BELOW_TWO_THIRDS_LIFE);
                    }
                }
            }
        }
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    g_wojigaironSteps[self->step](self);
    bodyHit = (HitRecord *)&data->headHitData.head.bodyHit;
    previousX = &self->previousPosition.x.parts.units;
    previousZ = &self->previousPosition.z.parts.units;
    attack = stats->contactDamage;
    data->headHitData.head.headHit.x = *previousX;
    data->headHitData.head.headHit.z = *previousZ;
    data->headHitData.head.headHit.flags = 0;
    data->headHitData.head.bodyHitX = *previousX;
    data->headHitData.head.bodyHitZ = *previousZ;
    data->headHitData.head.bodyHit = 0;
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 0, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x4b,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -48;
    partPoint.z = 0;
    TransformPointByModelPart(self, 1, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -96;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x57,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = -144;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x57,
                 attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 16;
    partPoint.z = -64;
    TransformPointByModelPart(self, 3, &partPoint, spherePosition);
    AddHitSphere(spherePosition, &data->headHitData.head.headHit,
                 ((uint32_t)data->companion->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9) | 0x32,
                 attack | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x32,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x32,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitSphere(spherePosition, bodyHit,
                 ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9) | 0x25,
                 attack | HIT_ARMOR);
    Wojigairon_SetPositionAndSpawnFlameTrail(self, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 6, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 7, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 9, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 10, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 12, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 13, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 15, &partPoint, spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 16, &partPoint, capsuleEnd);
    AddHitCapsule(spherePosition, 20, capsuleEnd, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, spherePosition);
    AddHitCapsule(capsuleEnd, 20, spherePosition, 20, bodyHit,
                  ((uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x401000) | stats->hitStrength << 9),
                  attack | HIT_ARMOR);
}

/* 0x800EF3C8 */
void Wojigairon_SaulKadaWindows_Variant2_RunStepWithHitSpheres(Actor *self)
{
    HitRecord *hit;
    EntityStats *stats;
    uint8_t contactDamage;
    ShortVector partPoint;
    PaddedShortVector spherePosition;
    PaddedShortVector capsuleEnd;
    hit = HIT_RECORD_DATA(self);
    stats = g_entityStats[self->type];
    if ((hit->flags & HIT_FROM_PLAYER) != 0) {
        self->tint = ENTITY_TINT_FLASH;
        PlaySoundAt(SOUND_ENEMY_HIT, &self->position.coordinates);
    }
    g_wojigaironWindowsSteps[self->step](self);
    contactDamage = stats->contactDamage;
    hit->x = self->previousPosition.x.parts.units;
    hit->z = self->previousPosition.z.parts.units;
    hit->flags = 0;
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 0, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x4b,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -48;
    partPoint.z = 0;
    TransformPointByModelPart(self, 1, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -96;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x57,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = -144;
    partPoint.z = 0;
    TransformPointByModelPart(self, 2, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x57,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 16;
    partPoint.z = -64;
    TransformPointByModelPart(self, 3, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 112;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x32,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 64;
    partPoint.z = -96;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitSphere(&spherePosition.x, hit,
                 (uint32_t)self->index << 24 | HIT_NO_LOCK_ON | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x25,
                 contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 6, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 7, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 8, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 9, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 10, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 11, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 12, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 13, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 14, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 15, &partPoint, &spherePosition);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 16, &partPoint, &capsuleEnd);
    AddHitCapsule(&spherePosition.x, 20, &capsuleEnd.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
    partPoint.x = 0;
    partPoint.y = 0;
    partPoint.z = 0;
    TransformPointByModelPart(self, 17, &partPoint, &spherePosition);
    AddHitCapsule(&capsuleEnd.x, 20, &spherePosition.x, 20, hit,
                  (uint32_t)self->index << 24 | 0x481000 | stats->hitStrength << 9, contactDamage | HIT_BODY);
}

/* 0x800EBE98 */
void Wojigairon_ChooseNextAction(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;
    signed char i;
    if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) != 0 || self->statsRow == 2) {
        if ((int)GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 2560) {
            NEXT_RANDOM2();
            if ((g_randomSeed & 1) != 0) {
                if ((char)Wojigairon_GetTurnStartFrame(self) == 0) {
                    self->animation = 23;
                    data->animationStartFrame = 0;
                    self->step = 7;
                    self->phase = 0;
                    self->subPhase = 0;
                    self->pitchSpeed = 22;
                    PlaySoundAt(SOUND_WOJIGAIRON_CLOSE_RANGE_ATTACK_START, &self->position.coordinates);
                    return;
                }
                self->animation = 21;
                data->animationStartFrame = 0;
                self->step = 7;
                self->phase = 0;
                self->subPhase = 0;
                self->pitchSpeed = 22;
                PlaySoundAt(SOUND_WOJIGAIRON_CLOSE_RANGE_ATTACK_START, &self->position.coordinates);
                return;
            }
        }
        NEXT_RANDOM2();
        if ((g_randomSeed & 3) != 0) {
            self->animation = 25;
            data->animationStartFrame = 0;
            self->step = 6;
            self->phase = 0;
            self->subPhase = 0;
            return;
        }
        self->animation = 17;
        data->animationStartFrame = 0;
        self->step = 8;
        self->phase = 0;
        self->subPhase = 0;
        return;
    }
    NEXT_RANDOM2();
    switch (g_randomSeed & 3) {
        default:
            data->shotCount = 0;
            for (i = 0; i < 32; i++) {
                if (*(signed char *)&g_objects[i].flags != 0 && g_objects[i].type == 0x1a) {
                    data->shotCount++;
                }
            }
            if ((signed char)data->debrisRounds > 2 || (NEXT_RANDOM2() & 3) == 0) {
                if ((signed char)data->shotCount < 8) {
                    data->debrisRounds = 0;
                    self->step = 3;
                    self->phase = 0;
                    self->subPhase = 0;
                    return;
                }
            }
            self->animation = 38;
            data->animationStartFrame = 0;
            self->step = 1;
            self->phase = 0;
            self->subPhase = 0;
            data->debrisRounds++;
            return;
        case 0:
            self->animation = 36;
            data->animationStartFrame = 0;
            self->step = 4;
            self->phase = 0;
            self->subPhase = 0;
            break;
    }
}

/* 0x800EA134 */
void Wojigairon_StompTowardPlayerReleasingOrbs(Actor *self)
{
    EntityStats *stats;
    SceneObject *orb = 0;
    WojigaironData *data;
    EntityPosition spot;
    PaddedShortVector off;
    PaddedShortVector out;
    signed char n;
    int heading;
    data = WOJIGAIRON_DATA(self);
    if (self->statsRow == 2) {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2 + 1];
    } else if (!IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON)) {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2];
    } else {
        stats = &g_entityStats[self->type][g_wojigaironStompTowardPlayerReleasingOrbsStatsRows[self->statsRow] * 2 + 1];
    }
    switch (self->phase) {
        case 0:
            if (self->animationEvents & 1) {
                data->timer = 4;
                data->status |= WOJIGAIRON_HOLD_ANIMATION;
                self->phase++;
                break;
            }
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                if ((self->animationEvents & 2) == 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                            if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                                self->phase = 13;
                                self->subPhase = 0;
                                self->spawn.settings.spawnSetting = 2;
                                self->spawn.settings.spawnSetting2 = self->animation;
                                self->spawn.settings.spawnSetting4 = 0;
                                self->spawn.settings.spawnSetting3 = 0;
                                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 4;
                            self->subPhase = 0;
                            self->spawn.settings.spawnSetting = 9;
                            self->spawn.settings.spawnSetting2 = 0x2b;
                            self->spawn.settings.spawnSetting3 = 0;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    }
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 8);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                }
            } else {
                spot = PickPointForPlayerArea();
                if ((self->animationEvents & 2) == 0) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                            if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                                self->phase = 13;
                                self->subPhase = 0;
                                self->spawn.settings.spawnSetting = 2;
                                self->spawn.settings.spawnSetting2 = self->animation;
                                self->spawn.settings.spawnSetting4 = 0;
                                self->spawn.settings.spawnSetting3 = 0;
                                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 4;
                            self->subPhase = 0;
                            self->spawn.settings.spawnSetting = 9;
                            self->spawn.settings.spawnSetting2 = 0x2b;
                            self->spawn.settings.spawnSetting3 = 0;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    }
                    if (GetDistanceXZ(&spot, &self->position.coordinates) < 768) {
                        if (Wojigairon_SetAnimationFromContact(self, 5, 0) == 0) {
                            self->phase = 13;
                            self->spawn.settings.spawnSetting = 10;
                            self->spawn.settings.spawnSetting2 = 0xb;
                            self->spawn.settings.spawnSetting4 = 0;
                            data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                            break;
                        }
                    } else {
                        heading = GetHeadingTo(&spot, &self->position.coordinates);
                        TurnEntityToward((EntityBody *)self, heading, 16);
                        MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                    }
                }
            }
            data->shotCount = 0;
            for (n = 0; n < 32; n++) {
                if ((signed char)g_objects[n].flags != 0 && g_objects[n].type == 0x1a)
                    data->shotCount++;
            }
            if ((g_frameCounter & 0x3f) == 0 && (signed char)data->shotCount < 8) {
                PlaySoundAt(SOUND_WOJIGAIRON_ORB_LAUNCH, &self->position.coordinates);
                for (n = 0; n < 4; n++) {
                    orb = CreateStageObject();
                    if (orb != 0) {
                        uint32_t spreadSeed, pitchSeed, spread, speedSeed;
                        orb->flags = 1;
                        orb->type = 0x1a;
                        orb->variant = 0;
                        orb->spawnFlags |= 2;
                        if ((n & 2) == 0) {
                            off.x = -32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 13, &off, &out);
                        } else {
                            off.x = 32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 16, &off, &out);
                        }
                        orb->position.coordinates.x.parts.units = out.x;
                        orb->position.coordinates.y.parts.units = out.y;
                        orb->position.coordinates.z.parts.units = out.z;
                        spreadSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                        pitchSeed = NEXT_RANDOM_SEED2(spreadSeed);
                        speedSeed = NEXT_RANDOM_SEED2(pitchSeed);
                        g_randomSeed = speedSeed;
                        orb->rotation.pitch = ((pitchSeed & 0x7fc0) >> 6) - 384;
                        spread = (spreadSeed & 0x1ff) * 2 - 512;
                        orb->rotation.heading = self->rotation.heading + spread;
                        orb->rotation.roll = 0;
                        orb->velocity.x = 0;
                        orb->velocity.y = 0;
                        orb->velocity.z = -(((speedSeed & 0xff0) >> 4) + 128);
                        orb->acceleration.z = 0;
                        orb->acceleration.y = 0;
                        orb->acceleration.x = 0;
                        orb->spawn.settings.spawnSetting = stats->shotDamage;
                    }
                }
            }
            break;
        case 1:
        case 8:
            if (data->timer == 0) {
                self->phase--;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            data->timer--;
            break;
        case 2:
            if ((uint32_t)GetDistance3D(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) == 0) {
                    if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 9;
                        self->subPhase = 0;
                        self->animation = 0x2b;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        data->animationStartFrame = 0;
                    }
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                }
                break;
            } else if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                self->phase = 6;
                break;
            }
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 9;
                self->subPhase = 0;
                self->animation = 0x2b;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                data->animationStartFrame = 0;
            }
            break;
        case 13:
            if (self->animationEvents & 2)
                self->subPhase = 1;
            if (self->animationEvents & 0x10)
                self->subPhase = 0;
            if (self->subPhase == 0) {
                if (IsInCellArea(&g_player.position.coordinates,
                                 g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 8);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                } else {
                    spot = PickPointForPlayerArea();
                    heading = GetHeadingTo(&spot, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 16);
                    MoveEntityLocal((EntityBody *)self, 0, 0, -676);
                }
            }
        case 4:
            if (ACTOR_ANIMATION_STATUS(self) >= 0)
                break;
            self->phase = self->spawn.settings.spawnSetting;
            if ((signed char)self->spawn.settings.spawnSetting4 != 0) {
                Wojigairon_SetAnimationAndMove(self, self->spawn.settings.spawnSetting2,
                                               -(signed char)self->spawn.settings.spawnSetting4 * 16,
                                               self->spawn.settings.spawnSetting3);
                break;
            }
            if ((signed char)self->spawn.settings.spawnSetting2 != self->animation) {
                self->animation = self->spawn.settings.spawnSetting2;
                data->animationStartFrame = self->spawn.settings.spawnSetting3;
            }
            break;
        case 6:
            Wojigairon_SpawnShotAtPlayer(self);
            if (IsInCellArea(&g_player.position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsAlertCells)) {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (self->animation == 0x2c) {
                            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                                Wojigairon_ChooseNextAction(self);
                                break;
                            }
                        } else if (Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                            Wojigairon_ChooseNextAction(self);
                            break;
                        }
                    }
                } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 9;
                    self->subPhase = 0;
                    self->animation = 0x2b;
                    data->animationStartFrame = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    break;
                }
                if (Wojigairon_SetAnimationFromContact(self, 6, 0) == 0) {
                    self->phase = 13;
                    self->subPhase = 1;
                    self->spawn.settings.spawnSetting = 0;
                    self->spawn.settings.spawnSetting2 = 2;
                    self->spawn.settings.spawnSetting3 = 15;
                    self->spawn.settings.spawnSetting4 = 0;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                }
                break;
            } else {
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80) &&
                    GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072 &&
                    Wojigairon_SetAnimationFromContact(self, -1, 0) == 0) {
                    Wojigairon_ChooseNextAction(self);
                    break;
                }
                spot = PickPointForPlayerArea();
                if (GetDistanceXZ(&spot, &self->position.coordinates) > 1536) {
                    if (Wojigairon_SetAnimationFromContact(self, 6, 0) == 0) {
                        self->phase = 13;
                        self->subPhase = 1;
                        self->spawn.settings.spawnSetting = 0;
                        self->spawn.settings.spawnSetting2 = 2;
                        self->spawn.settings.spawnSetting3 = 15;
                        self->spawn.settings.spawnSetting4 = 0;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    }
                    break;
                }
                if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                    if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 9;
                        self->subPhase = 0;
                        self->animation = 0x2b;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        data->animationStartFrame = 0;
                    }
                    break;
                }
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    self->animation = 0x11;
                    data->animationStartFrame = 0;
                    self->step = 8;
                    self->phase = 0;
                    self->subPhase = 0;
                    break;
                }
                if (ACTOR_ANIMATION_STATUS(self) < 0) {
                    self->phase = 9;
                    self->subPhase = 0;
                    self->animation = 0x2b;
                    data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    data->animationStartFrame = 0;
                }
                break;
            }
            break;
        case 7:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 6;
                data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, 162);
            break;
        case 9:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                self->phase = 10;
                self->subPhase = 0;
                if (Wojigairon_GetTurnStartFrame(self)) {
                    self->animation = 0x2d;
                    data->animationStartFrame = 0;
                } else {
                    self->animation = 0x2e;
                    data->animationStartFrame = 0;
                }
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, -162);
            break;
        case 10:
            if (self->animationFrame == 26) {
                if (data->status & WOJIGAIRON_HOLD_ANIMATION) {
                    if (data->timer != 0) {
                        data->timer--;
                    } else {
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                    }
                } else {
                    data->status |= WOJIGAIRON_HOLD_ANIMATION;
                    data->timer = 4;
                }
            } else {
                if ((self->animationEvents & 2) == 0) {
                    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
                    TurnEntityToward((EntityBody *)self, heading, 20);
                }
                if (Wojigairon_IsTargetBehind(self, &g_player.position.coordinates, 0x80)) {
                    if (GetDistanceXZ(&g_player.position.coordinates, &self->position.coordinates) < 3072) {
                        if (ACTOR_ANIMATION_STATUS(self) < 0) {
                            self->phase = 11;
                            self->animation = 0x2c;
                            data->animationStartFrame = 0;
                            break;
                        }
                    } else if (ACTOR_ANIMATION_STATUS(self) < 0) {
                        self->phase = 7;
                        data->status &= ~WOJIGAIRON_HOLD_ANIMATION;
                        self->animation = 0x2c;
                        data->animationStartFrame = 0;
                    }
                }
            }
            data->shotCount = 0;
            for (n = 0; n < 32; n++) {
                if ((signed char)g_objects[n].flags != 0 && g_objects[n].type == 0x1a)
                    data->shotCount++;
            }
            if ((g_frameCounter & 0x3f) == 0 && (signed char)data->shotCount < 8) {
                PlaySoundAt(SOUND_WOJIGAIRON_ORB_LAUNCH, &self->position.coordinates);
                for (n = 0; n < 4; n++) {
                    orb = CreateStageObject();
                    if (orb != 0) {
                        uint32_t spreadSeed, pitchSeed, spread, speedSeed;
                        orb->flags = 1;
                        orb->type = 0x1a;
                        orb->variant = 0;
                        orb->spawnFlags |= 2;
                        if ((n & 2) == 0) {
                            off.x = -32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 13, &off, &out);
                        } else {
                            off.x = 32;
                            off.y = -64;
                            off.z = -64;
                            TransformPointByModelPart(self, 16, &off, &out);
                        }
                        orb->position.coordinates.x.parts.units = out.x;
                        orb->position.coordinates.y.parts.units = out.y;
                        orb->position.coordinates.z.parts.units = out.z;
                        spreadSeed = NEXT_RANDOM_SEED2(g_randomSeed);
                        pitchSeed = NEXT_RANDOM_SEED2(spreadSeed);
                        speedSeed = NEXT_RANDOM_SEED2(pitchSeed);
                        g_randomSeed = speedSeed;
                        orb->rotation.pitch = ((pitchSeed & 0x7fc0) >> 6) - 384;
                        spread = (spreadSeed & 0x1ff) * 2 - 512;
                        orb->rotation.heading = self->rotation.heading + spread;
                        orb->rotation.roll = 0;
                        orb->velocity.x = 0;
                        orb->velocity.y = 0;
                        orb->velocity.z = -(((speedSeed & 0xff0) >> 4) + 128);
                        orb->acceleration.z = 0;
                        orb->acceleration.y = 0;
                        orb->acceleration.x = 0;
                        orb->spawn.settings.spawnSetting = stats->shotDamage;
                    }
                }
            }
            break;
        case 11:
            if (ACTOR_ANIMATION_STATUS(self) < 0) {
                Wojigairon_ChooseNextAction(self);
                break;
            }
            MoveEntityLocal((EntityBody *)self, 0, 0, 162);
            break;
    }
    if (self->phase != 11 && (data->status & WOJIGAIRON_LIFE_RAN_OUT) == 0 &&
        IsInCellArea(&self->position.coordinates, g_wojigaironStompTowardPlayerReleasingOrbsArenaCells) == 0) {
        self->position.coordinates = self->previousPosition;
    }
    if (self->animationEvents & 0x20) {
        StartCameraShakeAt(8192, 1024, 256, 4096, &self->position.coordinates);
        PlaySoundAt(SOUND_WOJIGAIRON_STOMP, orb != 0 ? &orb->position.coordinates : &g_emptyEntity.position.coordinates);
    }
    Wojigairon_AimPitchAtPlayer(self);
    Wojigairon_TurnHeadTowardPlayer(self);
}

/* 0x800EC57C */
void Wojigairon_TurnHeadTowardPlayer(Actor *self)
{
    WojigaironData *data = WOJIGAIRON_DATA(self);
    short savedHeading;
    short aimTurn;
    int wrappedAim;
    uint32_t heading;
    heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
    savedHeading = self->rotation.heading;
    self->rotation.heading = savedHeading + data->headTurn;
    TurnEntityToward((struct EntityBody *)self, (int)(short)heading, 8);
    aimTurn = self->rotation.heading - self->previousRotation.heading;
    data->headTurn = aimTurn;
    wrappedAim = ShortestAngleDelta12(0, aimTurn);
    if (512 < (short)wrappedAim) {
        data->headTurn = 512;
        self->rotation.heading = savedHeading;
        return;
    }
    if ((short)wrappedAim < -512) {
        data->headTurn = -512;
    }
    self->rotation.heading = savedHeading;
}

/* 0x800EC138 */
void Wojigairon_SpawnShotAtPlayer(Actor *self)
{
    WojigaironData *data = (WojigaironData *)&self->data;
    const EntityStats *stats;
    SceneObject *shot;
    PaddedShortVector partPoint;
    PaddedShortVector muzzle;
    EntityPosition target;
    if (self->statsRow == 2)
        stats = g_entityStats[self->type] + (g_wojigaironShotStatsRows[self->statsRow] * 2 + 1);
    else if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0)
        stats = g_entityStats[self->type] + g_wojigaironShotStatsRows[self->statsRow] * 2;
    else
        stats = g_entityStats[self->type] + (g_wojigaironShotStatsRows[self->statsRow] * 2 + 1);
    if (Wojigairon_IsTargetBehind(self, &g_playerEntity.position.coordinates, 0x80) == 0 && data->shotTimer == 0)
        return;
    if (self->animationEvents & 0x40)
        data->shotTimer = 1;
    switch (data->shotTimer) {
        case 3:
            self->parts[5].display |= PART_HIDDEN;
            break;
        case 4:
            self->parts[4].display |= PART_HIDDEN;
            break;
        case 20:
            shot = CreateStageObject();
            if (shot != 0) {
                shot->flags = 1;
                shot->type = 0xf;
                shot->spawnFlags |= 2;
                partPoint.x = 0;
                partPoint.y = 0;
                if (IsGameFlagSet(FLAG_SAUL_KADA_RUINS_B_BOSS_FIGHT_WON) == 0 && self->statsRow != 2) {
                    partPoint.z = -256;
                } else {
                    partPoint.z = -128;
                }
                TransformPointByModelPart(self, 3, &partPoint, &muzzle);
                shot->position.components.x.parts.units = muzzle.x;
                shot->position.components.y.parts.units = muzzle.y;
                shot->position.components.z.parts.units = muzzle.z;
                *(uint32_t *)&shot->velocity = 0;
                shot->velocity.z = -1280;
                target = g_playerEntity.position.coordinates;
                target.y.parts.units -= 100;
                shot->rotation.pitch = GetPitchTo(&shot->position.coordinates, &target) + ANGLE_180;
                shot->rotation.heading = self->rotation.heading + data->headTurn;
                shot->rotation.roll = 0;
                shot->spawn.spawnSettings = 0x40430;
                shot->subPhase = stats->shotDamage;
            }
            break;
        case 30:
            self->parts[4].display &= ~PART_HIDDEN;
            break;
        case 31:
            self->parts[5].display &= ~PART_HIDDEN;
            data->shotTimer = 0;
            break;
    }
    if (data->shotTimer != 0)
        data->shotTimer++;
}

/* 0x800ED088 */
void Wojigairon_RemoveActorState(Actor *self)
{
    RemoveActor(self);
}

/* 0x800ECC40 */
void Wojigairon_Variant1_RemoveActor(Actor *self)
{
    RemoveActor(self);
}
