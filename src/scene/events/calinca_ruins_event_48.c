#include "angles.h"
#include "area_transition.h"
#include "calinca_ruins_scene_tables.h"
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
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "runtime_startup.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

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

/* 0x800FC878 */
void CalincaRuinsEvent48_HidePlayerAndSetTransition(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    uint8_t *playerFlags = &g_playerFlags;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                scene->phase = 2;
                ControlEntityPools(0xefe, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x2d;
                transition->posX = 0;
                transition->posZ = 784;
                transition->angle = 2048;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                result = IsGameFlagSet(FLAG_CALINCA_RUINS_RED_BARRIER_RELEASED);
                if (result != 0) {
                    transition->posY = 0;
                    transition->area = 9;
                    AdvanceEventSceneCue(1);
                    BeginEventSceneTimeline(g_calincaRuinsEvent48Area9CameraScript, g_calincaRuinsEvent48Area9Timeline);
                } else {
                    transition->posY = -512;
                    transition->area = 7;
                    AdvanceEventSceneCue(1);
                    BeginEventSceneTimeline(g_calincaRuinsEvent48Area7CameraScript, g_calincaRuinsEvent48Area7Timeline);
                }
                AdvanceEventSceneTimeline();
            }
            break;
        case 2:
            scene->step = 1;
            scene->phase = 0;
            *playerFlags = *playerFlags & ~ENTITY_VISIBLE;
            AdvanceEventSceneTimeline();
            break;
    }
}

/* JP 0x800FF16C; US 0x800FF194 */
EventStep g_calincaRuinsEvent48Area7Timeline[2] = {
    EVENT_STEP(0, 0, 90, DoNothing),
    EVENT_END,
};

/* JP 0x800FF17C; US 0x800FF1A4 */
EventStep g_calincaRuinsEvent48Area9Timeline[2] = {
    EVENT_STEP(0, 0, 90, DoNothing),
    EVENT_END,
};
