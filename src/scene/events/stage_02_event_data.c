#include "gpu_primitives.h"
#include "opening_event_cues.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_helpers.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void Stage02Event_BlackOutAndPlayVoice(EventScene *scene);
void Stage02Event_FadeIn(EventScene *scene);
void Stage02Event_GoToArea1(EventScene *scene);
void Stage02Event_PlaceAndSignalActors(EventScene *scene);
void Stage02Event_GoToArea2AndPlayVoice(EventScene *scene);
void Stage02Event_SpawnPart2Cue0Crowd(EventScene *scene);
void Stage02Event_RemoveSpawnedModels(EventScene *scene);
void Stage02Event_SpawnPart2Cue2Crowd(EventScene *scene);
void Stage02Event_SpawnPart2Cue4Crowd(EventScene *scene);
void Stage02Event_Part2Cue3(EventScene *scene);
void Stage02Event_Part2Cue5(EventScene *scene);
void Stage02Event_FadeMusicAndPlayVoice(EventScene *scene);
void Stage02Event_SwapModelsAndSpawnBonnes(EventScene *scene);
void Stage02Event_FadeScreenQuad(EventScene *scene);
void Stage02Event_BlinkQuadBriefly(EventScene *scene);
void Stage02Event_LoadAndPlayVoice(EventScene *scene);
void Stage02Event_StartSpawnSchedule(EventScene *scene);
void Stage02Event_Part2Cue13(EventScene *scene);
void Stage02Event_SetMapPiecesAndFadeOut(EventScene *scene);
void Stage02Event_DoNothing(void *unused);
void Stage02Event_DoNothing10(void *unused);
void Stage02Event_DoNothing11(void *unused);
void Stage02Event_DoNothing12(void *unused);
void Stage02Event_DoNothing13(void *unused);
void Stage02Event_DoNothing2(void *unused);
void Stage02Event_DoNothing3(void *unused);
void Stage02Event_DoNothing4(void *unused);
void Stage02Event_DoNothing5(void *unused);
void Stage02Event_DoNothing6(void *unused);
void Stage02Event_DoNothing7(void *unused);
void Stage02Event_DoNothing8(void *unused);
void Stage02Event_DoNothing9(void *unused);

/* 0x800E7114 */
Stage02ScreenRects g_stage02ShrinkingScreenRects = {
    { { 896, 384, 32, 128 }, { 944, 320, 16, 64 }, { 934, 448, 26, 64 } },
};

/* 0x800F2114 */
EventStep g_stage02EventTimeline[33] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage02Event_BlackOutAndPlayVoice),
    EVENT_STEP(0, 1, 930, Stage02Event_FadeIn),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage02Event_GoToArea1),
    EVENT_STEP(1, 0, 60, Stage02Event_DoNothing),
    EVENT_STEP(1, 1, 152, Stage02Event_DoNothing2),
    EVENT_STEP(1, 2, 204, Stage02Event_DoNothing3),
    EVENT_STEP(1, 3, 79, Stage02Event_DoNothing4),
    EVENT_STEP(1, 4, 210, Stage02Event_DoNothing5),
    EVENT_STEP(1, 5, 252, Stage02Event_DoNothing6),
    EVENT_STEP(1, 6, 70, Stage02Event_PlaceAndSignalActors),
    EVENT_STEP(1, 7, 499, Stage02Event_DoNothing7),
    EVENT_STEP(1, 8, 740, Stage02Event_DoNothing8),
    EVENT_STEP(1, 9, 195, Stage02Event_DoNothing9),
    EVENT_STEP(1, 10, 130, Stage02Event_DoNothing10),
    EVENT_STEP(1, 11, 60, Stage02Event_DoNothing11),
    EVENT_STEP(1, 12, 150, Stage02Event_DoNothing12),
    EVENT_STEP(1, 13, EVENT_UNTIL_TOLD, Stage02Event_GoToArea2AndPlayVoice),
    EVENT_STEP(2, 0, 86, Stage02Event_SpawnPart2Cue0Crowd),
    EVENT_STEP(2, 1, 260, Stage02Event_RemoveSpawnedModels),
    EVENT_STEP(2, 2, 200, Stage02Event_SpawnPart2Cue2Crowd),
    EVENT_STEP(2, 3, 350, Stage02Event_Part2Cue3),
    EVENT_STEP(2, 4, 130, Stage02Event_SpawnPart2Cue4Crowd),
    EVENT_STEP(2, 5, 340, Stage02Event_Part2Cue5),
    EVENT_STEP(2, 6, EVENT_UNTIL_TOLD, Stage02Event_FadeMusicAndPlayVoice),
    EVENT_STEP(2, 7, 60, Stage02Event_SwapModelsAndSpawnBonnes),
    EVENT_STEP(2, 8, 699, Stage02Event_DoNothing13),
    EVENT_STEP(2, 9, 230, Stage02Event_FadeScreenQuad),
    EVENT_STEP(2, 10, 275, Stage02Event_BlinkQuadBriefly),
    EVENT_STEP(2, 11, EVENT_UNTIL_TOLD, Stage02Event_LoadAndPlayVoice),
    EVENT_STEP(2, 12, 407, Stage02Event_StartSpawnSchedule),
    EVENT_STEP(2, 13, 336, Stage02Event_Part2Cue13),
    EVENT_STEP(2, 14, EVENT_UNTIL_TOLD, Stage02Event_SetMapPiecesAndFadeOut),
    EVENT_END,
};

/* 0x800F221C */
OpeningCrowdPlacement g_stage02EventPart2Cue0Crowd[9] = {
    { 2, -500, -1, 1200, 0 }, { 1, -200, -1, 1000, 0 }, { 6, 0, -1, 800, 0 },
    { 7, 200, -1, 900, 0 },   { 0, 500, -1, 1100, 0 },  { 5, -300, -1, 650, 0 },
    { 4, 450, -1, 750, 0 },   { 3, 50, -1, 600, 0 },    { -1, 0, 0, 0, 0 },
};

/* 0x800F2288 */
OpeningCrowdPlacement g_stage02EventPart2Cue2Crowd[13] = {
    { 0, 500, -1, 1100, 384 }, { 7, 120, -1, 1000, 384 }, { 6, -350, -1, 1000, 384 }, { 1, -550, -1, 1100, 384 },
    { 2, 400, -1, 750, 384 },  { 5, 50, -1, 750, 384 },   { 4, -450, -1, 750, 384 },  { 3, 350, -1, 500, 384 },
    { 0, 0, -1, 500, 384 },    { 2, 350, -1, 250, 384 },  { 3, 0, -1, 250, 640 },     { 5, 250, -1, 0, 384 },
    { -1, 0, 0, 0, 0 },
};

/* 0x800F2324 */
OpeningCrowdPlacement g_stage02EventOpeningCrowdPlacements[15] = {
    { 0, 348, -1, 796, 3944 }, { 7, 14, -1, 832, 0 },    { 6, -336, -1, 792, 128 }, { 1, 250, -1, 508, 0 },
    { 2, -64, -1, 390, 0 },    { 5, -294, -1, 534, 0 },  { 4, 314, -1, 70, 0 },     { 3, -306, -1, 68, 0 },
    { 0, 696, -1, -420, 0 },   { 1, -272, -1, -308, 0 }, { 2, 350, -1, -582, 0 },   { 4, -670, -1, -486, 0 },
    { 5, 652, -1, 160, 0 },    { 6, -682, -1, 16, 0 },   { -1, 0, 0, 0, 0 },
};

/* 0x800F23D8 */
ScheduledSpawn *g_eventSpawnSchedule = 0;

/* 0x800F23DC - unused bytes; nothing reads them in either version */
uint8_t g_unusedStage02EventBytes[8] = {
    0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F23F0 */
ScheduledSpawn g_stage02EventPart2Cue2Schedule[8] = {
    { 5, 2, 0, { { 256, -160, 500, 0 } } },     { 30, 2, 0, { { 0, -160, 200, 0 } } },
    { 48, 2, 0, { { 256, -160, 1100, 0 } } },   { 62, 2, 0, { { -400, -160, 1100, 0 } } },
    { 80, 2, 0, { { 256, -160, 800, 0 } } },    { 100, 2, 0, { { 200, -160, 1100, 0 } } },
    { 110, 2, 0, { { -400, -160, 1100, 0 } } }, { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F2450 */
ScheduledSpawn g_stage02EventPart2Cue3Schedule[4] = {
    { 35, 1, 0, { { 0, 0, 0, 0 } } },
    { 100, 1, 0, { { 0, 0, 0, 0 } } },
    { 185, 1, 0, { { 0, 0, 0, 0 } } },
    { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F2480 */
ScheduledSpawn g_stage02EventPart2Cue4Schedule[7] = {
    { 5, 2, 0, { { 256, -220, 500, 0 } } },   { 30, 2, 0, { { 0, -210, 200, 0 } } },
    { 48, 2, 0, { { 256, -230, 1100, 0 } } }, { 62, 2, 0, { { 0, -220, 500, 0 } } },
    { 80, 2, 0, { { 256, -220, 800, 0 } } },  { 110, 2, 0, { { 0, -220, 1100, 0 } } },
    { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F24D4 */
ScheduledSpawn g_stage02EventPart2Cue5Schedule[10] = {
    { 5, 2, 0, { { -32, -440, 1592, 0 } } },   { 38, 2, 0, { { -40, -430, 1592, 0 } } },
    { 42, 2, 0, { { -48, -440, 1592, 0 } } },  { 75, 2, 0, { { 20, -440, 1592, 0 } } },
    { 90, 2, 0, { { 30, -440, 1592, 0 } } },   { 130, 2, 0, { { 30, -440, 1592, 0 } } },
    { 138, 2, 0, { { -40, -430, 1592, 0 } } }, { 152, 2, 0, { { -48, -440, 1592, 0 } } },
    { 165, 2, 0, { { 20, -440, 1592, 0 } } },  { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F254C */
ScheduledSpawn g_stage02EventFadeOutSchedule[9] = {
    { 3, 0, 0, { { -200, -210, 840, 48 } } },   { 4, 0, 0, { { 200, -210, 840, 48 } } },
    { 5, 0, 0, { { -200, -210, 1040, 48 } } },  { 5, 1, 0, { { 0, 0, 0, 0 } } },
    { 20, 0, 0, { { -200, -210, 1040, 48 } } }, { 20, 1, 0, { { 0, 0, 0, 0 } } },
    { 35, 0, 0, { { 0, -210, 1040, 48 } } },    { 35, 1, 0, { { 0, 0, 0, 0 } } },
    { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F25B8 */
ScheduledSpawn g_stage02EventStartSchedule[6] = {
    { 80, 2, 0, { { 40, -432, 1576, 48 } } },   { 145, 2, 0, { { 0, -416, 1568, 48 } } },
    { 218, 2, 0, { { 168, -376, 1600, 48 } } }, { 224, 2, 0, { { 72, -376, 1576, 48 } } },
    { 250, 2, 0, { { 168, -376, 1600, 48 } } }, { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F2600 */
ScheduledSpawn g_stage02EventPart2Cue13Schedule[12] = {
    { 5, 2, 0, { { 136, -392, 1600, 48 } } },    { 96, 2, 0, { { -200, -392, 1600, 48 } } },
    { 150, 2, 0, { { 136, -392, 1600, 48 } } },  { 250, 2, 0, { { -200, -392, 1600, 48 } } },
    { 330, 2, 0, { { -56, -376, 1408, 48 } } },  { 338, 2, 0, { { -240, -376, 1512, 48 } } },
    { 348, 2, 0, { { -16, -376, 1512, 48 } } },  { 360, 2, 0, { { -32, -448, 1472, 48 } } },
    { 380, 2, 0, { { -240, -376, 1512, 48 } } }, { 410, 2, 0, { { -32, -448, 1472, 48 } } },
    { 458, 2, 0, { { -16, -376, 1512, 48 } } },  { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

/* 0x800F2740 */
ScreenRect g_stage02FixedScreenRect[1] = {
    { 896, 256, 32, 128 },
};

/* 0x800F2748 */
ScreenRect g_stage02UnusedScreenRects[2] = {
    { 944, 256, 16, 64 },
    { 934, 384, 26, 64 },
};

/* 0x800F272C */
uint16_t g_stage02FadingQuadCorner0X = 136;

/* 0x800F272E */
int16_t g_stage02FadingQuadCorner0Y = -752;

/* 0x800F2730 */
int16_t g_stage02FadingQuadCorner1X = -576;

/* 0x800F2732 */
int16_t g_stage02FadingQuadCorner2X = 32;

/* 0x800F2734 */
int16_t g_stage02FadingQuadCorner2Y = 2456;

/* 0x800F2736 */
uint16_t g_stage02BlinkingQuadCorner0X = 16;

/* 0x800F2738 */
int16_t g_stage02BlinkingQuadCorner0Y = -776;

/* 0x800F273A */
int16_t g_stage02BlinkingQuadCorner1X = -336;

/* 0x800F273C */
int16_t g_stage02BlinkingQuadCorner2X = 32;

/* 0x800F273E */
int16_t g_stage02BlinkingQuadCorner2Y = 3264;

/* 0x800F2690 */
ScheduledSpawn g_stage02EventMapPiecesSchedule[13] = {
    { 0, 2, 0, { { -240, -376, 1512, 48 } } },  { 12, 2, 0, { { -16, -376, 1512, 48 } } },
    { 35, 2, 0, { { -240, -376, 1512, 48 } } }, { 100, 2, 0, { { -56, -376, 1408, 48 } } },
    { 175, 2, 0, { { -32, -448, 1472, 48 } } }, { 250, 2, 0, { { 120, 16, 712, 0 } } },
    { 298, 2, 0, { { -296, 16, 584, 0 } } },    { 330, 2, 0, { { 488, 16, 584, 0 } } },
    { 338, 2, 0, { { 24, 72, 840, 0 } } },      { 350, 2, 0, { { 488, 16, 584, 0 } } },
    { 362, 2, 0, { { -296, 16, 584, 0 } } },    { 380, 2, 0, { { 24, 72, 840, 0 } } },
    { -1, 0, 0, { { 0, 0, 0, 0 } } },
};

void Stage02Event_FixRandomSeedAndStart(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage02Event_ChangeStageOrReturnToTitle(EventScene *scene);

/* 0x800F23E4 */
EventSceneStepFunc g_stage02EventSteps[] = {
    Stage02Event_FixRandomSeedAndStart,
    RunEventTimelineWithActorCues,
    Stage02Event_ChangeStageOrReturnToTitle,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_stage_02_event_data[] = {
    {"DAT/ST02T.BIN", &g_eventSpawnSchedule, sizeof(g_eventSpawnSchedule)},
    {"DAT/ST02T.BIN", &g_stage02FixedScreenRect, sizeof(g_stage02FixedScreenRect)},
    {0},
};
