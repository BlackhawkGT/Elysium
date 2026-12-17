#include "event_scene.h"
#include "event_scene_render.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "stage54_scene_render.h"
#include "load_game_screen.h"
#include "colors.h"
#include "flag_names.h"
#include "main_video_task.h"

/* 0x800EEA40 */
void ShowPlayTimeScreen(EventScene *scene)
{
    EventSpritePosition position;
    uint8_t *data;
    uint32_t seconds;
    uint32_t minutes;
    data = scene->actorTimeData.data.bytes;
    switch (scene->cuePhase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                DrawEventSpriteById(EVENT_SPRITE_CAPCOM_LOGO, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                DrawEventSpriteById(EVENT_SPRITE_THANK_YOU_FOR_PLAYING, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                DrawEventSpriteById(EVENT_SPRITE_TOTAL_PLAYTIME, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                seconds = (uint32_t)g_playTime / 60;
                data[8] = seconds % 60;
                minutes = seconds / 60;
                data[7] = minutes % 60;
                data[6] = minutes / 60;
                position.x = 72;
                position.y = 104;
                DrawEventSpriteById(data[6] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 96;
                DrawEventSpriteById(data[6] % 10, COLOR_NEUTRAL, 2, &position);
                position.x = 120;
                DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
                position.x = 136;
                DrawEventSpriteById(data[7] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 160;
                DrawEventSpriteById(data[7] % 10, COLOR_NEUTRAL, 2, &position);
                position.x = 184;
                DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
                position.x = 200;
                DrawEventSpriteById(data[8] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 224;
                DrawEventSpriteById(data[8] % 10, COLOR_NEUTRAL, 2, &position);
                DrawScrollingBackground(1);
                scene->cuePhase++;
                return;
            }
            DrawEventSpriteById(EVENT_SPRITE_THE_END, COLOR_NEUTRAL, 6, EVENT_SPRITE_OWN_POSITION);
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
            DrawEventSpriteById(EVENT_SPRITE_CAPCOM_LOGO, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            DrawEventSpriteById(EVENT_SPRITE_THANK_YOU_FOR_PLAYING, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            DrawEventSpriteById(EVENT_SPRITE_TOTAL_PLAYTIME, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            seconds = (uint32_t)g_playTime / 60;
            data[8] = seconds % 60;
            minutes = seconds / 60;
            data[7] = minutes % 60;
            data[6] = minutes / 60;
            position.x = 72;
            position.y = 104;
            DrawEventSpriteById(data[6] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 96;
            DrawEventSpriteById(data[6] % 10, COLOR_NEUTRAL, 2, &position);
            position.x = 120;
            DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
            position.x = 136;
            DrawEventSpriteById(data[7] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 160;
            DrawEventSpriteById(data[7] % 10, COLOR_NEUTRAL, 2, &position);
            position.x = 184;
            DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
            position.x = 200;
            DrawEventSpriteById(data[8] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 224;
            DrawEventSpriteById(data[8] % 10, COLOR_NEUTRAL, 2, &position);
            DrawScrollingBackground(1);
            return;
    }
}
