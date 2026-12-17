#include "ps1_libgte.h"
#include "scene_audio_listener.h"
#include "camera.h"
#include "gameplay_state_views.h"
#include "map_render_settings.h"
#include "map_render_state.h"
#include "render_functions.h"
#include "scene_event_control.h"
#include "scene_event_runners.h"
#include "dialogue_event.h"
#include "player_struct.h"
#include "game_globals.h"
#include "event_scene_views.h"
#include "game_functions.h"
#include "stage_event_reset.h"
#include "message_functions.h"


/* 0x800C0A44 */
void StartEventScene(unsigned mode)
{
    if (g_player.life < 0 || (g_eventScene.flags & EVENT_RUNNING))
        return;
    if (g_dialogueEvent.active)
        EndDialogueEvent();
    ResetAllMessageBoxes(1);
    SetupEventScene(mode);
}

/* 0x800C0E90 */
void FinishEventScene(void)
{
    MapRenderSettings *fog = g_stageRenderSettings;
    Player *player;
    Camera *camera;
    SetFarColor(fog->fogColor[0], fog->fogColor[1], fog->fogColor[2]);
    g_nearDrawDistance = fog->nearDraw;
    SetMapRenderScaleLevel(fog->scaleShift);
    player = &g_player;
    player->eyeFrame = 0;
    player->mouthFrame = 0;
    player->invincible = 0;
    SetAudioListener(&player->position, &player->rotation, 0);
    camera = &g_cameraState;
    FICameraCut(); /* frame interpolation */
    camera->modeData.bytes.mode = 0;
    camera->shake = 0;
    camera->shakeHigh = 0;
    camera->shakeStep = 0;
    g_eventScene.flags = 0x40;
}

/* 0x800C0AB0 */
void SetupEventScene(unsigned mode)
{
    uint8_t flags;
    unsigned i;
    EventSceneResetWords *scene = (EventSceneResetWords *)&g_eventScene;
    Player *player;

    if (g_player.life < 0 || (scene->object.flags & EVENT_RUNNING))
        return;
    scene->object.flags = EVENT_RUNNING;
    scene->object.event = (uint8_t)mode;
    scene->object.cue = 0;
    scene->object.part = 0;
    scene->reset.step = 0;
    scene->reset.control = 0;
    ZeroWordRange(&scene->object.actorTimeData.data.words[0], &scene->object.actorTimeData.data.words[3]);
    scene->object.counter = 0;
    scene->object.cueTime = 0;
    scene->object.partTime = 0;
    scene->object.time = 0;
    for (i = 0; i < 32; ++i)
        scene->object.entitiesData.entities[i] = 0;
    scene->object.timeline = 0;
    scene->object.playerFace.eyes.motions = 0;
    scene->object.playerFace.mouth.motions = 0;
    *(uint32_t *)&scene->object.playerFace.eyes.motion = 0;
    *(uint32_t *)&scene->object.playerFace.mouth.motion = 0;
    player = &g_player;
    player->eyeFrame = 0;
    player->mouthFrame = 0;
    flags = player->engineFlags;
    *(signed char *)&player->invincible = -1;
    player->engineFlags = flags | ENGINE_UPDATE | ENGINE_DRAW;
    SetAudioListener(&g_cameraState.position, &g_cameraState.rotation, 1);
}
