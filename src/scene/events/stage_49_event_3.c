#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_video_task.h"

/* 0x800E7674 */
void Stage49EventCue0(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            g_playerFlags &= ~ENTITY_VISIBLE;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            PlaySoundAlways(0x2a4);
            break;
        case 120:
            transition->state = -1;
            transition->stage = 0x49;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
    EmitTexturedScreenPrimitive(0x42606060);
    EmitTexturedScreenPrimitive(0x22686868);
}

/* 0x800E7F20 */
void Stage49EventAlternateCue2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_playerFlags &= ~ENTITY_VISIBLE;
            break;
        case 375:
            StartScreenFade(FADE_OUT_TO_BLACK_SLOW, 0);
            break;
    }
    if (scene->cueTime > 375 && g_screenFadeDirection == 0) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x49;
        transition->area = 2;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E79F0 */
void Stage49EventCue4(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
        case 175:
            transition->state = -1;
            transition->stage = 0x49;
            transition->area = 1;
            transition->posZ = 16;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}
