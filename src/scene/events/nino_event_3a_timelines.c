#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x80108404 in DAT/ST1802T.BIN */
EventStep g_ninoEvent3ATimeline[] = {
    EVENT_STEP(0, 0, 444, NinoEvent3A_StepForwardAndChangeArea),
    EVENT_STEP(0, 1, 200, NinoEvent3A_RaisePlayerAndChangeArea),
    EVENT_STEP(0, 2, 190, NinoEvent3A_HidePlayerAndChangeArea),
    EVENT_STEP(0, 3, 115, NinoEvent3A_FireStreaksAndChangeArea),
    EVENT_STEP(0, 4, 250, NinoEvent3A_ShowPlayerTalkingAndFadeOut),
    EVENT_END,
};
