#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "scene_functions.h"
#include "game_player_animation.h"

/* 0x800EEC54 */
void StartPlayerAnimation53AtCue(EventScene *scene)
{
    if (scene->cueTime == 0) {
        TryEnterPlayerEventState();
        RequestPlayerAnimation(0x53, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800EEC94 */
void OpenDoorAtCue(EventScene *scene)
{
    if (scene->cueTime == 0)
        scene->entitiesData.models[0]->step = 1;
}
