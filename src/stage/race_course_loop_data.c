#include "game_functions.h"
#include "race_course_callbacks.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "race_countdown.h"
#include "race_state.h"
#include "scalar_types.h"

void ResetPlayerAndGaugesForStages59To5B(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);
void StartScrollingSprite(SmallEntity *self);
void StartRaceCountdown(SmallEntity *self);
void StartPlayerOnSpecialCellCheck(SmallEntity *self);

/* 0x800EB994 in DAT/ST5BT.BIN */
/* 0x800E9B3C in DAT/ST59T.BIN */
SmallEntityFunc g_raceCourseRaceStates[] = {
    ResetPlayerAndGaugesForStages59To5B,
    RaceCourse_RunStep,
    DespawnSmallEntity,
};

/* 0x800EB9C0 in DAT/ST5BT.BIN */
/* 0x800E9B68 in DAT/ST59T.BIN */
SmallEntityFunc g_raceCourseScrollingSpriteStates[] = {
    StartScrollingSprite,
    DrawScrollingSpriteWhenVisible,
    DespawnSmallEntity,
};

/* 0x800EB9CC in DAT/ST5BT.BIN */
/* 0x800E9B74 in DAT/ST59T.BIN */
SmallEntityFunc g_raceCourseCountdownStates[] = {
    StartRaceCountdown,
    PlayCountdownSprite,
    DespawnSmallEntity,
};

/* 0x800EB9D8 in DAT/ST5BT.BIN */
/* 0x800E9B80 in DAT/ST59T.BIN */
SmallEntityFunc g_raceCourseSpecialCellStates[] = {
    StartPlayerOnSpecialCellCheck,
    UpdatePlayerOnSpecialCellFlag,
    DespawnSmallEntity,
};

/* 0x800EB9E4 in DAT/ST5BT.BIN */
/* 0x800E9B8C in DAT/ST59T.BIN */
SmallEntityFunc *g_raceCourseStates[4] = {
    g_raceCourseRaceStates,
    g_raceCourseScrollingSpriteStates,
    g_raceCourseCountdownStates,
    g_raceCourseSpecialCellStates,
};

/* 0x800E9E60 in DAT/ST59T.BIN */
RaceCourseWork *g_raceCourseData = 0;

/* 0x800E9E64 in DAT/ST59T.BIN */
RaceSpeedDisplay *g_raceSpeedDisplay = 0;

/* 0x800E9E68 in DAT/ST59T.BIN */
RaceCountdownSprite *g_raceCountdown = 0;

/* 0x800E9E6C in DAT/ST59T.BIN */
struct RaceState *g_currentRace = 0;

/* 0x801029FC */
uint32_t g_elapsedTimeGlyphs[10] = {
    0x200108, 0x100008, 0x200110, 0x100008, 0x200118, 0x100008, 0x1E00FA, 0x100010, 0x1000F0, 0x200048,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_race_course_loop_data[] = {
    {"DAT/ST3001T.BIN", (void *)&g_elapsedTimeGlyphs, sizeof(g_elapsedTimeGlyphs)},
    {"DAT/ST30T.BIN", (void *)&g_elapsedTimeGlyphs, sizeof(g_elapsedTimeGlyphs)},
    {"DAT/ST59T.BIN", (void *)&g_currentRace, sizeof(g_currentRace)},
    {"DAT/ST59T.BIN", (void *)&g_raceCountdown, sizeof(g_raceCountdown)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseCountdownStates, sizeof(g_raceCourseCountdownStates)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseData, sizeof(g_raceCourseData)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseRaceStates, sizeof(g_raceCourseRaceStates)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseScrollingSpriteStates, sizeof(g_raceCourseScrollingSpriteStates)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseSpecialCellStates, sizeof(g_raceCourseSpecialCellStates)},
    {"DAT/ST59T.BIN", (void *)&g_raceCourseStates, sizeof(g_raceCourseStates)},
    {"DAT/ST59T.BIN", (void *)&g_raceSpeedDisplay, sizeof(g_raceSpeedDisplay)},
    {"DAT/ST5AT.BIN", (void *)&g_currentRace, sizeof(g_currentRace)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCountdown, sizeof(g_raceCountdown)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseCountdownStates, sizeof(g_raceCourseCountdownStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseData, sizeof(g_raceCourseData)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseRaceStates, sizeof(g_raceCourseRaceStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseScrollingSpriteStates, sizeof(g_raceCourseScrollingSpriteStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseSpecialCellStates, sizeof(g_raceCourseSpecialCellStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceCourseStates, sizeof(g_raceCourseStates)},
    {"DAT/ST5AT.BIN", (void *)&g_raceSpeedDisplay, sizeof(g_raceSpeedDisplay)},
    {"DAT/ST5BT.BIN", (void *)&g_currentRace, sizeof(g_currentRace)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCountdown, sizeof(g_raceCountdown)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseCountdownStates, sizeof(g_raceCourseCountdownStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseData, sizeof(g_raceCourseData)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseRaceStates, sizeof(g_raceCourseRaceStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseScrollingSpriteStates, sizeof(g_raceCourseScrollingSpriteStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseSpecialCellStates, sizeof(g_raceCourseSpecialCellStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceCourseStates, sizeof(g_raceCourseStates)},
    {"DAT/ST5BT.BIN", (void *)&g_raceSpeedDisplay, sizeof(g_raceSpeedDisplay)},
    {0},
};
