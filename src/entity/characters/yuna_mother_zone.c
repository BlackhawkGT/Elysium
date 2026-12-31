#include "angles.h"
#include "audio_state.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "libgte.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_part_group.h"
#include "opening_character_calls.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "ps1_libgte.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"
#include "yuna_after_forbidden_island_scene.h"
#include "yuna_after_geetz_scene.h"
#include "yuna_mother_zone.h"
#include "yuna_opening.h"
#include "yuna_sulphur_scene.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EA374 */
void Yuna_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_yunaMotionTrack, g_yunaAfterForbiddenIslandEyeAnimations,
                              g_yunaAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_yunaMotionTrack, 0, 0);
    SetMouthAnimation(g_yunaMotionTrack, 0, 0);
    Yuna_AfterForbiddenIsland_RunSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EA45C */
void Yuna_AfterForbiddenIsland_RunSceneStep(Actor *self)
{
    g_yunaAfterForbiddenIslandSceneSteps[self->variant][(signed char)g_eventScene.actorTimeData.actor.actorCue](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_yunaMotionTrack->faceData.face);
}

/* 0x800E950C */
void Yuna_InitSceneActor(Actor *self, EventScene *scene)
{
    SceneActorData *track;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    track = SCENE_ACTOR_DATA(self);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -256;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    track->motionCueIndicesData.animationStart = 0;
    track->shadowXData.key.cuePlayed = 0;
    track->shadowXData.keys = 0;
    InitializeDualMotionTrack(track, g_yunaEyeAnimations, g_yunaMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Yuna_PickSceneMotion(self, scene);
}

/* 0x800EB824 */
void Yuna_OpeningPart2_Variant1(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int frame;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.x = 0;
            self->velocity.z = 0;
            self->parts[7].display &= ~PART_HIDDEN;
            self->parts[17].display |= PART_HIDDEN;
            InitializeDualMotionTrack(data, g_yunaOpeningPart2EyeAnimations, g_yunaOpeningPart2MouthAnimations);
            SetEyeAnimation(data, 1, 0);
            SetMouthAnimation(data, 1, 0);
            break;
        case 1:
            if (scene->cue == 5) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 6;
                        data->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.z.parts.units = 860;
                        self->rotation.heading = 960;
                        break;
                    case 31:
                        SetEyeAnimation(data, 4, 0);
                        break;
                    case 36:
                        self->velocity.z = 45;
                        break;
                    case 44:
                        self->animation = 7;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 61:
                        self->animation = 8;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 512;
                        self->position.components.z.parts.units = 800;
                        self->rotation.heading = ANGLE_90;
                        SetEyeAnimation(data, 0, 0);
                        SetMouthAnimation(data, 2, 0);
                        ENTITY_START_STATE(self, 2);
                        break;
                }
            }
            break;
        case 2:
            if (scene->cue == 6 && scene->cueTime == 1) {
                self->velocity.z = 0;
            } else if (scene->cue == 7) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 8;
                        self->previousAnimation = ANIMATION_NONE;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 3434;
                        self->position.components.z.parts.units = 800;
                        self->rotation.heading = 320;
                        self->velocity.z = 45;
                        SetEyeAnimation(data, 0, 0);
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 61:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 91:
                        SetEyeAnimation(data, 4, 0);
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 96:
                        self->animation = 9;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 117:
                        self->velocity.z = 0;
                        break;
                    case 151:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 191:
                        SetEyeAnimation(data, 4, 0);
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 334:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 371:
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 381:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 401:
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 446:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 451:
                        SetEyeAnimation(data, 4, 0);
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 466:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 501:
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 561:
                        SetMouthAnimation(data, 1, 0);
                        break;
                    case 616:
                        self->animation = 10;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(data, 5, 0);
                        SetMouthAnimation(data, 3, 0);
                        break;
                    case 631:
                        SetMouthAnimation(data, 1, 0);
                        break;
                }
            } else if (scene->cue == 8) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 9) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 11;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 3552;
                        self->position.components.y.parts.units = 0;
                        self->position.components.z.parts.units = 1624;
                        self->rotation.heading = 256;
                        self->velocity.x = 0;
                        self->velocity.z = 0;
                        break;
                    case 7:
                        self->velocity.x = 204;
                        self->velocity.z = 119;
                        break;
                    case 8:
                        Yuna_SpawnCutsceneBattleEffect(3552, 1688, 3669, 1688, 0xa, 0x14);
                        break;
                    case 17:
                        self->velocity.x = -353;
                        self->velocity.z = 119;
                        break;
                    case 18:
                        Yuna_SpawnCutsceneBattleEffect(3669, 1688, 3529, 1795, 0xa, 0x14);
                        break;
                    case 28:
                        Yuna_SpawnCutsceneBattleEffect(3529, 1795, 3715, 1766, 0xa, 0xa);
                        break;
                    case 37:
                        self->velocity.x = -353;
                        self->velocity.z = 119;
                        break;
                    case 38:
                        Yuna_SpawnCutsceneBattleEffect(3715, 1766, 3574, 1880, 0xa, 0xa);
                        break;
                    case 27:
                    case 47:
                        self->velocity.x = 353;
                        self->velocity.z = 119;
                        break;
                    case 55:
                        self->velocity.x = 88;
                        break;
                    case 15:
                    case 25:
                    case 35:
                    case 45:
                    case 60:
                        self->velocity.x = 0;
                        self->velocity.z = 0;
                        break;
                }
                frame = scene->cueTime;
                if (frame >= 28 && frame <= 54) {
                    self->position.components.y.parts.units = g_yunaOpeningPart2HopHeights[frame - 28];
                } else {
                    self->position.components.y.parts.units = 0;
                }
            }
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    }
}

/* 0x800EBE38 */
void Yuna_OpeningPart2_Variant2(Actor *self, struct EventScene *context)
{
    VECTOR scale;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    EntityHeader *owner;
    ModelPartGroup *ownerPart;
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaOpeningPart2CollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 15;
        self->previousAnimation = ANIMATION_NONE;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        self->parts[7].display &= ~PART_HIDDEN;
        self->parts[17].display |= PART_HIDDEN;
        InitializeDualMotionTrack(motion, g_yunaOpeningPart2EyeAnimations, g_yunaOpeningPart2MouthAnimations);
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 1, 0);
    }
    owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    if (!(owner->flags & ENTITY_ACTIVE)) {
        RemoveActor(self);
        return;
    }
    ownerPart = GetModelPartGroup(owner, 0);
    *(MatrixCopy *)&self->matrix = *(MatrixCopy *)&ownerPart->matrices;
    /* Map scale levels run from 0 to 2. */
    scale.x = 4096u << (3 - g_mapScaleShift);
    scale.y = 4096u << (3 - g_mapScaleShift);
    scale.z = 4096u << (3 - g_mapScaleShift);
    ScaleMatrix(&self->matrix, &scale);
    FIObjectCarried(self, owner); /* frame interpolation */
    self->position.components.x.parts.units = ownerPart->positions[0].x >> g_mapScaleShift;
    self->position.components.y.parts.units = ownerPart->positions[0].y >> g_mapScaleShift;
    self->position.components.z.parts.units = ownerPart->positions[0].z >> g_mapScaleShift;
}

/* 0x800E9618 */
void Yuna_PickSceneMotion(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (scene->cue) {
        case 0:
            if (scene->cueTime == 133) {
                data->shadowXData.key.cuePlayed = 1;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue0EyeCues, g_yunaSulphurBottomCue0MouthCues);
            return;
        case 1:
            if (scene->cueTime == 235) {
                self->animation = 2;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue1EyeCues, g_yunaSulphurBottomCue1MouthCues);
            return;
        case 2:
            if (scene->cueTime == 788) {
                self->animation = 3;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue2EyeCues, g_yunaSulphurBottomCue2MouthCues);
            return;
        case 4:
            switch (scene->cueTime) {
                case 10:
                    self->animation = 4;
                    break;
                case 558:
                    self->animation = 5;
                    break;
                case 584:
                    self->animation = 6;
                    break;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue4EyeCues, g_yunaSulphurBottomCue4MouthCues);
            return;
        case 5:
            if (scene->cueTime == 10) {
                self->animation = 7;
                return;
            }
            break;
        case 6:
            switch (scene->cueTime) {
                case 10:
                    self->animation = 8;
                    break;
                case 253:
                    self->animation = 9;
                    break;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue6EyeCues, g_yunaSulphurBottomCue6MouthCues);
            return;
        case 7:
            if (scene->cueTime == 5) {
                self->animation = 10;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue7EyeCues, g_yunaSulphurBottomCue7MouthCues);
            return;
        case 8:
            if (scene->cueTime == 829) {
                self->animation = 11;
            }
            Yuna_PickMotionTracks(self, g_yunaSulphurBottomCue8EyeCues, g_yunaSulphurBottomCue8MouthCues);
    }
}

/* 0x800E9814 */
void Yuna_PickMotionTracks(Actor *self, FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    SceneActorData *motion = (SceneActorData *)&self->data;
    FaceCue *primaryKey;
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    if (g_eventSceneFrame == 0) {
        motion->shadowXData.keys = 0;
    }
    primaryKey = primaryKeys + motion->shadowXData.key.primaryKey;
    nextKeys[0] = primaryKey;
    nextKeys[1] = secondaryKeys + motion->shadowXData.key.secondaryKey;
    for (i = 0; i < 2; i++) {
        key = nextKeys[i];
        if (key->frame != FACE_CUES_END && key->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(motion, key->animation, key->step);
            } else {
                SetEyeAnimation(motion, nextKeys[0]->animation, nextKeys[0]->step);
            }
            motion->shadowXData.keyIndices[i]++;
        }
    }
}

/* 0x800E7F10 */
void Yuna_MotherZone_PlayCue6Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (scene->cue == 6) {
        switch (scene->cueTime) {
            case 1:
                break;
            case 81:
                self->animation = 11;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(motion, 4, 0);
                break;
            case 201:
                HoldMouth(self, motion, 0);
                break;
            case 421:
                self->animation = 12;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, motion, 9);
                SetMouthAnimation(motion, 2, 0);
                break;
            case 471:
                HoldMouth(self, motion, 9);
                break;
        }
        return;
    } else {
        ENTITY_START_STATE(self, 5);
    }
}

/* 0x800EC410 */
void Yuna_SpawnCutsceneBattleEffect(uint16_t startX, uint16_t startZ, uint16_t endX, uint16_t endZ, int setting,
                                    int setting2)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        unit->type = 0xf;
        unit->variant = 0;
        /* This effect reads its four fields as a start and an end point on the ground. */
        unit->position.x = startX;
        unit->position.y = startZ;
        unit->position.z = endX;
        unit->extra.heading = endZ;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting2 = setting2;
        unit->spawn.values.spawnValue2 = 0x70;
    }
}

/* 0x800E75BC */
void Yuna_MotherZone_InitAndPlayCue2Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    Unit *effect;
    if (self->step == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaMotherZoneCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        self->step = 1;
        self->phase = 0;
        self->subPhase = 0;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_yunaMotherZoneEyeAnimations, g_yunaMotherZoneMouthAnimations);
        HoldEyes(self, motion, 0);
        HoldMouth(self, motion, 3);
        motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 0;
        effect = CreateStageUnit();
        if (effect != 0) {
            effect->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            effect->type = 0x24;
            effect->variant = 0;
            effect->spawnFlags |= 6;
            effect->position.x = self->position.components.x.parts.units;
            effect->position.y = self->position.components.y.parts.units;
            effect->position.z = self->position.components.z.parts.units;
            effect->extra.stopDistance = 0;
        }
    }
    if (scene->cue == 2) {
        switch (scene->cueTime) {
            /* Any number below 81 compiles the same here. */
            case 1:
                break;
            case 81:
                SetEyeAnimation(motion, 0, 0);
                SetMouthAnimation(motion, 0, 0);
                return;
            case 121:
                self->animation = 1;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                self->velocity.z = -65;
                return;
            case 134:
                self->animation = 2;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                return;
            case 141:
                HoldMouth(self, motion, 0);
                return;
            case 171:
                HoldEyes(self, motion, 3);
                HoldMouth(self, motion, 3);
                return;
            case 191:
                SetMouthAnimation(motion, 1, 0);
                return;
            case 201:
                HoldMouth(self, motion, 3);
                return;
            case 221:
                SetMouthAnimation(motion, 1, 0);
                return;
            case 210:
                self->animation = 3;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                return;
            case 216:
                self->velocity.z = 0;
                return;
            case 291:
                HoldMouth(self, motion, 3);
                return;
            case 331:
                SetMouthAnimation(motion, 1, 0);
                return;
            case 391:
                HoldMouth(self, motion, 3);
                return;
            case 411:
                SetEyeAnimation(motion, 1, 0);
                return;
            case 441:
                SetMouthAnimation(motion, 1, 0);
                return;
            case 481:
                HoldMouth(self, motion, 3);
                return;
            case 501:
                HoldEyes(self, motion, 6);
                SetMouthAnimation(motion, 2, 0);
                return;
            case 547:
                HoldMouth(self, motion, 7);
                return;
        }
    } else {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800E7940 */
void Yuna_MotherZone_PlayCue3Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (scene->cue == 3) {
        switch (scene->cueTime) {
            case 1:
                HoldEyes(self, motion, 10);
                HoldMouth(self, motion, 7);
                return;
        }
    } else {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800E79B0 */
void Yuna_MotherZone_PlayCue4Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (scene->cue == 4) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 4;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldMouth(self, motion, 11);
                break;
            case 21:
                SetMouthAnimation(motion, 3, 0);
                break;
            case 51:
                HoldMouth(self, motion, 7);
                break;
            case 101:
                self->animation = 5;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, motion, 10);
                SetMouthAnimation(motion, 2, 0);
                break;
            case 121:
                HoldMouth(self, motion, 7);
                break;
            case 131:
                HoldMouth(self, motion, 9);
                break;
            case 151:
                SetMouthAnimation(motion, 2, 0);
                break;
            case 181:
                HoldMouth(self, motion, 7);
                break;
            case 201:
                HoldEyes(self, motion, 3);
                SetMouthAnimation(motion, 1, 0);
                break;
            case 261:
                HoldMouth(self, motion, 3);
                break;
            case 271:
                SetMouthAnimation(motion, 1, 0);
                break;
            case 371:
                HoldMouth(self, motion, 3);
                break;
            case 391:
                SetEyeAnimation(motion, 1, 0);
                break;
            case 411:
                HoldEyes(self, motion, 7);
                SetMouthAnimation(motion, 1, 0);
                break;
            case 496:
                HoldMouth(self, motion, 3);
                break;
            case 511:
                SetMouthAnimation(motion, 1, 0);
                break;
            case 563:
                HoldMouth(self, motion, 3);
                break;
            case 691:
                self->animation = 6;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, motion, 13);
                HoldMouth(self, motion, 7);
                break;
            case 721:
                SetEyeAnimation(motion, 4, 0);
                break;
            case 991:
                self->animation = 7;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, motion, 13);
                HoldMouth(self, motion, 7);
                break;
        }
    } else {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800E7C4C */
void Yuna_MotherZone_PlayCue5Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (scene->cue == 5) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 8;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(motion, 5, 0);
                break;
            case 16:
                HoldMouth(self, motion, 6);
                break;
            case 31:
                SetMouthAnimation(motion, 5, 0);
                break;
            case 119:
                HoldMouth(self, motion, 6);
                break;
            case 141:
                SetEyeAnimation(motion, 4, 0);
                break;
            case 161:
                SetMouthAnimation(motion, 5, 0);
                break;
            case 221:
                HoldMouth(self, motion, 6);
                break;
            case 241:
                SetMouthAnimation(motion, 5, 0);
                break;
            case 317:
                HoldMouth(self, motion, 6);
                break;
            case 331:
                SetEyeAnimation(motion, 4, 0);
                break;
            case 361:
                self->animation = 9;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(motion, 5, 0);
                break;
            case 453:
                HoldMouth(self, motion, 6);
                break;
            case 471:
                SetEyeAnimation(motion, 4, 0);
                break;
            case 491:
                SetMouthAnimation(motion, 5, 0);
                break;
            case 551:
                HoldMouth(self, motion, 6);
                break;
            case 561:
                SetMouthAnimation(motion, 5, 0);
                break;
            case 607:
                HoldMouth(self, motion, 6);
                break;
            case 631:
                HoldEyes(self, motion, 13);
                HoldMouth(self, motion, 0);
                break;
            case 651:
                self->animation = 10;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(motion, 4, 0);
                break;
            case 671:
                HoldMouth(self, motion, 0);
                break;
            case 681:
                SetEyeAnimation(motion, 4, 0);
                break;
            case 701:
                SetMouthAnimation(motion, 4, 0);
                break;
            case 771:
                HoldMouth(self, motion, 0);
                break;
            case 791:
                SetMouthAnimation(motion, 4, 0);
                break;
            case 831:
                HoldMouth(self, motion, 0);
                break;
        }
    } else {
        ENTITY_START_STATE(self, 4);
    }
}

/* 0x800E8014 */
void Yuna_MotherZone_PlayCue7Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (scene->cue == 7) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 13;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, motion, 8);
                SetMouthAnimation(motion, 1, 0);
                return;
            case 81:
                SetMouthAnimation(motion, 1, 0);
                return;
            case 61:
            case 199:
                HoldMouth(self, motion, 3);
                break;
        }
    }
}

/* 0x800E8454 */
void Yuna_AfterGeetzBattle_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaAfterGeetzBattleCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_yunaAfterGeetzBattleEyeAnimations, g_yunaAfterGeetzBattleMouthAnimations);
        HoldEyes(self, motion, 0);
        HoldMouth(self, motion, 0);
    }
    switch (scene->cueTime) {
        /* No action on the first frame of the cue. */
        case 1:
            break;
        case 111:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 141:
            HoldMouth(self, motion, 0);
            break;
        case 151:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 171:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 241:
            HoldMouth(self, motion, 0);
            break;
        case 261:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 361:
            HoldMouth(self, motion, 0);
            break;
        case 401:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 411:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 419:
            HoldMouth(self, motion, 0);
            break;
        case 431:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 524:
            HoldMouth(self, motion, 0);
            break;
        case 531:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 551:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 581:
            HoldMouth(self, motion, 0);
            break;
        case 591:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 661:
            HoldMouth(self, motion, 0);
            break;
        case 711:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 761:
            HoldMouth(self, motion, 0);
            break;
        case 781:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 841:
            HoldMouth(self, motion, 0);
            break;
        case 861:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 881:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 921:
            HoldMouth(self, motion, 0);
            break;
        case 951:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 981:
            self->animation = 1;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 1, 0);
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1014:
            self->rotation.heading += 1365;
            self->animation = 2;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = -46;
            break;
    }
}

/* 0x800E9BF4 */
void Yuna_SulphurBottomScene_PlayCue6Motion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_yunaSulphurBottomSceneEyeAnimations,
                                      g_yunaSulphurBottomSceneMouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
            return;
        case 1:
            if (scene->cue == 5) {
                break;
            }
            if (scene->cue == 6) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            if (scene->cue == 6) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        return;
                    case 16:
                        SetMouthAnimation(motion, 0, 0);
                        return;
                    case 76:
                        HoldMouth(self, motion, 0);
                        return;
                    case 81:
                        SetEyeAnimation(motion, 0, 0);
                        return;
                    case 111:
                        SetEyeAnimation(motion, 1, 0);
                        return;
                    case 121:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        return;
                    case 131:
                        SetMouthAnimation(motion, 1, 0);
                        return;
                    case 171:
                        HoldMouth(self, motion, 3);
                        return;
                }
            } else if (scene->cue == 7) {
                /* State 2 again, not 3, so the cue 7 motion below never plays. */
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 3:
            if (scene->cue == 7) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 3;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        HoldEyes(self, motion, 3);
                        HoldMouth(self, motion, 0);
                }
            }
    }
}

/* 0x800E9E5C */
void Yuna_SulphurBottomScene_HoldPoseUntilCue2(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            self->animation = 5;
            ENTITY_START_STATE(self, 1);
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_yunaSulphurBottomSceneEyeAnimations,
                                      g_yunaSulphurBottomSceneMouthAnimations);
            HoldEyes(self, motion, 3);
            HoldMouth(self, motion, 0);
            break;
        case 1:
            if (scene->cue == 2) {
                ENTITY_START_STATE(self, 2);
                return;
            }
            break;
        case 2:
            return;
    }
}

/* 0x800E9F50 */
void Yuna_SulphurBottomScene_HoldPose(Actor *self, struct EventScene *context)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaSulphurBottomSceneCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 5;
        self->previousAnimation = ANIMATION_NONE;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_yunaSulphurBottomSceneEyeAnimations,
                                  g_yunaSulphurBottomSceneMouthAnimations);
        HoldEyes(self, motion, 3);
        HoldMouth(self, motion, 0);
    }
}

/* 0x800EA010 */
void Yuna_SulphurBottomScene_ChangeFaceAtTime21(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_yunaSulphurBottomSceneEyeAnimations,
                                      g_yunaSulphurBottomSceneMouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
        case 1:
            if (scene->cueTime == 21) {
                HoldEyes(self, motion, 5);
                HoldMouth(self, motion, 6);
            }
            break;
    }
}

/* 0x800EA11C */
void Yuna_SulphurBottomScene_PlayCuedMotion(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaSulphurBottomSceneCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 7;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_yunaSulphurBottomSceneEyeAnimations,
                                      g_yunaSulphurBottomSceneMouthAnimations);
            break;
        case 1:
            break;
        default:
            return;
    }
    switch (scene->cueTime) {
        case 1:
            SetEyeAnimation(motion, 2, 0);
            SetMouthAnimation(motion, 2, 0);
            return;
        case 56:
            HoldMouth(self, motion, 7);
            return;
        case 131:
            self->animation = 8;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 3, 0);
            HoldMouth(self, motion, 10);
            return;
        case 161:
            self->animation = 9;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            HoldEyes(self, motion, 10);
            HoldMouth(self, motion, 3);
            return;
        case 191:
            self->animation = 10;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            return;
        case 271:
            HoldEyes(self, motion, 10);
            SetMouthAnimation(motion, 1, 0);
            return;
        case 321:
            HoldMouth(self, motion, 3);
            return;
        case 331:
            self->animation = 11;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 4, 0);
            return;
        case 341:
            SetMouthAnimation(motion, 0, 0);
            return;
        case 391:
            HoldMouth(self, motion, 0);
    }
}

/* 0x800F1E20 */
CollisionShape g_yunaAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5520 */
CollisionShape g_yunaSulphurBottomSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F924C */
FaceCue g_yunaSulphurBottomCue0EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 148, 1, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9258 */
FaceCue g_yunaSulphurBottomCue0MouthCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 148, 1, 0 },
    /* 2 */ { 174, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9268 */
FaceCue g_yunaSulphurBottomCue1EyeCues[4] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 80, 2, 0 },
    /* 2 */ { 235, 3, 0 },
    /* 3 */ { FACE_CUES_END, 3, 0 },
};

/* 0x800F9278 */
FaceCue g_yunaSulphurBottomCue1MouthCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 80, 1, 0 },
    /* 2 */ { 175, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9288 */
FaceCue g_yunaSulphurBottomCue2EyeCues[5] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 5, 3, 0 },
    /* 2 */ { 143, 3, 0 },
    /* 3 */ { 339, 3, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F929C */
FaceCue g_yunaSulphurBottomCue2MouthCues[10] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 5, 2, 0 },
    /* 2 */ { 118, 9, 0 },
    /* 3 */ { 143, 2, 0 },
    /* 4 */ { 214, 9, 0 },
    /* 5 */ { 339, 2, 0 },
    /* 6 */ { 408, 9, 0 },
    /* 7 */ { 688, 2, 0 },
    /* 8 */ { 808, 9, 0 },
    /* 9 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F92C4 */
FaceCue g_yunaSulphurBottomCue4EyeCues[10] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 20, 3, 0 },
    /* 2 */ { 70, 3, 0 },
    /* 3 */ { 210, 3, 0 },
    /* 4 */ { 328, 12, 0 },
    /* 5 */ { 418, 12, 0 },
    /* 6 */ { 538, 12, 0 },
    /* 7 */ { 558, 4, 0 },
    /* 8 */ { 584, 5, 0 },
    /* 9 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F92EC */
FaceCue g_yunaSulphurBottomCue4MouthCues[8] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 10, 2, 0 },
    /* 2 */ { 28, 9, 0 },
    /* 3 */ { 318, 3, 0 },
    /* 4 */ { 393, 4, 0 },
    /* 5 */ { 584, 3, 0 },
    /* 6 */ { 734, 4, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F930C */
FaceCue g_yunaSulphurBottomCue6EyeCues[5] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 95, 7, 0 },
    /* 2 */ { 377, 7, 0 },
    /* 3 */ { 487, 7, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9320 */
FaceCue g_yunaSulphurBottomCue6MouthCues[12] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 10, 6, 0 },
    /* 2 */ { 95, 5, 0 },
    /* 3 */ { 205, 6, 0 },
    /* 4 */ { 229, 5, 0 },
    /* 5 */ { 243, 6, 0 },
    /* 6 */ { 277, 5, 0 },
    /* 7 */ { 417, 6, 0 },
    /* 8 */ { 569, 5, 0 },
    /* 9 */ { 571, 6, 0 },
    /* 10 */ { 622, 5, 0 },
    /* 11 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9350 */
FaceCue g_yunaSulphurBottomCue7EyeCues[7] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 5, 8, 0 },
    /* 2 */ { 95, 8, 0 },
    /* 3 */ { 215, 8, 0 },
    /* 4 */ { 305, 8, 0 },
    /* 5 */ { 415, 8, 0 },
    /* 6 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F936C */
FaceCue g_yunaSulphurBottomCue7MouthCues[8] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 5, 7, 0 },
    /* 2 */ { 108, 5, 0 },
    /* 3 */ { 143, 7, 0 },
    /* 4 */ { 221, 5, 0 },
    /* 5 */ { 266, 7, 0 },
    /* 6 */ { 477, 5, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F938C */
FaceCue g_yunaSulphurBottomCue8EyeCues[10] = {
    /* 0 */ { 0, 9, 0 },
    /* 1 */ { 60, 8, 0 },
    /* 2 */ { 120, 8, 0 },
    /* 3 */ { 360, 8, 0 },
    /* 4 */ { 470, 8, 0 },
    /* 5 */ { 550, 8, 0 },
    /* 6 */ { 610, 8, 0 },
    /* 7 */ { 740, 8, 0 },
    /* 8 */ { 829, 10, 0 },
    /* 9 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F93B4 */
FaceCue g_yunaSulphurBottomCue8MouthCues[13] = {
    /* 0 */ { 0, 8, 0 },
    /* 1 */ { 60, 7, 0 },
    /* 2 */ { 139, 8, 0 },
    /* 3 */ { 169, 7, 0 },
    /* 4 */ { 296, 8, 0 },
    /* 5 */ { 326, 7, 0 },
    /* 6 */ { 495, 8, 0 },
    /* 7 */ { 525, 7, 0 },
    /* 8 */ { 739, 8, 0 },
    /* 9 */ { 829, 8, 0 },
    /* 10 */ { 962, 7, 0 },
    /* 11 */ { 1025, 8, 0 },
    /* 12 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E82C4 */
void UpdateYuna_AfterGeetzBattle(Actor *self)
{
    extern ActorSceneFunc g_yunaAfterGeetzBattleVariants[];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaAfterGeetzBattleVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 1) != 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & 3) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800ECB98 */
void UpdateYuna_FrontOfBase(Actor *self)
{
    extern ActorSceneFunc g_yunaFrontOfBaseVariants[];
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaFrontOfBaseVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & 3) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800ECCC8 */
void Yuna_FrontOfBase_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaFrontOfBaseCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_yunaFrontOfBaseEyeAnimations, g_yunaFrontOfBaseMouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
        case 1:
            if (scene->cue == 0) {
                switch (scene->cueTime) {
                    /* Any number below 21 compiles the same here. */
                    case 1:
                        break;
                    case 21:
                        SetEyeAnimation(motion, 0, 0);
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 91:
                        HoldMouth(self, motion, 0);
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 1:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 111:
                        HoldMouth(self, motion, 0);
                        break;
                    case 141:
                        SetEyeAnimation(motion, 0, 0);
                        break;
                    case 151:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 171:
                        HoldMouth(self, motion, 0);
                        break;
                    case 181:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 226:
                        HoldMouth(self, motion, 0);
                        break;
                    case 251:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 291:
                        HoldMouth(self, motion, 0);
                        break;
                    case 301:
                        SetEyeAnimation(motion, 1, 0);
                        break;
                    case 321:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                    case 376:
                        HoldMouth(self, motion, 0);
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue != 2) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            return;
    }
}

/* 0x800EB55C */
void Yuna_OpeningPart2_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_yunaOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            InitializeDualMotionTrack(motion, g_yunaOpeningPart2EyeAnimations, g_yunaOpeningPart2MouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 6:
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 91:
                        self->flags &= ~ENTITY_VISIBLE;
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 2) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 2;
                        self->flags |= ENTITY_VISIBLE;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 0;
                        self->position.components.z.parts.units = 688;
                        self->velocity.z = -45;
                        self->parts[7].display &= ~PART_HIDDEN;
                        self->parts[17].display |= PART_HIDDEN;
                        break;
                    case 33:
                        self->animation = 3;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 4, 0);
                        break;
                    case 41:
                        self->velocity.z = 0;
                        break;
                    case 61:
                        SetEyeAnimation(motion, 0, 0);
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 641:
                        self->animation = 4;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 681:
                        self->animation = 5;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 171:
                    case 751:
                        SetMouthAnimation(motion, 0, 0);
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    }
}

/* 0x800E744C */
void UpdateYuna_MotherZone(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[4];
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaMotherZoneStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if (self->velocity.x != 0 || self->velocity.z != 0) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else if ((motion->motionCueIndicesData.animation.animationFlags & 3) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

extern ActorFunc g_yunaAfterForbiddenIslandStates[];

/* 0x800EA2D0 */
void UpdateYuna_AfterForbiddenIsland(Actor *self)
{
    g_yunaMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_yunaAfterForbiddenIslandStates[self->state](self);
}

extern ActorSceneFunc g_yunaOpeningPart2Variants[];

/* 0x800EB3B0 */
void UpdateYuna_OpeningPart2(Actor *self)
{
    unsigned int animation;
    int frame;
    int floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if ((self->animation != self->previousAnimation) ||
            ((motion->motionCueIndicesData.animation.animationFlags &
              (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0)) {
            animation = self->animation;
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                frame = motion->heldFrame;
            } else {
                frame = motion->motionCueIndicesData.animation.animationFrame;
            }
            SetPrimaryAnimationFrameAndUpdate(self, animation, frame);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x = self->position.components.x.parts.units + motion->shadowXData.shadow.shadowX;
            shadowCenter.y = self->position.components.y.parts.units + motion->shadowXData.shadow.shadowY;
            shadowCenter.z = self->position.components.z.parts.units + motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

extern Handler g_yunaSulphurBottomStates[];

/* 0x800E93DC */
void UpdateYuna_SulphurBottom(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_yunaSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (motion->shadowXData.key.cuePlayed != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->faceData.face);
}

/* 0x800E99BC */
void UpdateYuna_SulphurBottomScene(Actor *self)
{
    Actor *owner;
    ModelPartGroup *ownerPart;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int scale[4];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaSulphurBottomSceneVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        if ((owner->flags & ENTITY_ACTIVE) == 0) {
            RemoveActor(self);
            return;
        }
        self->scale.x = owner->scale.x;
        self->scale.y = owner->scale.y;
        self->scale.z = owner->scale.z;
        ownerPart = GetModelPartGroup(owner, 0);
        *(MatrixCopy *)&self->matrix = *(MatrixCopy *)&ownerPart->matrices;
        scale[0] = 4096 << (3 - g_mapScaleShift);
        scale[1] = 4096 << (3 - g_mapScaleShift);
        scale[2] = 4096 << (3 - g_mapScaleShift);
        ScaleMatrix(&self->matrix, (VECTOR *)scale);
        FIObjectCarried(self, owner); /* frame interpolation */
        self->position.components.x.parts.units = ownerPart->positions[0].x >> g_mapScaleShift;
        self->position.components.y.parts.units = ownerPart->positions[0].y >> g_mapScaleShift;
        self->position.components.z.parts.units = ownerPart->positions[0].z >> g_mapScaleShift;
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else if (motion->motionCueIndicesData.animation.animationFlags &
                   (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
    }
}
