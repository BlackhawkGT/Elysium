#include "angles.h"
#include "scene_event_control.h"
#include "scene_event_runners.h"
#include "event_scene_views.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "flag_names.h"
#include "game_flag_storage.h"
#include "stage_event_reset.h"
#include "controller.h"
#include "runtime_startup.h"
#include "game_functions.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scene_functions.h"
#include "scene_spawn_state.h"

/* 0x800C1080 */
void ResetSceneViewState(void)
{
    ControllerState *controller = &g_eventController;
    EventScene *scene = &g_eventScene;
    Player *player = &g_player;
    controller->previous = 0;
    scene->savedControlLock = player->controlLock;
    controller->repeat = 0;
    controller->doubleTapped = 0;
    controller->released = 0;
    controller->pressed = 0;
    controller->held = 0;
    player->controlLock = 0x40;
    if (scene->event != 0) {
        player->status = 0;
    }
}

/* 0x800C02B4 */
void ClearGameFlagGroup(uint32_t firstFlag)
{
    int flag;
    uint32_t *start;
    uint32_t *end;
    switch (firstFlag) {
        case 0:
            start = &g_gameFlagStorage.words[0];
            end = start + 71;
            break;
        case FLAG_GROUP_STORY_PART:
            start = &g_gameFlagStorage.words[0x2C];
            end = start + 7;
            break;
        case FLAG_GROUP_STAGE:
            start = &g_gameFlagStorage.words[0x34];
            end = start + 3;
            break;
        case FLAG_GROUP_DOORS:
            for (flag = 0x710; flag < 0x750; flag++) {
                ClearGameFlag(flag);
            }
            return;
        default:
            return;
    }
    ZeroWordRange(start, end);
}

/* 0x800C0364 */
void UpdateStageEvents(void)
{
    if (g_eventScene.flags == 0) {
        g_stageUpdaters[g_gameplayState.location.bytes.stage]();
    }
}

/* 0x800C0DE0 */
uint32_t AdvanceEventSceneCue(int steps)
{
    EventScene *scene = &g_eventScene;
    EventStep *timeline = scene->timeline != 0 ? scene->timeline : EmptyTimeline();
    EventStep *next;
    if ((uint8_t)timeline->part == 0xFF) {
        return 0xFFFFFFFE;
    }
    next = timeline + steps;
    scene->timeline = next;
    scene->flags |= EVENT_CUE_ADVANCED;
    scene->time++;
    if (scene->part != (uint8_t)next->part) {
        scene->part = (uint8_t)next->part;
        scene->partTime = 0;
        scene->cue = next->cue;
        scene->cueTime = 0;
        return 2;
    }
    scene->partTime++;
    scene->cue = next->cue;
    scene->cueTime = 0;
    return 1;
}

/* 0x800C0CA8 */
int AdvanceEventSceneTimeline(void)
{
    EventScene *scene = &g_eventScene;
    EventStep *timeline;
    EventStep *next;
    if ((scene->flags & EVENT_CUE_ADVANCED) != 0) {
        scene->flags &= ~EVENT_CUE_ADVANCED;
        return 3;
    }
    if ((scene->flags & EVENT_NO_CAMERA_SCRIPT) == 0) {
        ProcessSceneCommandStream(scene);
    }
    if ((scene->flags & EVENT_PAUSED) != 0) {
        return -3;
    }
    timeline = scene->timeline;
    if ((uint8_t)timeline->part == 0xFF) {
        return -2;
    }
    if (scene->time < 0x7FFFFFFF) {
        scene->time++;
    }
    if (scene->partTime < 0x7FFFFFFF) {
        scene->partTime++;
    }
    if (scene->cueTime < 0x7FFFFFFF) {
        scene->cueTime++;
    }
    if (timeline->frames == -1) {
        return -1;
    }
    if (timeline->frames == scene->cueTime) {
        next = timeline + 1;
        scene->timeline = next;
        if (scene->part != (uint8_t)next->part) {
            scene->part = (uint8_t)next->part;
            scene->partTime = 0;
            scene->cue = next->cue;
            scene->cueTime = 0;
            return 2;
        }
        scene->cue = next->cue;
        scene->cueTime = 0;
        return 1;
    }
    return 0;
}

/* 0x800C0B94 */
void BeginEventSceneTimeline(SceneWord *cameraScript, EventStep *timeline)
{
    SceneCamera *sceneCamera = &g_sceneCamera;
    CameraGlide *glide = &sceneCamera->focusGlide;
    Camera *camera = &g_cameraState;
    EventScene *scene = &g_eventScene;
    sceneCamera->roll = 0;
    sceneCamera->focusSpeed[2] = 0;
    sceneCamera->focusSpeed[1] = 0;
    sceneCamera->focusSpeed[0] = 0;
    sceneCamera->distanceSpeed = 0;
    sceneCamera->headingSpeed = 0;
    sceneCamera->pitchSpeed = 0;
    sceneCamera->positionSpeed[2] = 0;
    sceneCamera->positionSpeed[1] = 0;
    sceneCamera->positionSpeed[0] = 0;
    *(uint32_t *)&sceneCamera->follow = 0;
    sceneCamera->focus[0] = camera->target.x << 16;
    sceneCamera->focus[1] = camera->target.y << 16;
    sceneCamera->focus[2] = camera->target.z << 16;
    sceneCamera->heading = (camera->view.yaw & ANGLE_MASK) << 16;
    sceneCamera->pitch = (camera->view.pitch & ANGLE_MASK) << 16;
    sceneCamera->distance = (camera->view.distance & 0xfff) << 16;
    glide->length = 0;
    glide->time = 0;
    glide->to[2] = 0;
    glide->to[1] = 0;
    glide->to[0] = 0;
    glide->from[2] = 0;
    glide->from[1] = 0;
    glide->from[0] = 0;
    glide = &sceneCamera->viewGlide;
    glide->length = 0;
    glide->time = 0;
    glide->to[2] = 0;
    glide->to[1] = 0;
    glide->to[0] = 0;
    glide->from[2] = 0;
    glide->from[1] = 0;
    glide->from[0] = 0;
    sceneCamera->script = cameraScript;
    scene->timeline = timeline;
    scene->part = timeline->part;
    scene->cue = timeline->cue;
    camera->modeData.bytes.mode = 1;
    camera->shake = 0;
    camera->shakeHigh = 0;
    camera->shakeStep = 0;
}
