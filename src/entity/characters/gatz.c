#include "character_attack_tables.h"
#include "character_functions.h"
#include "player_struct.h"
#include "random.h"
#include "walk_routes.h"
#include "world_units.h"
#include "angles.h"
#include "balfura_geetz_gatz_data.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "face_animation.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "gatz_scene_states.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "weapon_functions.h"
#include "entity_shadows.h"
#include "collision_shape.h"
#include "world_functions.h"
#include "opening_character_calls.h"
#include "machine_functions.h"
#include "entity_animation_functions.h"
#include "sound_names.h"

/* 0x800EADB0 */
void Gatz_GrampsShipScene_HoldPose(Actor *self, struct EventScene *scene)
{
    int attached;
    GatzSceneData *data = GATZ_SCENE_DATA(self);
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_gatzGrampsShipSceneCollisionShape;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 2;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        *(volatile uint16_t *)&self->acceleration.x = 0;
        data->animationFrame = 0;
        Gatz_GrampsShipScene_SpawnYuna(self);
    }
}

/* 0x800EB030 */
void Gatz_AfterForbiddenIsland_Variant0_FlyAwayOnCue3(Actor *self)
{
    switch (g_eventScene.actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 1;
            self->rotation.roll = -256;
            self->velocity.z = -2048;
            self->acceleration.x = 0;
            self->acceleration.z = 0;
            break;
        case 30:
            self->acceleration.x = -12;
            break;
        case 50:
            self->acceleration.z = -32;
            break;
        case 70:
            self->acceleration.x = 0;
            break;
        case 85:
            self->acceleration.z = 0;
    }
    self->rotation.pitch += self->acceleration.x;
    self->rotation.roll += self->acceleration.z;
    MoveEntityByRotation((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800EAEE4 */
void Gatz_AfterForbiddenIsland_InitAndRunVariantState(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->velocity.z = 0;
    self->velocity.y = 0;
    self->velocity.x = 0;
    self->acceleration.z = 0;
    self->acceleration.y = 0;
    self->acceleration.x = 0;
    self->turnSpeed = 0;
    self->pitchSpeed = 0;
    self->turnAcceleration = 0;
    self->pitchAcceleration = 0;
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    Gatz_AfterForbiddenIsland_RunVariantStateAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EAC18 */
void Gatz_GrampsShipScene_FlyByOnCues(Actor *self, EventScene *scene)
{
    GatzSceneData *work = GATZ_SCENE_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzGrampsShipSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 3;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            *(volatile uint16_t *)&self->acceleration.x = 0;
            work->animationFrame = 0;
            Gatz_GrampsShipScene_SpawnYuna(self);
            break;
        case 1:
            break;
        default:
            return;
    }
    switch (scene->cueTime) {
        case 1:
            self->animation = 3;
            FIObjectPlaced(self); /* frame interpolation */
            self->position.components.x.value = 0;
            self->position.components.y.value = -0x4000000;
            self->position.components.z.value = 0;
            self->rotation.heading = ANGLE_180;
            self->velocity.y = 64000;
            self->velocity.z = 1536;
            self->acceleration.y = 0;
            self->acceleration.z = 0;
            return;
        case 24:
            self->animation = 4;
            return;
        case 25:
            self->acceleration.y = 102;
            self->acceleration.z = -102;
            return;
        case 40:
            self->animation = 4;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->acceleration.y = 0;
            self->acceleration.z = 0;
            return;
        case 41:
            self->acceleration.y = 307;
            self->acceleration.z = -307;
            return;
        case 50:
            self->animation = 5;
            self->velocity.y = 3072;
            self->velocity.z = -3072;
    }
}

/* 0x800EAFB4 */
void Gatz_GrampsShipScene_SpawnYuna(Actor *self)
{
    Actor *yuna;
    yuna = CreateActor();
    if (yuna != 0) {
        yuna->type = 0x2f;
        yuna->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN | ENTITY_COMBINE_MATRIX);
        yuna->subtype = 0;
        yuna->variant = self->variant;
        yuna->statsRow = 0;
        yuna->spawn.spawnSettings = 0;
        yuna->previousPosition = self->position.coordinates;
        yuna->position.coordinates = yuna->previousPosition;
        yuna->rotation.roll = 0;
        yuna->rotation.heading = 0;
        yuna->rotation.pitch = 0;
        SAVE_PREVIOUS_FACING(yuna);
        yuna->spawn.settings.spawnSetting = self->index;
        self->spawn.settings.spawnSetting = yuna->index;
    }
}

/* 0x800ECA10 */
void Gatz_OpeningPart2_RiseToHeight(Actor *self, struct EventScene *scene)
{
    int attached;
    GatzSceneData *data = GATZ_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFrame = 0;
            self->rotation.pitch = -ANGLE_90;
            break;
        case 1:
            if (self->position.components.y.parts.units > -2560) {
                self->position.components.y.parts.units -= 204;
                return;
            }
            ENTITY_START_STATE(self, 2);
            break;
        case 2:
            break;
    }
}

/* 0x800EAA10 */
void Gatz_GrampsShipScene_ShrinkAwayThenFire(Actor *self, EventScene *scene)
{
    int attached;
    GatzSceneData *data = GATZ_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzGrampsShipSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            self->rotation.pitch = ANGLE_45;
            self->rotation.roll = 0;
            self->velocity.x = self->velocity.y = self->velocity.z = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            self->velocity.y = 4096;
            self->velocity.z = -4096;
            data->animationFrame = 0;
            Gatz_GrampsShipScene_SpawnYuna(self);
        case 1:
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 2 && (uint32_t)scene->cueTime - 2 < 15) {
                self->scale.x -= 16;
                self->scale.y -= 16;
                self->scale.z -= 16;
            }
            switch (scene->cueTime) {
                case 1:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.value = 0;
                    self->position.components.y.value = -0x8000000;
                    self->position.components.z.value = 0x8000000;
                    self->rotation.heading = 0;
                    self->velocity.y = 2048;
                    self->velocity.z = -2048;
                    break;
                case 17:
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.value = 0;
                    self->position.components.y.value = -0x8000000;
                    self->position.components.z.value = 0;
                    self->velocity.y = 0;
                    self->velocity.z = 0;
                    self->scale.z = 512;
                    self->scale.y = 512;
                    self->scale.x = 512;
                    data->frameCount = 0;
                    break;
            }
            if (scene->cueTime <= 21) {
                return;
            }
            Gatz_GrampsShipScene_SpawnSidePointUnits(self);
            data->frameCount++;
            return;
    }
}

/* 0x800ECADC */
void Gatz_OpeningPart2_TakeOffAndBankAway(Actor *self, EventScene *scene)
{
    GatzSceneData *data;
    Actor *yuna;
    data = GATZ_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFrame = 0;
            self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->rollSpeed = 0;
            yuna = CreateActor();
            if (yuna != 0) {
                yuna->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN | ENTITY_COMBINE_MATRIX);
                yuna->type = 0x2f;
                yuna->subtype = 0;
                yuna->variant = 2;
                yuna->statsRow = 0;
                yuna->spawn.owner = 0;
                yuna->previousPosition = self->position.coordinates;
                yuna->position.coordinates = yuna->previousPosition;
                yuna->rotation.roll = 0;
                yuna->rotation.heading = 0;
                yuna->rotation.pitch = 0;
                SAVE_PREVIOUS_FACING(yuna);
                yuna->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                yuna->spawn.settings.spawnSetting = self->index;
                self->spawn.settings.spawnSetting = yuna->index;
            }
            break;
        case 1:
            switch (self->step) {
                case 0:
                    PlaySoundAt(SOUND_GATZ_TAKE_OFF, &self->position.coordinates);
                    self->rotation.roll = 64;
                    self->velocity.y = -1024;
                    self->velocity.x = 0;
                    self->velocity.z = -128;
                    self->acceleration.y = 32;
                    self->acceleration.x = -8;
                    self->acceleration.z = 8;
                    self->step++;
                case 1:
                    if (self->velocity.y >= -32) {
                        self->acceleration.y = -48;
                        self->acceleration.x = -48;
                        self->acceleration.z = 48;
                        self->phase = 0;
                        self->step++;
                    }
                    break;
                case 2:
                    if (scene->cue == 9) {
                        if (self->phase == 0) {
                            PlaySoundAt(SOUND_GATZ_BANK_AWAY, &self->position.coordinates);
                            self->phase++;
                        }
                        if (scene->cueTime < 180) {
                            if (data->rollSpeed < 32) {
                                data->rollSpeed += 4;
                            }
                            if (self->rotation.roll > -640) {
                                self->rotation.roll -= data->rollSpeed;
                            } else {
                                self->rotation.roll = -640;
                            }
                        } else {
                            self->velocity.z = 0;
                            self->velocity.y = 0;
                            self->velocity.x = 0;
                            self->acceleration.z = 0;
                            self->acceleration.y = 0;
                            self->acceleration.x = 0;
                        }
                    } else if (scene->cue == 10) {
                        ENTITY_START_STATE(self, 2);
                    }
                    break;
            }
            break;
        case 2:
            if (scene->cue == 10 && scene->cueTime == 1) {
                ENTITY_START_STATE(self, 3);
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 512;
                self->position.components.y.parts.units = 0;
                self->position.components.z.parts.units = 1024;
                self->rotation.pitch = 0;
                self->rotation.heading = 1344;
                self->rotation.roll = 64;
                self->velocity.x = -64;
                self->velocity.y = -448;
                self->velocity.z = 128;
                self->acceleration.x = -32;
                self->acceleration.y = -32;
                self->acceleration.z = 32;
                data->rollSpeed = 0;
                PlaySoundAt(SOUND_GATZ_BANK_AWAY, &self->position.coordinates);
            }
            break;
        case 3:
            if (self->position.components.y.parts.units <= -160) {
                if (data->rollSpeed < 16) {
                    data->rollSpeed++;
                }
                if (self->rotation.roll > -256) {
                    self->rotation.roll -= data->rollSpeed;
                } else {
                    self->rotation.roll = -256;
                }
            }
            break;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800EA6A0 */
void UpdateGatz_GrampsShipScene(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GatzSceneData *data = GATZ_SCENE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_gatzGrampsShipSceneVariants[self->variant](self, &g_eventScene);
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, data->animationFrame);
            return;
        }
        if ((data->animationFlags & (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800F5F18 */
CollisionShape g_gatzOpeningPart2CollisionShape = { -256, 256, -128, 128, -256, 256 };

/* 0x800F56B8 */
CollisionShape g_gatzGrampsShipSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800EC904 */
void UpdateGatz_OpeningPart2(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GatzSceneData *data = GATZ_SCENE_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_gatzOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation != self->previousAnimation || (data->animationFlags & SCENE_ACTOR_HOLD_ANIMATION)) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                          (data->animationFlags & SCENE_ACTOR_HOLD_ANIMATION) ? data->heldFrame
                                                                                              : data->animationFrame);
    } else {
        StepPrimaryAnimation(self);
    }
}

/* 0x800ECF24 */
void Gatz_OpeningPart2_ReappearAndFlyOff(Actor *self, EventScene *scene)
{
    GatzSceneData *data;
    Actor *yuna;
    int sound;
    data = GATZ_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_gatzOpeningPart2CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            data->animationFrame = 0;
            self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->rollSpeed = 0;
            data->soundStep = 1;
            data->sound = 0;
            data->soundPitch = 0;
            yuna = CreateActor();
            if (yuna != 0) {
                yuna->type = 0x2f;
                yuna->subtype = 0;
                yuna->variant = 3;
                yuna->statsRow = 0;
                yuna->spawn.owner = 0;
                yuna->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN | ENTITY_COMBINE_MATRIX;
                yuna->previousPosition = self->position.coordinates;
                yuna->position.coordinates = yuna->previousPosition;
                yuna->rotation.roll = 0;
                yuna->rotation.heading = 0;
                yuna->rotation.pitch = 0;
                SAVE_PREVIOUS_FACING(yuna);
                yuna->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
                yuna->spawn.settings.spawnSetting = self->index;
                self->spawn.settings.spawnSetting = yuna->index;
            }
            break;
        case 1:
            if (scene->cue == 12) {
                switch (scene->cueTime) {
                    default:
                        break;
                }
            } else if (scene->cue == 13) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 13) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 3;
                        data->animationFrame = 0;
                        break;
                }
            } else if (scene->cue == 14) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 14) {
                switch (scene->cueTime) {
                    case 1:
                        data->soundStep = 0;
                        self->flags &= ~ENTITY_VISIBLE;
                        break;
                }
            } else if (scene->cue == 15) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cue == 15) {
                switch (scene->cueTime) {
                    case 1:
                        data->soundStep = 1;
                        self->flags |= ENTITY_VISIBLE;
                        self->animation = 3;
                        self->previousAnimation = ANIMATION_NONE;
                        data->animationFrame = 0;
                        break;
                    case 101:
                        self->animation = 2;
                        data->animationFrame = 0;
                        break;
                    case 124:
                        self->velocity.y = 275;
                        self->velocity.z = -1158;
                        break;
                    case 160:
                        self->animation = 0;
                        data->animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.y.parts.units = -512;
                        self->position.components.z.parts.units = -512;
                        self->velocity.y = 0;
                        self->velocity.z = 0;
                        data->rollSpeed = 0;
                        break;
                    case 161:
                        ENTITY_START_STATE(self, 5);
                        break;
                }
            }
            break;
        case 5:
            switch (self->step) {
                case 0:
                    self->velocity.y = -384;
                    self->velocity.x = -128;
                    self->velocity.z = 384;
                    self->acceleration.y = -128;
                    self->acceleration.x = -8;
                    self->acceleration.z = 32;
                    data->rollSpeed = 0;
                    self->step++;
                    break;
                case 1:
                    if (self->position.components.y.parts.units <= -1280) {
                        if (data->rollSpeed < 16) {
                            data->rollSpeed += 2;
                        }
                        if (self->rotation.roll > -128) {
                            self->rotation.roll -= data->rollSpeed;
                        }
                        if (self->rotation.roll <= -64) {
                            self->acceleration.x = 0;
                        }
                    }
                    if (self->velocity.y <= -1024) {
                        self->acceleration.y = 0;
                        self->acceleration.z = 0;
                    }
                    break;
                /* Any number above 1 compiles the same here. */
                case 2:
                    break;
            }
            break;
    }
    switch (data->soundStep) {
        case 0:
            break;
        case 1:
            sound = StartLoopingSoundAt(SOUND_GATZ_FLYING, 0, data->soundPitch);
            data->sound = sound;
            if (sound != 0) {
                data->soundStep = 2;
            }
            break;
        case 2:
            MoveLoopingSound(data->sound, 0, data->soundPitch);
            break;
    }
    self->velocity.x += self->acceleration.x;
    self->velocity.y += self->acceleration.y;
    self->velocity.z += self->acceleration.z;
    MoveEntityLocal(self, self->velocity.x, self->velocity.y, self->velocity.z);
}

extern ActorFunc g_gatzAfterForbiddenIslandStates[];

/* 0x800EAE40 */
void UpdateGatz_AfterForbiddenIsland(Actor *self)
{
    g_gatzAfterForbiddenIslandData = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_gatzAfterForbiddenIslandStates[self->state](self);
}

extern ActorFunc *g_gatzAfterForbiddenIslandSceneSteps[];

/* 0x800EAF88 */
void Gatz_AfterForbiddenIsland_RunVariantStateAndAnimate(Actor *self)
{
    g_gatzAfterForbiddenIslandSceneSteps[self->variant][(signed char)g_eventScene.actorTimeData.actor.actorCue](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800EB10C */
void Gatz_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_gatzAfterForbiddenIslandData->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_gatzAfterForbiddenIslandData->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_gatzAfterForbiddenIslandData, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_gatzAfterForbiddenIslandData, cues[0]->animation, cues[0]->step);
            }
            g_gatzAfterForbiddenIslandData->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}
