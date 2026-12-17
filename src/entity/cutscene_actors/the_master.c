#include "frame_counter.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "struct_copies.h"
#include "flag_names.h"
#include "game_macros.h"
#include "random.h"
#include "the_master_scene.h"
#include "angles.h"
#include "barrell_scene.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800E8804 */
void UpdateTheMaster(Actor *self)
{
    uint16_t entityFloorHeight;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_theMasterVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if (self->velocity.x != 0 || self->velocity.z != 0) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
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
            AddShadow((struct EntityBody *)self, 64, 256, 0);
        }
    }
}

/* 0x800E89A4 */
void UpdateTheMaster_FirstSpeech(Actor *self, EventScene *scene)
{
    SceneActorData *motion;

    motion = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_theMasterCollisionShape;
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
        motion->motionCueIndicesData.animation.animationFlags |= (SCENE_ACTOR_DRAW_SHADOW | SCENE_ACTOR_ON_FLOOR);
        InitializeDualMotionTrack(motion, g_theMasterEyeAnimations, g_theMasterMouthAnimations);
        HoldEyes(self, motion, 0);
        HoldMouth(self, motion, 0);
        self->parts[4].display &= ~PART_HIDDEN;
        self->parts[11].display |= PART_HIDDEN;
    }
    switch (scene->cueTime) {
        /* Any number below 61 compiles the same here. */
        case 1:
            break;
        case 61:
            self->animation = 1;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->rotation.heading = ANGLE_135;
            break;
        case 82:
        case 151:
            self->animation = 2;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(motion, 0, 0);
            break;
        case 133:
            HoldMouth(self, motion, 0);
            break;
        case 171:
            HoldMouth(self, motion, 0);
            break;
        case 191:
            self->animation = 3;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 1, 0);
            break;
        case 196:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 211:
            HoldMouth(self, motion, 0);
            break;
        case 231:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 279:
            HoldMouth(self, motion, 0);
            break;
        case 331:
            self->animation = 4;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 2, 0);
            SetMouthAnimation(motion, 1, 0);
            break;
        case 391:
            HoldMouth(self, motion, 3);
            break;
        case 421:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 441:
            HoldMouth(self, motion, 3);
            break;
        case 501:
            self->rotation.heading = ANGLE_180;
            break;
        case 671:
            self->animation = 5;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            HoldEyes(self, motion, 6);
            HoldMouth(self, motion, 3);
            break;
        case 681:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 690:
            HoldMouth(self, motion, 3);
            break;
        case 721:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 741:
            HoldMouth(self, motion, 3);
            break;
        case 761:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 791:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 861:
            HoldMouth(self, motion, 3);
            break;
        case 896:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 991:
            HoldMouth(self, motion, 3);
            break;
        case 1019:
            SetEyeAnimation(motion, 3, 0);
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1033:
            HoldMouth(self, motion, 3);
            break;
        case 1061:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1081:
            HoldMouth(self, motion, 3);
            break;
        case 1101:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1181:
            HoldMouth(self, motion, 3);
            break;
        case 1211:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1251:
            HoldMouth(self, motion, 3);
            break;
        case 1291:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1331:
            HoldMouth(self, motion, 3);
            break;
        case 1361:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1381:
            HoldMouth(self, motion, 3);
            break;
        case 1411:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1441:
            HoldMouth(self, motion, 3);
            break;
        case 1461:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1509:
            HoldMouth(self, motion, 3);
            break;
        case 1521:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 1541:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1571:
            HoldMouth(self, motion, 3);
            break;
        case 1601:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1641:
            HoldMouth(self, motion, 3);
            break;
        case 1671:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1701:
            HoldMouth(self, motion, 3);
            break;
        case 1721:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1791:
            HoldMouth(self, motion, 3);
            break;
        case 1811:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 1831:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1879:
            HoldMouth(self, motion, 3);
            break;
        case 1911:
            SetMouthAnimation(motion, 1, 0);
            break;
        case 1951:
            HoldMouth(self, motion, 3);
            break;
        case 1971:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 2001:
            motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 2031:
            HoldMouth(self, motion, 0);
            break;
        case 2061:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 2091:
            HoldMouth(self, motion, 0);
            break;
        case 2111:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 2134:
            HoldMouth(self, motion, 0);
            break;
        case 2161:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 2191:
            HoldMouth(self, motion, 0);
            break;
        case 2211:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 2241:
            HoldMouth(self, motion, 0);
            break;
    }
}

/* 0x800E97E8 */
void UpdateTheMaster_TalkThenFadeAway(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    Unit *effect;
    int i;
    short brightness;
    motion = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_theMasterCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 12;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_theMasterEyeAnimations, g_theMasterMouthAnimations);
        HoldEyes(self, motion, 12);
        HoldMouth(self, motion, 11);
        self->parts[4].display &= ~PART_HIDDEN;
        self->parts[11].display |= PART_HIDDEN;
    }
    switch (scene->cueTime) {
        /* No action on the first frame of the cue. */
        case 1:
            break;
        case 201:
            self->step = 15;
            self->animation = 13;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 211:
            HoldEyes(self, motion, 11);
            break;
        case 241:
            self->step = 7;
            HoldEyes(self, motion, 12);
            SetMouthAnimation(motion, 4, 0);
            break;
        case 251:
            HoldMouth(self, motion, 11);
            break;
        case 271:
            SetMouthAnimation(motion, 4, 0);
            break;
        case 301:
            self->step = 3;
            SetEyeAnimation(motion, 7, 0);
            HoldMouth(self, motion, 11);
            break;
        case 331:
            SetMouthAnimation(motion, 4, 0);
            break;
        case 421:
            HoldMouth(self, motion, 11);
            break;
        case 561:
            self->step = 1;
            self->animation = 14;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(motion, 5, 0);
            break;
        case 581:
            HoldMouth(self, motion, 11);
            break;
        case 631:
            SetEyeAnimation(motion, 8, 0);
            SetMouthAnimation(motion, 5, 0);
            break;
        case 651:
            HoldMouth(self, motion, 11);
            break;
        case 661:
            SetMouthAnimation(motion, 5, 0);
            break;
        case 696:
            HoldMouth(self, motion, 11);
            break;
        case 791:
            SetMouthAnimation(motion, 5, 0);
            break;
        case 821:
            HoldMouth(self, motion, 11);
            break;
        case 851:
            SetEyeAnimation(motion, 8, 0);
            break;
        case 891:
            SetMouthAnimation(motion, 5, 0);
            break;
        case 921:
            HoldMouth(self, motion, 11);
            break;
        case 971:
            SetMouthAnimation(motion, 5, 0);
            break;
        case 1011:
            HoldMouth(self, motion, 11);
            break;
        case 1041:
            SetMouthAnimation(motion, 5, 0);
            break;
        case 1081:
            HoldMouth(self, motion, 11);
            break;
        case 1121:
            self->step = 255;
            SetPrimaryMotionModeBits(self, 1, 1);
            self->tint = 0x18c6;
            break;
        case 1265:
            self->subPhase = 1;
            break;
    }
    if (self->step != 0 && (self->step == 255 || (g_frameCounter & self->step) == 0)) {
        for (i = 0; i < 2; i++) {
            effect = CreateStageUnit();
            if (effect != 0) {
                effect->flags = 3;
                effect->type = 0x21;
                effect->variant = 3;
                effect->spawnFlags |= 2;
                effect->spawn.settings.spawnSetting = self->index;
                effect->spawn.settings.spawnSetting2 = NEXT_RANDOM2() & 0xf;
                effect->spawn.settings.spawnSetting3 = 0;
                effect->spawn.settings.spawnSetting4 = 0;
            }
        }
    }
    switch (self->subPhase) {
        case 0:
            break;
        case 1:
            self->subPhase++;
            motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 6;
        case 2:
            brightness = motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer;
            if (brightness > 0) {
                self->tint = brightness | (brightness << 5) | (brightness << 10);
                motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer--;
                return;
            }
            RemoveActor(self);
            break;
    }
}

/* 0x800E9234 */
void UpdateTheMaster_SecondSpeech(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    motion = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_theMasterCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 6;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        motion->motionCueIndicesData.animation.animationFlags |= (SCENE_ACTOR_DRAW_SHADOW | SCENE_ACTOR_ON_FLOOR);
        InitializeDualMotionTrack(motion, g_theMasterEyeAnimations, g_theMasterMouthAnimations);
        HoldEyes(self, motion, 6);
        HoldMouth(self, motion, 7);
        self->tint = 0x318c;
        self->parts[4].display &= ~PART_HIDDEN;
        self->parts[11].display |= PART_HIDDEN;
    }
    switch (scene->cueTime) {
        /* No action on the first frame of the cue. */
        case 1:
            break;
        case 641:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 681:
            HoldMouth(self, motion, 7);
            break;
        case 691:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 711:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 759:
            HoldMouth(self, motion, 7);
            break;
        case 791:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 871:
            HoldMouth(self, motion, 7);
            break;
        case 901:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 951:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 966:
            HoldMouth(self, motion, 7);
            break;
        case 1001:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1049:
            HoldMouth(self, motion, 7);
            break;
        case 1081:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1129:
            HoldMouth(self, motion, 7);
            break;
        case 1181:
            SetEyeAnimation(motion, 3, 0);
            break;
        case 1211:
            self->animation = 7;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            HoldEyes(self, motion, 1);
            break;
        case 1214:
            HoldEyes(self, motion, 7);
            break;
        case 1221:
            HoldEyes(self, motion, 8);
            break;
        case 1231:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1261:
            HoldMouth(self, motion, 7);
            break;
        case 1321:
            SetEyeAnimation(motion, 4, 0);
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1331:
            HoldMouth(self, motion, 7);
            break;
        case 1361:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1397:
            HoldMouth(self, motion, 7);
            break;
        case 1481:
            self->animation = 8;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 5, 0);
            SetMouthAnimation(motion, 3, 0);
            break;
        case 1521:
            HoldMouth(self, motion, 7);
            break;
        case 1541:
            SetMouthAnimation(motion, 3, 0);
            break;
        case 1581:
            HoldMouth(self, motion, 7);
            break;
        case 1671:
            SetMouthAnimation(motion, 3, 0);
            break;
        case 1691:
            HoldMouth(self, motion, 7);
            break;
        case 1731:
            SetMouthAnimation(motion, 3, 0);
            break;
        case 1779:
            HoldMouth(self, motion, 7);
            break;
        case 1811:
            self->animation = 9;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(motion, 6, 0);
            break;
        case 1871:
            self->animation = 10;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            HoldEyes(self, motion, 10);
            SetMouthAnimation(motion, 2, 0);
            self->parts[11].display &= ~PART_HIDDEN;
            self->parts[4].display |= PART_HIDDEN;
            break;
        case 1874:
            HoldEyes(self, motion, 8);
            break;
        case 1881:
            HoldMouth(self, motion, 7);
            break;
        case 1921:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1951:
            HoldMouth(self, motion, 7);
            break;
        case 1991:
            self->animation = 11;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2017:
            HoldMouth(self, motion, 7);
            break;
        case 2031:
            self->animation = 12;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->parts[4].display &= ~PART_HIDDEN;
            self->parts[11].display |= PART_HIDDEN;
            break;
        case 2041:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2081:
            HoldMouth(self, motion, 7);
            break;
        case 2151:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2181:
            HoldMouth(self, motion, 7);
            break;
        case 2221:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2288:
            HoldMouth(self, motion, 7);
            break;
        case 2361:
            SetMouthAnimation(motion, 2, 0);
            break;
        case 2373:
            HoldMouth(self, motion, 7);
            break;
    }
}
