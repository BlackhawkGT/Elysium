#include "scene_data.h"
#include "angles.h"
#include "clear_time_sprite_position.h"
#include "colors.h"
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
#include "player.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_video_task.h"

/* 0x800EF4AC */
void Stage54Event76_ShowClearTime(EventScene *scene)
{
    uint8_t *timeDigits = scene->actorTimeData.data.bytes;
    ClearTimeSpritePosition position;
    switch (scene->cuePhase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->cuePhase++;
        case 1:
            break;
        default:
            return;
    }
    DrawEventSprite(EVENT_SPRITE_CAPCOM_LOGO, COLOR_NEUTRAL, 2, CLEAR_TIME_SPRITE_OWN_POSITION);
    DrawEventSprite(EVENT_SPRITE_THANK_YOU_FOR_PLAYING, COLOR_NEUTRAL, 2, CLEAR_TIME_SPRITE_OWN_POSITION);
    DrawEventSprite(EVENT_SPRITE_TOTAL_PLAYTIME, COLOR_NEUTRAL, 2, CLEAR_TIME_SPRITE_OWN_POSITION);
    position.x = 72;
    position.y = 104;
    DrawEventSprite(timeDigits[0] / 10, COLOR_NEUTRAL, 2, &position);
    position.x = 96;
    DrawEventSprite(timeDigits[0] % 10, COLOR_NEUTRAL, 2, &position);
    position.x = 120;
    DrawEventSprite(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
    position.x = 136;
    DrawEventSprite(timeDigits[1] / 10, COLOR_NEUTRAL, 2, &position);
    position.x = 160;
    DrawEventSprite(timeDigits[1] % 10, COLOR_NEUTRAL, 2, &position);
    position.x = 184;
    DrawEventSprite(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
    position.x = 200;
    DrawEventSprite(timeDigits[2] / 10, COLOR_NEUTRAL, 2, &position);
    position.x = 224;
    DrawEventSprite(timeDigits[2] % 10, COLOR_NEUTRAL, 2, &position);
    if (g_screenFadeDirection == 0 && (g_controller0Pressed & (PAD_START | CONFIRM_BUTTON)) != 0) {
        AdvanceEventSceneCue(1);
    }
}
