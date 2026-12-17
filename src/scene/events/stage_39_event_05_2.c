#include "angles.h"
#include "area_transition.h"
#include "background_layers.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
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
#include "game_player_animation.h"
#include "stage39_arrival_scene_steps.h"

/* 0x800EC010 */
void Stage39Event05_Part0Cue4(EventScene *scene)
{
    AreaTransition *transition;
    EntityBody *actor;
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 9, 0);
            SetMouthAnimation(&scene->playerFace, 9, 0);
            actor = scene->entitiesData.bodies[2];
            actor->spawn.settings.spawnSetting = 5;
            actor->spawn.settings.spawnSetting2 = 0;
            break;
        case 240:
            SetEyeAnimation(&scene->playerFace, 10, 0);
            SetMouthAnimation(&scene->playerFace, 8, 0);
            break;
        case 390:
            SetMouthAnimation(&scene->playerFace, 9, 0);
            break;
        case 530:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0xb, 0);
            SetMouthAnimation(&scene->playerFace, 10, 0);
            break;
        case 605:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x39;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EC178 */
void Stage39Event05_Part0Cue5(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 0) {
        g_playerFlags &= ~ENTITY_VISIBLE;
        g_backgroundLayers[0].height = 580;
        g_backgroundLayers[0].speed[0] = -384;
        PlaySound(0x2a0);
        scene->actorTimeData.data.stage39Event05.soundPlaying = 0;
        return;
    }
    if (scene->cueTime == 120) {
        transition = &g_areaTransition;
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x39;
        transition->area = 1;
        transition->posX = 64;
        transition->posY = 0;
        transition->posZ = -160;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EBB7C */
void Stage39Event05_Part0Cue0(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cueTime) {
        /* Any number below 300 compiles the same here. */
        case 0:
            break;
        case 300:
            g_backgroundLayers[0].height = 640;
            g_backgroundLayers[0].speed[0] = 0;
            break;
        case 565:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x39;
            transition->area = 1;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = -184;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
}
