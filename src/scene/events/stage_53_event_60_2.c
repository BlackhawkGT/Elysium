#include "angles.h"
#include "area_transition.h"
#include "callbacks.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "menu_functions.h"
#include "menus.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_state_words.h"
#include "main_tables.h"

/* 0x800EC8F0 */
void Stage53Event60_ChangeToArea2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 1401) {
        transition->state = -1;
        transition->stage = 0x53;
        transition->area = 2;
        transition->angle = ANGLE_270;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EC76C */
void Stage53Event60_LoadVoiceAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            break;
        case 10:
            break;
#if MML2_REGION_JP
        case 115:
#else
        case 180:
#endif
            scene->phase = 1;
            break;
    }
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            scene->flags |= EVENT_SKIP_LOCKED;
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 2:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x13b);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->actorTimeData.data.stage53Event60.voiceFileLoaded = 1;
                PlayVoiceClip(10);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x53;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = ANGLE_270;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}
