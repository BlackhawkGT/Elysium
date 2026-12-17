#include "ps1_libgte.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "data_flutter_fire.h"
#include "data_flutter_fire_data.h"
#include "data_scene_data.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "spawners.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "data_flutter_fire_steps.h"
#include "math_macros.h"
#include "data_nino_arrival.h"
#include "entity_helpers.h"
#include "collision_functions.h"
#include "data_flutter_fire_motion.h"
#include "entity_views.h"
#include "data_ending_scene.h"
#include "stage_shared_values.h"
#include "entity_shadows.h"
#include "opening_character_calls.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800E7CF0 */
void Data_FlutterFire_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 2048;
    self->life = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.y = 40;
    self->pitchSpeed = 0;
    self->turnSpeed = 16;
    self->collisionShape = &g_dataFlutterFireCollisionShape;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    SetEyesFrame(self, 0);
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E96C0 */
void UpdateData_FlutterScenes_StandStill(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_dataFlutterScenesCollisionShape;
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
        motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_DRAW_SHADOW;
        motion->shadowWidth = 32;
        motion->shadowDepth = 256;
        InitializeDualMotionTrack(motion, g_dataFlutterScenesMotionScript, 0);
        SetEyeAnimation(motion, 0, 0);
    }
}

/* 0x800E9178 */
void UpdateData_FlutterScenes_ActOnCues1To4(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_dataFlutterScenesCollisionShape;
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
            InitializeDualMotionTrack(motion, g_dataFlutterScenesMotionScript, 0);
            SetEyeAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 41:
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 71:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 0;
                        self->position.components.y.parts.units = -112;
                        self->position.components.z.parts.units = -244;
                        break;
                }
            } else if (scene->cue == 2) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 2) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 3;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 1, 0);
                        break;
                    case 21:
                        SetEyeAnimation(motion, 2, 0);
                        break;
                    case 51:
                        SetEyeAnimation(motion, 1, 0);
                        break;
                }
            } else if (scene->cue == 3) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 3) {
                switch (scene->cueTime) {
                    case 111:
                        self->animation = 4;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 0, 0);
                        break;
                    case 117:
                        self->animation = 5;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 227:
                        self->animation = 6;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 233:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 331:
                        self->animation = 7;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 371:
                        self->animation = 8;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 541:
                        self->animation = 4;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 547:
                        self->animation = 5;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 716:
                        self->animation = 6;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 722:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 891:
                        self->animation = 10;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = 0;
                        self->position.components.y.parts.units = 0;
                        self->position.components.z.parts.units = -244;
                        break;
                }
            } else if (scene->cue == 4) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cue == 4) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = -256;
                        self->position.components.y.parts.units = 0;
                        self->position.components.z.parts.units = -156;
                        self->rotation.heading = 3304;
                        break;
                }
            } else if (scene->cue == 5) {
                ENTITY_START_STATE(self, 5);
            }
            break;
    }
    if (self->acceleration.x != 0) {
        self->velocity.x += self->acceleration.x;
    }
    if (self->acceleration.z != 0) {
        self->velocity.z += self->acceleration.z;
    }
    if (self->velocity.x != 0 || self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    }
}

/* 0x800E9514 */
void UpdateData_FlutterScenes_TurnAndWalkAwayOnCue6(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_dataFlutterScenesCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_dataFlutterScenesMotionScript, 0);
            SetEyeAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 6 && scene->cueTime == 91) {
                self->animation = 12;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                self->rotation.heading -= 32;
                ENTITY_START_STATE(self, 2);
                motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 0;
            }
            break;
        case 2:
            if ((signed char)self->animationPose == 8) {
                motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer++;
            } else {
                self->rotation.heading -= 32;
            }
            if (motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer == 3) {
                self->velocity.z = -122;
                ENTITY_START_STATE(self, 3);
            }
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    }
}

/* 0x800E99FC */
void Data_FlutterFire_Variant1_Init(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    oldFlags = self->flags;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->velocity = 0;
    self->acceleration.y = 40;
    self->velocity.z = -192;
    self->entityCollision = 0;
    self->groundEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    if (self->variant != 0) {
        SetEyesFrame(self, 0);
        self->animation = 5;
    } else {
        SetEyesFrame(self, 3);
        self->animation = 1;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E898C */
void Data_FlutterFire_RunToPathPoint(Actor *self)
{
    DataPathPoint *points = g_dataPathPoints[0];
    EntityPosition target;
    target.x.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->x * 0x10000;
    target.y.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->y * 0x10000;
    target.z.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->z * 0x10000;
    switch (self->subPhase) {
        case 0:
            self->rotation.pitch = 0;
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->velocity.z = -400;
            self->subPhase++;
            break;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->subPhase = 0;
                self->phase++;
                return;
            }
            break;
    }
}

/* 0x800E8AA4 */
void Data_FlutterFire_JumpToPathPoint(Actor *self)
{
    DataPathPoint *points = g_dataPathPoints[0];
    EntityPosition target;
    target.x.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->x * 0x10000;
    target.y.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->y * 0x10000;
    target.z.value = DATA_PATH_POINT(g_dataFlutterFireData, points)->z * 0x10000;
    switch (self->subPhase) {
        case 0:
            self->rotation.pitch = 0;
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->velocity.y =
                CalcArcSpeedY(&self->position.coordinates, &target, -self->velocity.z, self->acceleration.y, -1);
            self->airborne = 1;
            self->subPhase++;
            break;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->velocity.y = 0;
                self->velocity.z = -400;
                self->airborne = 0;
                self->phase++;
                self->subPhase = 0;
            }
            if (self->position.components.y.value >= 0) {
                self->position.components.y.value = 0;
                return;
            }
            break;
    }
}

/* 0x800F1B24 */
void Glyde_FlyingShipDock_Init(Actor *self)
{
    uint8_t oldFlags;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    oldFlags = self->flags;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_dataAndGlydeCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->flags = oldFlags | ENTITY_VISIBLE;
    ZeroWordRange(motion, &self->data.words[7]);
    InitializeDualMotionTrack(motion, g_glydeFlyingShipDockEyeAnimations, g_glydeFlyingShipDockMouthAnimations);
    SetEyeAnimation(motion, 0, 0);
    SetMouthAnimation(motion, 0, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800E9464 */
uint32_t Data_FlutterFire_TakeDamage(Actor *self)
{
    uint32_t hit;
    int distance;
    int damage;
    hit = g_dataFlutterFireData->hit.flags;
    damage = (hit & HIT_DAMAGE) * 32;
    if ((hit & (HIT_FROM_PLAYER | HIT_WATER)) != 0) {
        if ((hit & HIT_WATER) != 0) {
            distance = GetEntityDistance((struct EntityBody *)&g_player, (EntityBody *)self);
            if (distance > 256) {
                distance = 256;
            } else {
                if (distance < 128) {
                    distance = 128;
                }
            }
            distance = 256 - distance;
            damage += ((distance * 832 >> 7) + 960) >> 3;
        }
        if (damage != 0) {
            if ((g_dataFlutterFireData->flagData.flagsWord & 4) == 0) {
                self->life -= damage;
                if (self->life <= 512) {
                    self->life = 0;
                    return 0xffffffff;
                }
            }
            return 1;
        }
    }
    return 0;
}

extern CollisionShape g_dataEndingCollisionShape;

/* 0x800E91B4 */
void Data_Ending_Init(Actor *self, void *scene)
{
    DataSceneData *data = DATA_DATA(self);
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_dataEndingCollisionShape;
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
    self->state = 1;
    self->step = 0;
    InitializeDualMotionTrack(&data->face, g_dataEndingEyeAnimations, 0);
    SetEyeAnimation(&data->face, 0, 0);
    data->radius = 88;
    self->spawn.values.spawnValue = ANGLE_180;
    self->velocity.x = 192;
    data->centerX = 0;
    data->centerY = 0;
    data->centerZData.centerZ = -632;
    Data_Ending_RunStep(self, scene);
}

/* 0x800E7BD4 */
void UpdateData_FlutterFire(Actor *self)
{
    uint32_t flicker;
    g_dataFlutterFireData = (DataFlutterFireData *)&self->data;
    g_dataFireStatus = &g_stageSharedValues.flutterFire;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) != 0) {
        flicker = NEXT_RANDOM2() & 0xf;
        self->tint = (flicker + 0x10) | (((flicker >> 1) + 0x10) << 5) | 0x4000;
    } else {
        self->tint = ENTITY_TINT_NORMAL;
    }
    g_dataFlutterFireStates[self->state](self);
}

/* 0x800E8258 */
void Data_FlutterFire_CatchFire(Actor *self)
{
    Unit *stageUnit;
    switch (self->phase) {
        case 0:
            g_dataFireStatus->dataFlags |= 1;
            g_dataFlutterFireData->flagData.flagsWord |= 4;
            self->animation = 2;
            self->rotation.heading = GetHeadingTo(&g_player.position.coordinates, &self->position.coordinates);
            stageUnit = CreateStageUnit();
            g_dataFlutterFireData->stageUnit = stageUnit;
            if (g_dataFlutterFireData->stageUnit != 0) {
                g_dataFlutterFireData->stageUnit->flags = 1;
                g_dataFlutterFireData->stageUnit->type = 0x12;
                g_dataFlutterFireData->stageUnit->subtype = 6;
                self->life = self->maxLife;
                g_dataFireStatus->firesBurning++;
                g_dataFlutterFireData->idleSoundTimer = 40;
                PlaySoundAt(SOUND_FIRE_IGNITE, &self->position.coordinates);
                self->phase++;
            }
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800E96A4 */
uint32_t Data_FlutterFire_ClampToArena(Actor *self)
{
    uint32_t blockedSides;
    blockedSides = 0;
    if (self->position.coordinates.x.parts.units < 32) {
        self->position.coordinates.x.value = 0x200000;
        blockedSides = 0x200;
    } else if (self->position.coordinates.x.parts.units > 304) {
        self->position.coordinates.x.value = 0x1300000;
        blockedSides = 0x100;
    }
    if (self->position.coordinates.z.parts.units < 80) {
        self->position.coordinates.z.value = 0x500000;
        blockedSides |= 0x800;
    } else if (self->position.coordinates.z.parts.units > 336) {
        self->position.coordinates.z.value = 0x1500000;
        blockedSides |= 0x400;
    }
    return blockedSides;
}

/* 0x800E9248 */
void Data_FlutterFire_WalkHomeAndStand(Actor *self)
{
    EntityPosition target;

    target.x.value = g_dataHomeSpot[0] << 16;
    target.y.value = g_dataHomeSpot[1] << 16;
    target.z.value = g_dataHomeSpot[2] << 16;
    switch (self->phase) {
        case 0:
            self->velocity.z = -192;
            self->animation = 1;
            self->phase++;
        case 1:
            if (Data_MoveTowardTarget(self, &target, (signed char)(self->airborne ^ 1)) != 0) {
                self->position.coordinates = target;
                self->velocity.y = 0;
                self->airborne = 0;
                self->phase++;
            }
            Data_FlutterFire_StickToFloor(self, 2);
            break;
        case 2:
            self->animation = 0;
            self->velocity.z = 0;
            self->phase++;
            return;
    }
}

/* 0x800E9718 */
int Data_MoveTowardTarget(Actor *self, EntityPosition *target, int faceTarget)
{
    uint32_t horizontalTolerance;
    uint32_t verticalTolerance;
    int arrived = 0;

    if ((signed char)self->airborne != 0) {
        self->velocity.y += self->acceleration.y;
    }
    if (self->rotation.pitch != 0) {
        horizontalTolerance = 32;
        verticalTolerance = ABS(self->velocity.z);
    } else {
        horizontalTolerance = ABS(self->velocity.z);
        verticalTolerance = ABS(self->velocity.y);
    }
    g_workPoint.parts.x = target->x.parts.units - (int16_t)(horizontalTolerance >> 5);
    g_workPoint.parts.y = target->y.parts.units - (int16_t)(verticalTolerance >> 5);
    g_workPoint.parts.z = target->z.parts.units - (int16_t)(horizontalTolerance >> 5);
    if (self->rotation.pitch != 0) {
        if ((uint32_t)(self->position.components.x.parts.units - g_workPoint.parts.x) <= horizontalTolerance >> 3 &&
            (uint32_t)(self->position.components.y.parts.units - g_workPoint.parts.y) <= verticalTolerance >> 3 &&
            (uint32_t)(self->position.components.z.parts.units - g_workPoint.parts.z) <= horizontalTolerance >> 3)
            arrived = 1;
    } else {
        if ((uint32_t)(self->position.components.x.parts.units - g_workPoint.parts.x) <= horizontalTolerance >> 3 &&
            (uint32_t)(self->position.components.z.parts.units - g_workPoint.parts.z) <= horizontalTolerance >> 3)
            arrived = 1;
    }
    if (arrived) {
        self->position.coordinates = *target;
        return 1;
    }
    if (faceTarget != 0) {
        self->rotation.heading = GetHeadingTo(target, &self->position.coordinates);
    }
    MoveEntityByRotation((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    return 0;
}

/* 0x800E862C */
void Data_NinoArrival_InitAndWalkIn(Actor *self)
{
    uint8_t oldFlags;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    oldFlags = self->flags;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_dataAndGlydeCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->flags = oldFlags | ENTITY_VISIBLE;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    Data_NinoArrival_WalkInWithTurn(self);
}

/* 0x800E9438 */
void Data_Ending_StartAnimation2(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    if (self->phase == 0) {
        self->animation = 2;
        data->animationFrame = 0;
        self->phase++;
    }
}

/* 0x800E94C4 */
void Data_Ending_StartAnimation4(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    if (self->phase == 0) {
        self->animation = 4;
        data->animationFrame = 0;
        self->phase++;
    }
}

/* 0x800E94F8 */
void Data_Ending_StartAnimation5(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    if (self->phase == 0) {
        self->animation = 5;
        data->animationFrame = 0;
        self->phase++;
    }
}

/* 0x800E7018 */
const int16_t g_dataHomeSpot[4] = { 168, 0, 144, 0 };

/* 0x80107230 */
CollisionShape g_dataAndGlydeCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x800E7020 */
/* In link, bits 12-13 pick the move that reaches the point (run, jump or climb); bit 15 ends the path, and its low
   4 bits name the point to go back to. */
DataPathPoint g_dataPathPoints[4][8] = {
    {
        { 208, 0, -80, 0 },
        { 304, -96, -208, 0x1000 },
        { 208, -96, -208, 0x1000 },
        { 64, 0, -208, 0x1000 },
        { 208, -96, -208, 0x1000 },
        { 64, 0, -208, 0x1000 },
        { 208, -96, -208, 0x1000 },
        { 64, 0, -208, 0x9006 },
    },
    {
        { 336, 0, 0, 0 },
        { 464, -96, -128, 0x1000 },
        { 464, -96, 192, 0 },
        { 464, -96, -128, 0 },
        { 464, -96, 192, 0 },
        { 464, -96, -128, 0 },
        { 464, -96, 192, 0x8005 },
        { 0, 0, 0, 0 },
    },
    {
        { 288, 0, 256, 0 },
        { 464, -96, 288, 0x1000 },
        { 480, -224, 432, 0x1000 },
        { 480, -224, 736, 0 },
        { 480, -224, 432, 0 },
        { 480, -224, 736, 0 },
        { 480, -224, 432, 0 },
        { 480, -224, 736, 0x8006 },
    },
    {
        { 144, 0, 128, 0 },
        { 0, -112, 128, 0x1000 },
        { 0, -224, 128, 0x2000 },
        { 0, -112, 128, 0x2000 },
        { 0, -224, 128, 0x2000 },
        { 0, -112, 128, 0x2000 },
        { 0, -224, 128, 0xA005 },
        { 0, 0, 0, 0 },
    },
};

/* 0x800EF3F8 */
ActorFunc g_dataFlutterFireStates[3] = {
    Data_FlutterFire_Init,
    Data_FlutterFire_RunStep,
    RemoveActorState,
};

/* 0x800E98B4 */
void Data_Ending_PlayScriptedMotion(Actor *self, FaceCue *keys)
{
    uint8_t *settings = &self->spawn.settings.spawnSetting;
    FaceCue *key;
    key = keys + (signed char)settings[3];
    if (key->frame != FACE_CUES_END && key->frame == g_eventSceneFrame) {
        SetEyeAnimation(&DATA_DATA(self)->face, key->animation, key->step);
        settings[3]++;
    }
}

/* 0x800E9374 */
uint32_t Data_FlutterFire_StickToFloor(Actor *self, uint32_t collisionGroups)
{
    int floorHeight;
    int collision;
    uint32_t airCollision;

    self->mapCollision = 0;
    if ((signed char)self->airborne == 0) {
        floorHeight = FindFloorHeightAt(
            &self->position.coordinates, self->collisionShape,
            (int)self->position.components.y.parts.units - (int)self->previousPosition.y.parts.units, collisionGroups);
        if ((uint32_t)(floorHeight - self->position.components.y.parts.units + 32) <= 64) {
            self->position.components.y.value = floorHeight << 16;
        } else if (self->position.components.y.parts.units > floorHeight) {
            collision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups);
            self->mapCollision = collision;
            if (collision < 0) {
                self->position.coordinates = self->previousPosition;
            }
            return 2;
        } else {
            self->airborne = 1;
            return 1;
        }
    } else {
        /* No collision groups are passed here; the register still holds them. */
        airCollision = ResolveEntityMapCollision((struct EntityBody *)self, collisionGroups); /* PS1 wrap */
        self->mapCollision = airCollision;
        if ((airCollision & COLLISION_FLOOR) != 0) {
            self->airborne = 0;
            return 0;
        }
        if (airCollision != 0) {
            return 2;
        }
    }
    return 0;
}

/* 0x800E946C */
void Data_Ending_HoldAnimation2ThenPlay3(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->previousAnimation = ANIMATION_NONE;
            break;
        case 1:
            self->animation = 3;
            data->animationFrame = 0;
            self->phase++;
            break;
        case 2:
            break;
    }
}

/* 0x800E9300 */
void Data_Ending_RunInCircle(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    int16_t *angle = &self->spawn.values.spawnValue;
    short speed;
    switch (self->phase) {
        case 0:
            self->animation = 1;
            data->animationFrame = 0;
            break;
        case 1:
            speed = self->velocity.x;
            if (speed >= 128) {
                self->velocity.x = speed - 1;
                *angle = (*angle + 8) & ANGLE_MASK;
            } else if (speed != 0) {
                self->velocity.x = --speed;
                if (speed == 0) {
                    self->velocity.x = 256;
                    *angle = (*angle - 8) & ANGLE_MASK;
                } else {
                    *angle = (*angle - 8) & ANGLE_MASK;
                }
            }
            self->position.components.x.parts.units = (data->radius * rsin(*angle) >> 12) + data->centerX;
            self->position.components.z.parts.units = (data->radius * rcos(*angle) >> 12) + data->centerZData.centerZ;
            self->position.components.x.value = self->position.components.x.parts.units << 16;
            self->position.components.z.value = self->position.components.z.parts.units << 16;
            break;
    }
}

/* 0x800E86D8 */
void Data_NinoArrival_WalkInWithTurn(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    char framesLeft;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    switch (self->step) {
        case 0:
            data->centerZData.timing.waitTimer = 30;
            self->step = 1;
        case 1:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -48);
            framesLeft = data->centerZData.timing.waitTimer - 1;
            data->centerZData.timing.waitTimer = framesLeft;
            if (framesLeft == 0) {
                data->centerZData.timing.waitTimer = 30;
                self->turnSpeed = 68;
                self->step = 2;
                return;
            }
            break;
        case 2:
            self->rotation.heading += self->turnSpeed;
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -48);
            framesLeft = data->centerZData.timing.waitTimer - 1;
            data->centerZData.timing.waitTimer = framesLeft;
            if (framesLeft == 0) {
                data->centerZData.timing.waitTimer = 45;
                self->step = 3;
                return;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, 0, -48);
            framesLeft = data->centerZData.timing.waitTimer - 1;
            data->centerZData.timing.waitTimer = framesLeft;
            if (framesLeft == 0) {
                self->step = 4;
            }
    }
}

/* 0x800E839C */
void Data_FlutterFire_RunToCircle(Actor *self)
{
    EntityPosition target;

    g_dataOrbitOffset = BuildScaledAngleVector(ANGLE_180, 1792);
    target.x.value = g_dataOrbitOffset.x + g_dataHomeSpot[0] * 0x10000;
    target.y.value = 0;
    target.z.value = g_dataOrbitOffset.z + g_dataHomeSpot[2] * 0x10000;
    switch (self->phase) {
        case 0:
            g_dataFlutterFireData->flagData.flagsWord &= ~4;
            self->animation = 3;
            self->velocity.z = -400;
            self->rotation.heading = GetHeadingTo(&target, &self->position.coordinates);
            self->phase++;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->step = 3;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    PlayDataIdleSound(self);
}

/* 0x800E84D8 */
void Data_FlutterFire_RunInCircle(Actor *self)
{
    EntityPosition target;
    EntityPosition *to;
    int homeX;
    int homeZ;
    if (self->phase == 0) {
        g_dataFlutterFireData->waitTimer = 0;
        self->phase++;
    }
    MoveEntityLocal(self, 0, 0, self->velocity.z);
    homeX = g_dataHomeSpot[0];
    target.x.value = homeX << 16;
    target.y.value = g_dataHomeSpot[1] << 16;
    homeZ = g_dataHomeSpot[2];
    target.z.value = homeZ << 16;
    to = &self->position.coordinates;
    self->rotation.heading = GetHeadingTo(to, &target) + ANGLE_90;
    if (GetDistanceXZ(&target, to) > 112) {
        g_dataOrbitOffset.x = self->position.components.x.parts.units - homeX;
        g_dataOrbitOffset.y = 0;
        g_dataOrbitOffset.z = self->position.components.z.parts.units - homeZ;
        VectorNormal(&g_dataOrbitOffset, &g_dataOrbitDirection);
        to->x.value = (homeX << 16) + g_dataOrbitDirection.x * 1792;
        self->position.components.z.value = (homeZ << 16) + g_dataOrbitDirection.z * 1792;
    }
    g_dataFlutterFireData->waitTimer++;
    if (g_dataFlutterFireData->waitTimer > 90) {
        self->step = 5;
        ENTITY_RESET_PHASE(self);
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    PlayDataIdleSound(self);
}

/* 0x800E8694 */
void Data_FlutterFire_ReturnHomeAfterFireOut(Actor *self)
{
    EntityPosition target;
    int homeY;
    target.x.value = g_dataHomeSpot[0] << 16;
    homeY = g_dataHomeSpot[1];
    target.y.value = homeY << 16;
    target.z.value = g_dataHomeSpot[2] << 16;
    switch (self->phase) {
        case 0:
            self->velocity.z = -400;
            self->rotation.pitch = 0;
            self->animation = 1;
            if (self->position.components.y.parts.units != homeY) {
                self->velocity.y =
                    CalcArcSpeedY(&self->position.coordinates, &target, -self->velocity.z, self->acceleration.y, -1);
                self->airborne = 1;
            } else {
                self->velocity.y = 0;
                self->airborne = 0;
            }
            self->phase++;
            break;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->position.coordinates = target;
                self->airborne = 0;
                self->velocity.y = 0;
                g_dataFireStatus->dataFlags &= ~1;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800E8D3C */
void Data_FlutterFire_ReturnHomeAndSpin(Actor *self)
{
    EntityPosition target;
    int targetY;
    target.x.value = g_dataHomeSpot[0] << 16;
    targetY = g_dataHomeSpot[1];
    target.y.value = targetY << 16;
    target.z.value = g_dataHomeSpot[2] << 16;
    switch (self->phase) {
        case 0:
            g_dataFlutterFireData->waitTimer = 75;
            self->turnSpeed = 560;
            self->velocity.z = -400;
            if (self->position.components.y.parts.units != targetY) {
                self->velocity.y = CalcArcSpeedY(&self->position.coordinates, &target, 400, self->acceleration.y, -1);
                self->airborne = 1;
            } else {
                self->velocity.y = 0;
                self->airborne = 0;
            }
            self->animation = 3;
            ++self->phase;
        case 1:
            if (Data_MoveTowardTarget(self, &target, 1) != 0) {
                self->position.coordinates = target;
                self->velocity.y = 0;
                self->airborne = 0;
                ++self->phase;
            }
            break;
        case 2:
            self->rotation.heading += self->turnSpeed;
            if (--g_dataFlutterFireData->waitTimer == 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) == 0 && self->airborne == 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
    PlayDataIdleSound(self);
}

/* 0x800E952C */
void Data_Ending_WalkToDestination(Actor *self)
{
    int distance;
    uint32_t targetHeading;
    ShortVector position;
    DataSceneData *data = DATA_DATA(self);
    uint8_t *settings = &self->spawn.settings.spawnSetting;
    ShortVector destination;
    switch (self->phase) {
        case 0:
            self->animation = 6;
            data->animationFrame = 0;
            self->phase++;
            settings[2] = 60;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                if (*(signed char *)&settings[2] == 0) {
                    self->animation = 7;
                    data->animationFrame = 0;
                    self->phase++;
                    break;
                }
                settings[2]--;
                break;
            }
            break;
        case 2:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 8;
                data->animationFrame = 15;
                self->phase++;
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                destination.x = g_dataEndingDestination.x;
                destination.y = g_dataEndingDestination.y;
                destination.z = g_dataEndingDestination.z;
                targetHeading = GetHeadingToShort(&position.x, &destination.x);
                self->rotation.heading += ANGLE_180;
                TurnEntityToward((struct EntityBody *)self, (short)targetHeading, 32);
                self->rotation.heading -= ANGLE_180;
                MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -16);
                break;
            }
            if (self->animationFrame >= 37) {
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                destination.x = g_dataEndingDestination.x;
                destination.y = g_dataEndingDestination.y;
                destination.z = g_dataEndingDestination.z;
                targetHeading = GetHeadingToShort(&position.x, &destination.x);
                self->rotation.heading += ANGLE_180;
                TurnEntityToward((struct EntityBody *)self, (short)targetHeading, 32);
                self->rotation.heading -= ANGLE_180;
                MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -16);
                break;
            }
            break;
        case 3:
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            destination.x = g_dataEndingDestination.x;
            destination.y = g_dataEndingDestination.y;
            destination.z = g_dataEndingDestination.z;
            targetHeading = GetHeadingToShort(&position.x, &destination.x);
            self->rotation.heading += ANGLE_180;
            TurnEntityToward((struct EntityBody *)self, (short)targetHeading, 32);
            self->rotation.heading -= ANGLE_180;
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -16);
            position.x = self->position.components.x.parts.units;
            position.y = self->position.components.y.parts.units;
            position.z = self->position.components.z.parts.units;
            distance = GetDistanceXZShort(&position.x, &destination.x);
            if (distance < 8) {
                self->phase++;
                break;
            }
            break;
        case 4:
            if ((signed char)self->animationStatus < 0) {
                self->animation = 9;
                data->animationFrame = 0;
                break;
            }
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -16);
            break;
        case 6:
            self->animation = 10;
            data->animationFrame = 0;
            self->phase++;
            SetEyeAnimation(&data->face, 0, 0);
            settings[3] = 0;
            break;
        case 7:
            break;
    }
    Data_Ending_PlayScriptedMotion(self, g_dataEndingMotionCues);
}

/* 0x800E8548 */
void UpdateData_NinoArrival(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_dataNinoArrivalStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
}

extern ActorFunc g_dataFlutterFireVariant1States[];
extern uint8_t *g_dataFlutterFireVariant1Data;

/* 0x800E9958 */
void UpdateData_FlutterFire_Variant1(Actor *self)
{
    g_dataFlutterFireVariant1Data = (uint8_t *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_dataFlutterFireVariant1States[self->state](self);
}

extern ActorSceneFunc g_dataFlutterScenesVariants[];

/* 0x800E8FCC */
void UpdateData_FlutterScenes(Actor *self)
{
    unsigned int animation;
    int frame;
    int floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_dataFlutterScenesVariants[self->variant](self, &g_eventScene);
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
