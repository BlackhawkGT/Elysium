#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "door_scenes.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "scene_event_control.h"

/* 0x800EEBB4 */
void FinishDoorScene0(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    if (scene->phase == 0) {
        g_sceneHeldButtons = 0;
        if (*transitionState == 2) {
            (*transitionState)++;
            scene->phase++;
            return;
        }
    } else if (g_areaTransition.state == 0) {
        scene->entitiesData.headers[0]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800EF7A8 */
void FinishDoorScene1(EventScene *scene)
{
    signed char *transitionState = &g_areaTransition.state;
    if (scene->phase == 0) {
        g_sceneHeldButtons = 0;
        if (*transitionState == 2) {
            (*transitionState)++;
            scene->phase++;
            return;
        }
    } else if (g_areaTransition.state == 0) {
        scene->entitiesData.headers[0]->state = 2;
        scene->entitiesData.headers[1]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800FAC98 */
void FinishDoorScene2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            g_sceneHeldButtons = 0;
            scene->entitiesData.headers[0]->step = 0;
            scene->entitiesData.headers[0]->phase = 0;
            scene->entitiesData.headers[1]->step = 0;
            scene->entitiesData.headers[1]->phase = 0;
            PlaySoundAt(SOUND_DOOR_SHUT, 0);
            scene->phase++;
        case 1:
            if (transition->state == 2) {
                transition->state++;
                scene->phase++;
            }
        case 2:
            if (transition->state == 0) {
                scene->entitiesData.headers[0]->state = 2;
                scene->entitiesData.headers[1]->state = 2;
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800FB708 */
void FinishDoorScene6(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    AreaTransition *transition = &g_areaTransition;
    if (IsGameFlagSet(FLAG_ARRIVING_THROUGH_DOOR) == 0) {
        switch (scene->phase) {
            case 0:
                g_sceneHeldButtons = 0;
                scene->entitiesData.headers[0]->step = 0;
                scene->entitiesData.headers[0]->phase = 0;
                scene->entitiesData.headers[1]->step = 0;
                scene->entitiesData.headers[1]->phase = 0;
                PlaySoundAt(SOUND_DOOR_SHUT, 0);
                scene->phase++;
            case 1:
                if (transition->state == 2) {
                    transition->state++;
                    scene->phase++;
                    return;
                }
                break;
            case 2:
                if (transition->state == 0) {
                    scene->entitiesData.headers[0]->state = 2;
                    scene->entitiesData.headers[1]->state = 2;
                    SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
                    SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 0);
                    SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 0);
                    SetGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
                    RestoreSceneControlLock();
                    FinishEventScene();
                }
                break;
        }
    } else {
        PlaySoundAt(SOUND_DOOR_SHUT, 0);
        g_sceneHeldButtons = 0;
        scene->entitiesData.headers[0]->state = 2;
        scene->entitiesData.headers[1]->state = 2;
        ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
        ClearGameFlag(FLAG_ARRIVING_THROUGH_DOOR);
        SetMapPieceFlagBit(scene->actorTimeData.data.door.doorPiece, 0);
        SetMapPieceFlag(scene->actorTimeData.data.door.doorPiece, 0);
        SetMapPieceFlag(scene->actorTimeData.data.door.nextPiece, 0);
        RestoreSceneControlLock();
        FinishEventScene();
    }
}

/* 0x800FBBD0 */
void SetupPlayerRelativeCamera(PaddedShortVector shift, short view)
{
    /* Passed as one 8-byte value. y and the padding are unused. */
    SceneCamera *sceneCamera = &g_sceneCamera;
    Player *player = &g_player;
    FICameraCut(); /* frame interpolation */
    sceneCamera->follow = 0;
    sceneCamera->focus[0] = ((shift.x + player->position.components.x.parts.units) >> 1) << 16;
    sceneCamera->focus[1] = (player->position.components.y.parts.units - 160) << 16;
    sceneCamera->focus[2] = ((shift.z + player->position.components.z.parts.units) >> 1) << 16;
    sceneCamera->pitch = g_relativeCameraViews[view].x << 16;
    sceneCamera->heading = ((player->rotation.heading + g_relativeCameraViews[view].y) & ANGLE_MASK) << 16;
    sceneCamera->distance = g_relativeCameraViews[view].z << 16;
}
