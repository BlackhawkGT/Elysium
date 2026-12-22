#include "angles.h"
#include "barrell_scene.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_helpers.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "jakko.h"
#include "main_tables.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_state_views.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "reaverbot_functions.h"
#include "render_data.h"
#include "roll_cutscenes.h"
#include "roll_scene.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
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

/* 0x800F1CBC */
CollisionShape g_rollAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800ED870 */
CollisionShape g_rollFlutterBeforeElysiumCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x80107274 */
CollisionShape g_rollNinoRoofSceneCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x801072F8 */
uint8_t g_rollNinoRoofSceneAnimations[8] = {
    1, 0, 4, 1, 7, 0, 0, 0,
};

/* 0x800F1C54 */
FaceCue g_rollEndingAnimation2EyeCues[2] = {
    /* 0 */ { 113, 5, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1C84 */
FaceCue g_rollEndingAnimation2MouthCues[2] = {
    /* 0 */ { 75, 0, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1C5C */
FaceCue g_rollEndingAnimation3EyeCues[2] = {
    /* 0 */ { 200, 6, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1C8C */
FaceCue g_rollEndingAnimation3MouthCues[3] = {
    /* 0 */ { 95, 3, 0 },
    /* 1 */ { 283, 0, 0 },
    /* 2 */ { FACE_CUES_END },
};

/* 0x800F1C6C */
FaceCue g_rollEndingAnimation5EyeCues[2] = {
    /* 0 */ { 6, 8, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1CA0 */
FaceCue g_rollEndingAnimation5MouthCues[3] = {
    /* 0 */ { 6, 6, 0 },
    /* 1 */ { 42, 2, 0 },
    /* 2 */ { FACE_CUES_END },
};

/* 0x800F1C74 */
FaceCue g_rollEndingAnimation6EyeCues[2] = {
    /* 0 */ { 1, 9, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1CAC */
FaceCue g_rollEndingAnimation6MouthCues[3] = {
    /* 0 */ { 1, 6, 0 },
    /* 1 */ { 120, 2, 0 },
    /* 2 */ { FACE_CUES_END },
};

/* 0x800F1C7C */
FaceCue g_rollEndingAnimation7EyeCues[2] = {
    /* 0 */ { 340, 9, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1CB8 */
FaceCue g_rollEndingAnimation7MouthCues[7] = {
    /* 0 */ { 340, 6, 0 },
    /* 1 */ { 500, 2, 0 },
    /* 2 */ { 660, 6, 0 },
    /* 3 */ { 740, 2, 0 },
    /* 4 */ { 875, 6, 0 },
    /* 5 */ { 970, 2, 0 },
    /* 6 */ { FACE_CUES_END },
};

/* 0x800F1C64 */
FaceCue g_rollEndingAnimation4EyeCues[2] = {
    /* 0 */ { 292, 7, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x800F1C98 */
FaceCue g_rollEndingAnimation4MouthCues[2] = {
    /* 0 */ { 292, 1, 0 },
    /* 1 */ { FACE_CUES_END },
};

/* 0x80107280 */
FaceStep g_rollNinoRoofSceneEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107288 */
FaceStep g_rollNinoRoofSceneEyeAnimation1[3] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107284 */
FaceStep g_rollNinoRoofSceneMouthAnimation0[1] = {
    FACE_SHOW_STOP(0, 3),
};

/* 0x80107294 */
FaceStep g_rollNinoRoofSceneMouthAnimation1[8] = {
    FACE_SHOW(2, 3), FACE_SHOW(0, 3), FACE_SHOW(1, 3), FACE_SHOW(0, 3),
    FACE_SHOW(2, 3), FACE_SHOW(1, 3), FACE_SHOW(2, 3), FACE_SHOW_LOOP(0, 3),
};

/* 0x801072B4 */
FaceStep g_rollNinoRoofSceneMouthAnimation2[8] = {
    FACE_SHOW(5, 3), FACE_SHOW(3, 3), FACE_SHOW(4, 3), FACE_SHOW(3, 3),
    FACE_SHOW(5, 3), FACE_SHOW(4, 3), FACE_SHOW(5, 3), FACE_SHOW_LOOP(3, 3),
};

/* 0x801072D4 */
FaceStep g_rollNinoRoofSceneMouthAnimation3[1] = {
    FACE_SHOW_STOP(2, 3),
};

/* 0x800ED87C */
FaceStep g_rollFlutterBeforeElysiumEyeAnimation0[1] = {
    FACE_SHOW_STOP(0, 1),
};

/* 0x800ED884 */
FaceStep g_rollFlutterBeforeElysiumMouthAnimation0[8] = {
    FACE_SHOW(2, 4), FACE_SHOW(0, 4), FACE_SHOW(1, 4), FACE_SHOW(0, 4),
    FACE_SHOW(2, 4), FACE_SHOW(1, 4), FACE_SHOW(2, 4), FACE_SHOW_LOOP(0, 4),
};

/* 0x800F1CC8 */
FaceStep g_rollAfterGeetzBattleEyeAnimation0[3] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1CD4 */
FaceStep g_rollAfterGeetzBattleEyeAnimation1[3] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(4, 1),
};

/* 0x800F1CE0 */
FaceStep g_rollAfterGeetzBattleEyeAnimation2[3] = {
    FACE_SHOW(5, 3),
    FACE_SHOW(6, 3),
    FACE_SHOW_STOP(0, 1),
};

/* 0x800F1CEC */
FaceStep g_rollAfterGeetzBattleEyeAnimation3[3] = {
    FACE_SHOW(1, 3),
    FACE_SHOW(2, 3),
    FACE_SHOW_STOP(7, 1),
};

extern ActorFunc g_rollNinoArrivalVariants[];

extern ActorFunc g_rollNinoRoofSceneVariants[];

extern ActorFunc g_rollFlyingShipDockSceneTalkSteps[];

extern ActorFunc g_rollFlyingShipDockSceneWalkAwaySteps[];

extern ActorFunc g_rollNinoRoofSceneCueSteps[];

extern ActorSceneFunc g_rollAfterGeetzBattleVariants[];

/* 0x800E82D8 */
void Roll_NinoArrival_Init(Actor *self)
{
    RollNinoArrivalData *data = ROLL_NINO_ARRIVAL_DATA(self);
    FaceMotion *track;
    int attached;
    Actor *child;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_rollNinoArrivalCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    child = CreateActor();
    if (child != 0) {
        child->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        child->type = 0x47;
        child->subtype = 0;
        child->variant = 0;
        child->position.coordinates = self->position.coordinates;
        child->rotation.heading = 0;
        child->spawn.settings.spawnSetting = 1;
        child->spawn.settings.spawnSetting2 = 0;
        data->linked = child;
    }
    track = &data->face;
    InitializeDualMotionTrack(track, g_rollNinoArrivalEyeAnimations, g_rollNinoArrivalMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
}

/* 0x800E7D8C */
void Roll_SulphurBottom_WalkOnCues(Actor *self, EventScene *scene)
{
    switch (self->step) {
        case 0:
            if (scene->cueTime == 68) {
                self->step = 1;
                return;
            }
            break;
        case 1:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -62);
            if (scene->cueTime == 131) {
                self->animation = 2;
                self->step = 2;
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -62);
            if (scene->cueTime == 139) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            if ((scene->cue == 1) && (scene->cueTime == 1)) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = -64;
                self->position.components.z.parts.units = 0;
                self->rotation.heading = ANGLE_270;
                self->animation = 1;
                self->step = 4;
                return;
            }
            break;
        case 4:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -62);
            if (scene->cueTime == 47) {
                self->animation = 2;
                self->step = 5;
                return;
            }
            break;
        case 5:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -62);
            if (scene->cueTime == 55) {
                self->step = 6;
                return;
            }
            break;
        case 6:
            if (scene->cueTime == 428) {
                self->animation = 3;
                self->step = 7;
            }
    }
}

/* 0x800E994C */
void Roll_FlyingShipDockScene_Init(Actor *self)
{
    uint8_t *motion;
    int attached;
    motion = self->data.bytes;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    if (self->variant == 0) {
        self->animation = 4;
    } else {
        self->animation = 0;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_rollFlyingShipDockSceneCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    InitializeDualMotionTrack(motion, g_rollFlyingShipDockSceneEyeAnimations, g_rollFlyingShipDockSceneMouthAnimations);
    if (self->variant == 0) {
        SetEyeAnimation(motion, 1, 0);
        SetMouthAnimation(motion, 1, 0);
        return;
    }
    SetEyeAnimation(motion, 0, 0);
    SetMouthAnimation(motion, 0, 0);
}

/* 0x800E7480 */
void Roll_FlutterBeforeElysium_PlayCuedMotion(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion;
    int attached;
    motion = JAKKO_SCENE_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollFlutterBeforeElysiumCollisionShape;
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
            motion->animationFlagsData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_rollFlutterBeforeElysiumEyeAnimations,
                                      g_rollFlutterBeforeElysiumMouthAnimations);
            HoldEyes(self, motion, 0);
            HoldMouth(self, motion, 0);
            break;
        case 1:
            break;
        default:
            return;
    }
    switch (scene->counter) {
        case 1:
            break;
        case 129:
            self->animation = 1;
            motion->animationFlagsData.animation.animationFrame = 0;
            break;
    }
}

/* 0x800E9B74 */
void Roll_FlyingShipDockScene_TalkOnCue2(Actor *self)
{
    void *track;
    EventScene *scene = &g_eventScene;
    track = &self->data;
    if (scene->cue == 2) {
        switch (scene->cueTime) {
            case 0:
                self->animation = 6;
                break;
            case 18:
                SetEyeAnimation(track, 2, 0);
                SetMouthAnimation(track, 2, 0);
                break;
            case 112:
                SetMouthAnimation(track, 2, 0);
                break;
            case 100:
            case 148:
                SetMouthAnimation(track, 3, 0);
                break;
            case 298:
                SetEyeAnimation(track, 2, 0);
                break;
        }
    }
}

/* 0x800E844C */
void Roll_NinoArrival_PlayCuedMotion(Actor *self)
{
    EventScene *scene = &g_eventScene;

    switch (self->step) {
        case 0:
            if ((114 < scene->cueTime) && ((signed char)self->animationPose == 24)) {
                self->animation = 2;
                SetEyeAnimation(&ROLL_NINO_ARRIVAL_DATA(self)->face, 1, 0);
                SetMouthAnimation(&ROLL_NINO_ARRIVAL_DATA(self)->face, 1, 0);
                if (ROLL_NINO_ARRIVAL_DATA(self)->linked != 0) {
                    ROLL_NINO_ARRIVAL_DATA(self)->linked->spawn.settings.spawnSetting = 0;
                }
                ENTITY_RESET_PHASE(self);
                self->step++;
            }
            break;
        case 1:
            if (scene->cueTime == 158) {
                self->animation = 3;
                SetEyeAnimation(&ROLL_NINO_ARRIVAL_DATA(self)->face, 2, 0);
                SetMouthAnimation(&ROLL_NINO_ARRIVAL_DATA(self)->face, 2, 0);
                ENTITY_RESET_PHASE(self);
                self->step++;
                return;
            }
            break;
    }
}

/* 0x800E8360 */
void Roll_NinoRoofScene_PlayCueMotion(Actor *self)
{
    EventScene *scene = &g_eventScene;
    JakkoSceneData *motionData = JAKKO_SCENE_DATA(self);
    switch (self->phase) {
        case 0:
            motionData->shadowXData.scene.cuePlayed = 1;
            self->animation = 5;
            self->phase++;
            SetEyeAnimation(motionData, 1, 0);
            SetMouthAnimation(motionData, 1, 0);
            break;
        case 1:
            if (scene->cueTime == 36) {
                SetMouthAnimation(motionData, 0, 0);
                self->phase++;
            }
            break;
    }
    if (scene->cue == 4) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E7F74 */
void Roll_NinoRoofScene_Init(Actor *self)
{
    JakkoSceneData *motion;
    int attached;
    motion = JAKKO_SCENE_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = g_rollNinoRoofSceneAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_rollNinoRoofSceneCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(motion, &self->data.words[7]);
    motion->animationFlagsData.parent = &g_actors[(signed char)self->spawn.settings.spawnSetting - ACTOR_FIRST_INDEX];
    InitializeDualMotionTrack(motion, g_rollNinoRoofSceneEyeAnimations, g_rollNinoRoofSceneMouthAnimations);
    if (self->variant == 4) {
        motion->shadowXData.scene.cuePlayed = 1;
    } else {
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800E9C98 */
void Roll_FlyingShipDockScene_WalkAwayOnCue5(Actor *self)
{
    EventScene *scene = &g_eventScene;
    int distance3D;
    if (5 <= scene->cue) {
        switch (self->phase) {
            case 0:
                switch (scene->cueTime) {
                    case 60:
                        self->animation = 1;
                        break;
                    case 260:
                        self->animation = 2;
                        return;
                    case 310:
                        self->animation = 3;
                        ENTITY_START_PHASE(self, 1);
                        return;
                }
                break;
            case 1:
                if (15 < self->animationFrame) {
                    MoveEntityLocal((EntityBody *)self, 0, 0, 320);
                }
                if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                    self->rotation.heading -= 16;
                    self->animation = 4;
                    ENTITY_START_PHASE(self, 2);
                    self->moveHeading = ANGLE_90;
                    return;
                }
                break;
            case 2:
                self->rotation.heading -= 16;
                self->moveHeading -= 16;
                MoveEntityLocal((EntityBody *)self, 0, 0, 320);
                distance3D = GetDistance3D(&self->position.coordinates, &g_player.position.coordinates);
                if ((2000 < (uint32_t)distance3D) || (self->moveHeading <= 0)) {
                    ENTITY_START_PHASE(self, 3);
                    return;
                }
                break;
        }
    }
}

/* 0x800E80F4 */
void Roll_NinoRoofScene_AnimateByCueTime(Actor *self)
{
    EventScene *scene = &g_eventScene;
    JakkoSceneData *motionData = JAKKO_SCENE_DATA(self);
    switch (self->phase) {
        case 0:
            motionData->shadowXData.scene.sceneFlag = 0;
            self->animation = 1;
            if ((uint8_t)scene->actorTimeData.actor.actorTime == 0) {
                motionData->shadowXData.scene.cuePlayed = 1;
                return;
            }
            motionData->shadowXData.scene.cuePlayed = 0;
            self->phase++;
        case 1:
            if (214 < scene->cueTime) {
                motionData->shadowXData.scene.cuePlayed = 1;
                self->phase++;
                SetEyeAnimation(motionData, 1, 0);
                SetMouthAnimation(motionData, 1, 0);
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 224) {
                motionData->shadowXData.scene.cuePlayed = 0;
                self->animation = 2;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 245) {
                SetMouthAnimation(motionData, 1, 0);
                self->animation = 3;
                self->phase++;
                return;
            }
            break;
        case 4:
            if (scene->cueTime == 288) {
                SetMouthAnimation(motionData, 3, 0);
                self->phase++;
            }
    }
}

/* 0x800E74D8 */
void Roll_AfterGeetzBattle_PlayCuedMotion(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion;

    motion = JAKKO_SCENE_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_rollAfterGeetzBattleCollisionShape;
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
        motion->animationFlagsData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_rollAfterGeetzBattleEyeAnimations, g_rollAfterGeetzBattleMouthAnimations);
        HoldEyes(self, motion, 0);
        HoldMouth(self, motion, 0);
    }
    switch (scene->cueTime) {
        case 1:
            break;
        case 31:
            self->animation = 1;
            motion->animationFlagsData.animation.animationFrame = 0;
            SetMouthAnimation(motion, 0, 0);
            break;
        case 61:
            SetEyeAnimation(motion, 0, 0);
            break;
        case 116:
            self->animation = 2;
            motion->animationFlagsData.animation.animationFrame = 0;
            break;
        case 2231:
            self->animation = 3;
            motion->animationFlagsData.animation.animationFrame = 0;
            break;
        case 2259:
            self->animation = 4;
            motion->animationFlagsData.animation.animationFrame = 0;
            break;
        case 2291:
            HoldEyes(self, motion, 4);
            SetMouthAnimation(motion, 1, 0);
            break;
        case 2351:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2381:
            HoldMouth(self, motion, 3);
            break;
        case 2391:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2451:
            HoldMouth(self, motion, 3);
            break;
        case 2481:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2541:
            HoldMouth(self, motion, 3);
            break;
        case 2601:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2613:
            HoldMouth(self, motion, 3);
            break;
        case 2641:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2711:
            HoldMouth(self, motion, 3);
            break;
        case 2731:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2779:
            HoldMouth(self, motion, 3);
            break;
        case 2831:
            SetEyeAnimation(motion, 2, 0);
            SetMouthAnimation(motion, 3, 0);
            break;
        case 2891:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2939:
            HoldMouth(self, motion, 3);
            break;
        case 2981:
            SetEyeAnimation(motion, 3, 0);
            SetMouthAnimation(motion, 2, 0);
            break;
        case 3041:
            HoldMouth(self, motion, 3);
            break;
        case 3081:
            self->animation = 5;
            motion->animationFlagsData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 4, 0);
            break;
        case 3093:
            HoldMouth(self, motion, 3);
            break;
        case 3101:
            SetMouthAnimation(motion, 4, 0);
            break;
        case 3121:
            HoldMouth(self, motion, 3);
            break;
        case 3141:
            SetMouthAnimation(motion, 4, 0);
            break;
        case 3171:
            HoldMouth(self, motion, 3);
            break;
    }
}

/* 0x800E7AE0 */
void UpdateRoll_SulphurBottom(Actor *self)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_rollSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (motion->shadowXData.scene.sceneFlag != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->face);
}

/* 0x800E7C10 */
void Roll_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    JakkoSceneData *track;
    unsigned int variant;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    if (variant == 0) {
        self->animation = 1;
    } else if (variant == 1) {
        self->animation = 3;
    } else if (variant == 2) {
        self->animation = 4;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    track = JAKKO_SCENE_DATA(self);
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
    track->animationFlagsData.parent = 0;
    track->shadowXData.scene.sceneFlag = 1;
    InitializeDualMotionTrack(track, g_rollSulphurBottomEyeAnimations, g_rollSulphurBottomMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Roll_SulphurBottom_RunVariant(self, scene);
}

/* 0x800E7F34 */
void Roll_SulphurBottom_TalkFromCueTime20(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    switch (self->step) {
        case 0:
            motion->shadowXData.scene.sceneFlag = 0;
            self->step = 1;
            break;
        case 1:
            if (scene->cueTime == 20) {
                SetEyeAnimation(motion, 1, 0);
                SetMouthAnimation(motion, 1, 0);
                motion->shadowXData.scene.sceneFlag = 1;
                self->step = 2;
                return;
            }
            break;
    }
}

/* 0x800E7500 */
void UpdateRoll_Ending(Actor *self)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_rollEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 192, 0);
    }
    AdvanceFaceAnimation(self, &motion->face);
}

/* 0x800E7748 */
void Roll_Ending_StartAnimation1(Actor *self, EventScene *scene)
{
    if (self->phase == 0) {
        self->animation = 1;
        self->phase++;
    }
}

/* 0x800E7770 */
void Roll_Ending_PlayAnimation2WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 2;
        self->phase++;
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation2EyeCues, g_rollEndingAnimation2MouthCues);
}

/* 0x800E77FC */
void Roll_Ending_PlayAnimation3WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 3;
        self->phase++;
        SetEyeAnimation(motion, 1, 0);
        SetMouthAnimation(motion, 0, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation3EyeCues, g_rollEndingAnimation3MouthCues);
}

/* 0x800E7888 */
void Roll_Ending_PlayAnimation4WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 4;
        self->phase++;
        SetEyeAnimation(motion, 3, 0);
        SetMouthAnimation(motion, 1, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation4EyeCues, g_rollEndingAnimation4MouthCues);
}

/* 0x800E7914 */
void Roll_Ending_PlayAnimation5WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 5;
        self->phase++;
        SetEyeAnimation(motion, 8, 0);
        SetMouthAnimation(motion, 1, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation5EyeCues, g_rollEndingAnimation5MouthCues);
}

/* 0x800E79A0 */
void Roll_Ending_PlayAnimation6WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 6;
        self->phase++;
        SetEyeAnimation(motion, 4, 0);
        SetMouthAnimation(motion, 2, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation6EyeCues, g_rollEndingAnimation6MouthCues);
}

/* 0x800E7A2C */
void Roll_Ending_PlayAnimation7WithFace(Actor *self, EventScene *scene)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    if (self->phase == 0) {
        self->animation = 7;
        self->phase++;
        SetEyeAnimation(motion, 4, 0);
        SetMouthAnimation(motion, 2, 0);
        motion->animationFlagsData.animation.animationFlags = 0;
        motion->animationFlagsData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_rollEndingAnimation7EyeCues, g_rollEndingAnimation7MouthCues);
}

/* 0x800E9AE8 */
void Roll_FlyingShipDockScene_WaitForCue1(Actor *self)
{
    self->animation = 4;
    self->previousAnimation = ANIMATION_NONE;
    if (g_eventSceneCue == 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E833C */
void Roll_NinoRoofScene_WaitForCue3(Actor *self)
{
    if (g_eventSceneCue == 3) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800E8444 */
void Roll_NinoRoofScene_WaitForCueTime400(Actor *self)
{
    EventScene *scene = &g_eventScene;
    JakkoSceneData *motionData = JAKKO_SCENE_DATA(self);
    switch (self->phase) {
        case 0:
            motionData->shadowXData.scene.cuePlayed = 0;
            self->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 400) {
                self->animation = 6;
                self->phase = 2;
                return;
            }
            break;
    }
}

/* 0x800E7370 */
void UpdateRoll_FlutterBeforeElysium(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_rollFlutterBeforeElysiumVariants[self->variant](self, &g_eventScene);
    AdvanceFaceAnimation(self, &motion->face);
    if (self->animation != self->previousAnimation) {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, motion->animationFlagsData.animation.animationFrame);
    } else {
        if ((motion->animationFlagsData.animation.animationFlags & 3) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
    }
    AddShadow((EntityBody *)self, 48, 256, 0);
}

/* 0x800E9844 */
void UpdateRoll_FlyingShipDockScene(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SceneActorData *motion = SCENE_ACTOR_DATA(self);

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_rollFlyingShipDockSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E81D8 */
void UpdateRoll_NinoArrival(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rollNinoArrivalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &ROLL_NINO_ARRIVAL_DATA(self)->face);
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E8410 */
void Roll_NinoArrival_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_rollNinoArrivalVariants, variant)(self);
}

/* 0x800E80B8 */
void Roll_NinoRoofScene_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_rollNinoRoofSceneVariants, variant)(self);
}

/* 0x800E9AAC */
void Roll_FlyingShipDockScene_RunTalkStep(Actor *self)
{
    ENTITY_HANDLER(self, g_rollFlyingShipDockSceneTalkSteps, step)(self);
}

/* 0x800E9C5C */
void Roll_FlyingShipDockScene_RunWalkAwayStep(Actor *self)
{
    ENTITY_HANDLER(self, g_rollFlyingShipDockSceneWalkAwaySteps, step)(self);
}

/* 0x800E8300 */
void Roll_NinoRoofScene_RunCueStep(Actor *self)
{
    ENTITY_HANDLER(self, g_rollNinoRoofSceneCueSteps, step)(self);
}

/* 0x800E72E8 */
void UpdateRoll_AfterGeetzBattle(Actor *self)
{
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_rollAfterGeetzBattleVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowX;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowY;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E9B1C */
void Roll_FlyingShipDockScene_WaitForCueTime452(Actor *self)
{
    switch (g_eventSceneCueTime) {
        case 0:
        case 1:
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            return;
        case 452:
            self->animation = 5;
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            break;
    }
}

/* 0x800E825C */
void Roll_NinoRoofScene_TalkOnCues(Actor *self)
{
    int cueTime = g_eventSceneCueTime;
    void *track = &self->data;
    switch (cueTime) {
        case 60:
            SetMouthAnimation(track, 2, 0);
            return;
        case 103:
            SetMouthAnimation(track, 0, 0);
            return;
        case 112:
            SetMouthAnimation(track, 2, 0);
            return;
        case 180:
            SetMouthAnimation(track, 0, 0);
            return;
        case 190:
            SetMouthAnimation(track, 2, 0);
            return;
        case 235:
            SetMouthAnimation(track, 0, 0);
            return;
    }
}

/* 0x800E84A4 */
void Roll_NinoRoofScene_ClearCueAtTime160(Actor *self)
{
    JakkoSceneData *data = JAKKO_SCENE_DATA(self);
    if (g_eventSceneCueTime != 160)
        return;
    data->shadowXData.scene.cuePlayed = 0;
}

/* 0x800E7DAC */
void UpdateRoll_NinoRoofScene(Actor *self)
{
    JakkoSceneData *data = JAKKO_SCENE_DATA(self);
    Actor *parent;
    int32_t placeFromParent[4];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_rollNinoRoofSceneStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0)
        return;
    if ((data->shadowXData.scene.sceneFlag & 1) == 0) {
        parent = data->animationFlagsData.parent;
        switch (self->variant) {
            case 0:
            case 1:
            case 2:
                RotateVectorY(placeFromParent, parent->rotation.heading, 3328, 64, 64);
                break;
            case 3:
            case 4:
                RotateVectorY(placeFromParent, parent->rotation.heading, 3328, 64, -128);
                break;
        }
        self->position.components.x.value = parent->position.components.x.value + placeFromParent[0];
        self->position.components.y.value = parent->position.components.y.value + placeFromParent[1];
        self->position.components.z.value = parent->position.components.z.value + placeFromParent[2];
        self->rotation.heading = parent->rotation.heading;
    }
    AdvanceFaceAnimation(self, &data->face);
    if (self->animation == self->previousAnimation) {
        if (data->shadowXData.scene.cuePlayed == 0)
            StepPrimaryAnimation(self);
        else
            ProcessPrimaryAnimationFrame(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}
