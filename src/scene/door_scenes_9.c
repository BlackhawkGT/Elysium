#include "door_scene_cues.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_globals.h"
#include "game_functions.h"
#include "player_struct.h"
#include "models_misc.h"
#include "scalar_types.h"
#include "sound_names.h"

/* 0x800EECB8 */
void ReleaseSwingingDoor(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.models[0]->step = 3;
        scene->entitiesData.models[0]->turnSpeed = SWINGING_DOOR_DATA(scene->entitiesData.models[0])->openAngle / 17;
        *(int16_t *)&scene->entitiesData.models[0]->turnAcceleration = -2;
    }
}

/* 0x800FB8C4 */
void OpenBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = 0;
        scene->entitiesData.models[0]->step = 1;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 1;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_OPEN, 0);
    }
}

/* 0x800FB990 */
void CloseBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = 0;
        scene->entitiesData.models[0]->step = 2;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 2;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_CLOSE, 0);
    }
}

/* 0x800FB9F0 */
void StopBothDoors(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->entitiesData.models[0]->step = 0;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 0;
        scene->entitiesData.models[1]->phase = 0;
    }
}

/* 0x800F99FC */
void StopBothDoorsAndWalkPlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->cueTime == 0) {
        g_sceneHeldButtons = player->forwardButton;
        scene->entitiesData.models[0]->step = 0;
        scene->entitiesData.models[0]->phase = 0;
        scene->entitiesData.models[1]->step = 0;
        scene->entitiesData.models[1]->phase = 0;
        PlaySoundAt(SOUND_DOOR_STOP, 0);
    }
}
