#include "scene_data.h"
#include "angles.h"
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
#include "message_ids.h"
#include "player.h"
#include "race_state.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "main_resource_updates.h"
#include "main_video_task.h"

/* 0x800E7910 */
void RaceCourse_ShowStartMenu(SmallEntity *course)
{
    switch (course->phase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
            ClearGameFlag(FLAG_RACE_MENU_START_CHOSEN);
            ClearGameFlag(FLAG_RACE_MENU_COURSE_CHOSEN);
            ClearGameFlag(FLAG_RACE_MENU_COURSE_1_CHOSEN);
            ClearGameFlag(FLAG_RACE_MENU_COURSE_2_CHOSEN);
            ClearGameFlag(FLAG_RACE_MENU_COURSE_3_CHOSEN);
            g_currentRace->time = 0;
            g_currentRace->checkpoint = -1;
            g_currentRace->freezeFrames = 0;
            g_currentRace->blinkTimer = 0;
            g_currentRace->rollRow = 0;
            g_currentRace->rollStep = 0;
            SpawnStageEntities(g_raceCourseEntities[g_currentRace->course],
                               g_raceCourseEntityCounts[g_currentRace->course]);
            ++course->phase;
            break;
        case 1:
            if (!g_screenFadeDirection) {
                ResetMessageBox(0, 1);
                OpenMessageBox(0, g_loadedMessages, MESSAGE_RACE_MENU);
                ++course->phase;
            }
            break;
        case 2:
            if (GetMessageBoxStatus(0))
                break;
            if (IsGameFlagSet(FLAG_RACE_MENU_START_CHOSEN)) {
                course->step = 1;
                ENTITY_RESET_PHASE(course);
                return;
            }
            if (IsGameFlagSet(FLAG_RACE_MENU_COURSE_CHOSEN)) {
                RestorePlayerEquipment();
                ++course->phase;
                if (IsGameFlagSet(FLAG_RACE_MENU_COURSE_1_CHOSEN)) {
                    StashPlayerEquipment();
                    StartAreaTransitionWithFade(0x59, 0, &g_raceCourseStarts[0]);
                    return;
                }
                if (IsGameFlagSet(FLAG_RACE_MENU_COURSE_2_CHOSEN)) {
                    StashPlayerEquipment();
                    StartAreaTransitionWithFade(0x5a, 0, &g_raceCourseStarts[1]);
                    return;
                }
                StashPlayerEquipment();
                StartAreaTransitionWithFade(0x5b, 0, &g_raceCourseStarts[2]);
                return;
            }
            if (IsGameFlagSet(FLAG_RACE_MENU_CANCEL_CHOSEN)) {
                course->step = 7;
                ENTITY_RESET_PHASE(course);
            }
            break;
    }
}

/* 0x800E9B9C */
/* Where each of the 3 courses starts. */
AreaDoorSpot g_raceCourseStarts[3] = {
    /* 0 */ { -3151, -656, -7936, 3072 },
    /* 1 */ { -3183, -304, -9984, 3072 },
    /* 2 */ { -2679, -704, -9984, 3072 },
};
