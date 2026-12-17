#include "teisel_opening_scenes.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "wrapped_weapon_updates.h"
#include "barrell_scene.h"
#include "entity_animation_functions.h"

/* 0x800E8AA4 */
void Teisel_RunTalkingSceneFromAnimation1(Actor *self, EventScene *scene)
{
    void *motion;
    int attached;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    motion = &self->data;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_teiselTalkingCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            InitializeDualMotionTrack(motion, g_teiselRunTalkingSceneFromAnimation0EyeAnimations,
                                      g_teiselRunTalkingSceneFromAnimation0MouthAnimations);
            HoldEyes(self, motion, 0);
            break;
        case 1:
            if (scene->cue == 11) {
                switch (scene->cueTime) {
                    case 11:
                        SetMouthAnimation(motion, 1, 0);
                        return;
                    case 26:
                        self->animation = 2;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        return;
                    case 94:
                        HoldMouth(self, motion, 7);
                        return;
                    case 131:
                        SetMouthAnimation(motion, 2, 0);
                        return;
                    case 41:
                    case 99:
                    case 219:
                        HoldMouth(self, motion, 3);
                        return;
                }
            }
            break;
    }
}

extern ActorFunc *g_teiselAfterForbiddenIslandSceneSteps[];

/* 0x800E8D58 */
void Teisel_AfterForbiddenIsland_RunVariantSceneStep(Actor *self)
{
    g_teiselAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        if (g_teiselMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.holdCurrentFrame != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
    } else {
        SetPrimaryAnimationFrameAndUpdate(
            self, self->animation, g_teiselMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        g_teiselMotionTrack->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
    }
    AdvanceFaceAnimation(self, &g_teiselMotionTrack->faceData.face);
}
