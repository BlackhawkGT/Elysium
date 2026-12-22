#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_tables.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

#define MAP_CELL_AT(x, z) g_mapCells[(x) - g_mapCellMinX + g_mapCellCountX * ((z) - g_mapCellMinZ)]

/* 0x800E8104 */
void CalincaEvent27_TurnPairApart(EventScene *scene)
{
    int time;
    short turnStep;
    time = scene->time;
    if (time < 10)
        return;
    if (time > 120)
        return;
    turnStep = (short)(time >> 3);
    if (turnStep > 8) {
        turnStep = 8;
    }
    scene->entitiesData.bodies[0]->rotation.heading += turnStep;
    scene->entitiesData.bodies[1]->rotation.heading -= turnStep;
}

/* 0x800E7E98 */
void CalincaEvent27_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
        case 1:
            scene->phase++;
            transition->state = 3;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0xb;
            transition->area = scene->actorTimeData.data.calinca27.nextArea;
            if (scene->actorTimeData.data.calinca27.nextArea != 0) {
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = -464;
                transition->angle = ANGLE_180;
            } else {
                transition->posX = 0;
                transition->posY = -896;
                transition->posZ = 896;
                transition->angle = 0;
            }
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            g_sceneHeldButtons = 0;
            if (scene->actorTimeData.data.calinca27.nextArea != 0) {
                SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[0], 0);
                SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[1], 0);
                PlaySoundAlways(MUSIC_YOSYONKE_GALLERY);
            } else {
                SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[0], 0);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            }
            RestoreSceneControlLock();
            FinishEventScene();
            return;
    }
}

/* 0x800E801C */
void CalincaEvent27_StandPlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800E7E20 */
void CalincaEvent27_RunTimelineAndTurnPair(EventScene *scene)
{
    scene->actorTimeData.actor.actorPart = scene->part;
    scene->actorTimeData.actor.actorCue = scene->cue;
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        CalincaEvent27_TurnPairApart(scene);
        AdvanceEventSceneTimeline();
        return;
    }
    scene->step = 2;
    AdvanceEventSceneTimeline();
}

/* 0x800E7B28 */
void CalincaEvent27_StartDoorScene(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    EntityBody *player = &g_playerEntity;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            switch (g_gameplayState.location.bytes.area) {
                case 0:
                    scene->actorTimeData.data.calinca27.nextArea = 1;
                    BeginEventSceneTimeline(g_calincaEvent27Area0CameraScript, g_calincaEvent27Timeline);
                    ResetSceneViewState();
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.parts.units = 0;
                    player->position.components.y.parts.units = -896;
                    player->position.components.z.parts.units = 944;
                    player->rotation.heading = ANGLE_180;
                    scene->entitiesData.entities[0] = SpawnStageEntity(&g_calincaEvent27Area0Doors.halves[0]);
                    scene->entitiesData.entities[1] = SpawnStageEntity(&g_calincaEvent27Area0Doors.halves[1]);
                    *(uint16_t *)&scene->actorTimeData.data.calinca27.doorPieces[0] =
                        *(uint16_t *)&MAP_CELL_AT(63, 66).attribute;
                    *(uint16_t *)&scene->actorTimeData.data.calinca27.doorPieces[1] =
                        *(uint16_t *)&MAP_CELL_AT(64, 66).attribute;
                    SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[0], 1);
                    SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[1], 1);
                    break;
                case 1:
                    scene->actorTimeData.data.calinca27.nextArea = 0;
                    BeginEventSceneTimeline(g_calincaEvent27Area1CameraScript, g_calincaEvent27Timeline);
                    ResetSceneViewState();
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.parts.units = 0;
                    player->position.components.y.parts.units = 0;
                    player->position.components.z.parts.units = -336;
                    player->rotation.heading = 0;
                    scene->entitiesData.entities[1] = SpawnStageEntity(&g_calincaEvent27Area1Doors.halves[0]);
                    scene->entitiesData.entities[0] = SpawnStageEntity(&g_calincaEvent27Area1Doors.halves[1]);
                    *(uint16_t *)&scene->actorTimeData.data.calinca27.doorPieces[0] =
                        *(uint16_t *)&MAP_CELL_AT(63, 62).attribute;
                    SetMapPieceFlagBit((uint16_t)scene->actorTimeData.data.calinca27.doorPieces[0], 1);
                    break;
            }
            AdvanceEventSceneTimeline();
            scene->phase++;
            break;
        case 1:
            if (TryEnterPlayerEventState() == 0)
                scene->phase++;
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x10);
                scene->phase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x10);
                scene->phase++;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0)
                EVENT_START_STEP(scene, 1);
            break;
    }
}

/* 0x800E8050 */
void CalincaEvent27_DoNothing(void *unused)
{
}

/* 0x800E8058 */
void CalincaEvent27_DoNothing2(void *unused)
{
}

/* 0x800E8060 */
void CalincaEvent27_SkatePlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    int frame;
    frame = scene->cueTime;
    if (frame == 0) {
        g_sceneHeldButtons = player->forwardButton | player->skateButton;
        RequestPlayerAnimation(2, 8, PLAYER_ANIMATION_RESTART);
    } else {
        if (frame == 1) {
            ReleasePlayerFromEvent();
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -8);
            return;
        }
        if (frame >= 20) {
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -30);
        }
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -8);
}
