#include "calinca_ruins_scene_tables.h"
#include "runtime_startup.h"
#include "player_struct.h"
#include "player_views.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "flag_names.h"
#include "area_transition.h"
#include "entity.h"
#include "player.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_video_task.h"
#include "scene_functions.h"


/* 0x800F88C8 */
void RunEventTimelineDimOnSkip_NoCueCheck(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FCA64 */
void CalincaRuinsEvent48_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            return;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            scene->phase = 2;
            return;
        case 2:
            scene->phase++;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x2d;
            transition->area = 5;
            if (IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED) == 0) {
                transition->posX = -128;
            } else {
                transition->posX = 128;
            }
            transition->posZ = 1680;
            transition->angle = 2048;
            transition->posY = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            return;
        case 3:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_CLEAR, 0);
            }
            ControlEntityPools(0xefe, POOLS_REMOVE);
            SpawnCountingGroup(6);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->flags |= ENTITY_VISIBLE;
            FinishEventScene();
            return;
    }
}
