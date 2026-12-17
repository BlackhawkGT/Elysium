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
#include "player.h"
#include "quiz.h"
#include "quiz.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800E9AB0 */
void MandaEvent2B_SaveQuizRecord(Quiz *quiz)
{
    uint8_t record;
    if (quiz->prizesWon > 15) {
        quiz->prizesWon = 15;
    }
    if (quiz->wrongAnswers > 15) {
        quiz->wrongAnswers = 15;
    }
    record = quiz->wrongAnswers << 4 | quiz->prizesWon & 0xf;
    switch (quiz->course) {
        case 0:
            g_quizCourse1Record = record;
            break;
        case 1:
            g_quizCourse2Record = record;
            break;
        case 2:
            g_quizCourse3Record = record;
            if (quiz->wrongAnswers >= 10) {
                SetGameFlag(FLAG_QUIZ_COURSE_3_TEN_WRONG_ANSWERS);
            }
            break;
        default:
            g_quizCourse3Record = record;
            break;
    }
    ResetMessageBox(3, 1);
    quiz->finished |= 1;
}
