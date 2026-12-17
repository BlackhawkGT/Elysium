#ifndef MML2_RACE_STATE_H
#define MML2_RACE_STATE_H

#include "entity.h"
#include "scalar_types.h"
#include "flutter_fire.h"

typedef struct RaceState {
    uint32_t time;
    struct SmallEntity *countdown;
    struct SmallEntity *speedDisplay;
    struct SmallEntity *specialCellCheck;
    uint16_t startDelay;
    uint16_t freezeFrames;
    signed char checkpoint;
    uint8_t course;
    uint16_t blinkTimer;
    uint8_t rollRow;
    uint8_t rollStep;
} RaceState;

#define RACE_TIME_ROLL_DIGIT_MASK 0xfu
/* The clock stops here and the race ends with "Time's up!". */
#define RACE_TIME_LIMIT 288000

/* The speed the race's speedometer shows, kept in the course entity's data. */
typedef struct RaceSpeedDisplay {
    uint16_t _00;
    int16_t speed;
} RaceSpeedDisplay;

extern RaceSpeedDisplay *g_raceSpeedDisplay;

/* The course entity's data as the countdown and the results use it. */
typedef struct RaceCourseWork {
    uint16_t countdownSwingFrame;
    uint8_t bestTimePlace; /* InsertBestTime's result */
} RaceCourseWork;

extern RaceCourseWork *g_raceCourseData;

/* The race state lives in the stage's shared values, which are 16 words long (g_stageSharedValues through
   g_stageSharedValuesEnd). UpdateStage59To5B clears 61 words from their start, so the clear runs 45 words past them. */
typedef union RaceSharedStorage {
    RaceState race;
    uint32_t clearWords[61];
} RaceSharedStorage;
void UpdateRaceCheckpoint(SmallEntity *self);

#endif
