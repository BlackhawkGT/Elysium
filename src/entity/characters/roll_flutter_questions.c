#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "roll_bridge_scenes.h"
#include "menu_data.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "stage_spawn_record_views.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "wrapped_weapon_updates.h"

/* 0x800E7E58 */
void Roll_FlutterQuestions_RunSceneActor(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollFlutterBridgeSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.x = self->velocity.y = self->velocity.z = 0;
            self->acceleration.x = self->acceleration.y = self->acceleration.z = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->shadowXData.frameCount = 0;
            motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_DRAW_SHADOW;
            InitializeDualMotionTrack(motion, g_rollFlutterQuestionsEyeAnimations,
                                      g_rollFlutterQuestionsMouthAnimations);
            SetEyeAnimation(motion, 1, 0);
            SetMouthAnimation(motion, 2, 0);
            break;
        case 1:
            if (scene->cue == 6) {
                switch (scene->cueTime) {
                    case 11:
                        self->animation = 7;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 4, 0);
                        SetMouthAnimation(motion, 3, 0);
                        break;
                    case 91:
                        self->animation = 8;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 1, 0);
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 331:
                        SetEyeAnimation(motion, 1, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 341:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 351:
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 381:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 421:
                        self->animation = 9;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 5, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 451:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 466:
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 501:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 541:
                        self->animation = 10;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 6, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 611:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 631:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 661:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 691:
                        SetEyeAnimation(motion, 6, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 731:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 821:
                        self->animation = 11;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 15, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 871:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 891:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 991:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1041:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1051:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1061:
                        SetEyeAnimation(motion, 7, 0);
                        break;
                    case 1081:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1131:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1191:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1211:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1221:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1241:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1271:
                        SetEyeAnimation(motion, 7, 0);
                        break;
                    case 1301:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1331:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1361:
                        SetEyeAnimation(motion, 7, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1371:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1401:
                        SetEyeAnimation(motion, 7, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1461:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1541:
                        SetEyeAnimation(motion, 7, 0);
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 1561:
                        SetMouthAnimation(motion, 4, 0);
                        break;
                    case 1601:
                        self->animation = 12;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 8, 0);
                        SetMouthAnimation(motion, 6, 0);
                        break;
                    case 1641:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 1651:
                        SetMouthAnimation(motion, 6, 0);
                        break;
                    case 1681:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 1701:
                        SetEyeAnimation(motion, 8, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 1741:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 1761:
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 1861:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 1921:
                        self->animation = 13;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 9, 0);
                        SetMouthAnimation(motion, 7, 0);
                        break;
                    case 1941:
                        SetMouthAnimation(motion, 8, 0);
                        break;
                    case 1971:
                        SetMouthAnimation(motion, 7, 0);
                        break;
                    case 2021:
                        SetMouthAnimation(motion, 8, 0);
                        break;
                    case 2051:
                        self->animation = 14;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 10, 0);
                        SetMouthAnimation(motion, 9, 0);
                        break;
                    case 2061:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 2081:
                        SetMouthAnimation(motion, 9, 0);
                        break;
                    case 2121:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 2211:
                        self->animation = 15;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 2, 0);
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 2291:
                        self->animation = 16;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 3, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 2311:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 2321:
                        SetEyeAnimation(motion, 0, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 2391:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                }
            } else if (scene->cue == 7) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 7) {
                Roll_FlutterQuestions_PlayScriptedScene(self, scene);
            } else if (scene->cue == 8) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            if (scene->cue == 8) {
                switch (scene->cueTime) {
                    case 156:
                        self->animation = 17;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 12, 0);
                        SetMouthAnimation(motion, 8, 0);
                        break;
                    case 231:
                        self->animation = 18;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 13, 0);
                        SetMouthAnimation(motion, 10, 0);
                        break;
                    case 281:
                        self->animation = 19;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 14, 0);
                        SetMouthAnimation(motion, 11, 0);
                        break;
                }
            } else if (scene->cue == 9) {
                ENTITY_START_STATE(self, 4);
            }
            break;
        case 4:
            if (scene->cue == 9) {
                switch (scene->cueTime) {
                    case 1:
                        SetEyeAnimation(motion, 14, 0);
                        SetMouthAnimation(motion, 13, 0);
                        break;
                    case 31:
                        self->animation = 20;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(motion, 12, 0);
                        break;
                    case 71:
                        SetMouthAnimation(motion, 13, 0);
                        break;
                    case 125:
                        SetMouthAnimation(motion, 12, 0);
                        break;
                    case 175:
                        SetMouthAnimation(motion, 13, 0);
                        break;
                }
            }
            break;
    }
    if (self->acceleration.x != 0)
        self->velocity.x += self->acceleration.x;
    if (self->acceleration.z != 0)
        self->velocity.z += self->acceleration.z;
    if (self->velocity.x != 0 || self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
    }
}
