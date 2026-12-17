#include "position_math_functions.h"
#include "angles.h"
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
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "race_state.h"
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
#include "sound_names.h"
#include "audio_functions.h"

/* 0x800E8004 */
void RaceCourse_FinishRace(SmallEntity *race)
{
    switch (race->phase) {
        case 0:
            ResetSceneViewState();
            ResetMessageBox(0, 1);
            OpenMessageBox(0, g_loadedMessages, MESSAGE_RACE_GOAL);
            g_currentRace->freezeFrames = 0;
            g_currentRace->blinkTimer = 0;
            ++race->phase;
            return;
        case 1:
            if (!TryStartPlayerEvent()) {
                ++race->phase;
                return;
            }
            break;
        case 2:
            if (!GetMessageBoxStatus(0)) {
                unsigned course = g_currentRace->course;
                unsigned raceTime = g_currentRace->time, timeLimit = g_raceTimeLimits[course];
                if (raceTime <= timeLimit) {
                    g_raceReward = (((timeLimit - raceTime) >> 4) / 6) * 10 + g_raceFinishRewards[course];
                    AddZenny(g_raceReward);
                    PlaySoundPanned(SOUND_RACE_FINISHED_IN_TIME, 0, 0);
                    PlaySoundPanned(SOUND_ZENNY_PICKUP, 0, 0);
                    ResetMessageBox(0, 1);
                    OpenMessageBox(0, g_loadedMessages, MESSAGE_RACE_PRIZE);
                }
                ++race->phase;
                return;
            }
            break;
        case 3:
            if (!GetMessageBoxStatus(0)) {
                uint8_t place = InsertBestTime(race);
                g_raceCourseData->bestTimePlace = place;
                if (place < 3) {
                    race->step = 5;
                    ENTITY_RESET_PHASE(race);
                    return;
                }
                race->step = 6;
                ENTITY_RESET_PHASE(race);
            }
            break;
    }
}

/* 0x800E9C1C */
/* Time limit of each course on the race clock, which counts up by 32 each frame. */
int32_t g_raceTimeLimits[3] = {
    33600,
    38400,
    43200,
};

/* 0x800E9C28 */
/* Zenny for finishing each course; the time left adds more. */
int32_t g_raceFinishRewards[3] = {
    1000,
    1200,
    1500,
};
