#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x801080B4 in DAT/ST1703T.BIN, DAT/ST1704T.BIN, DAT/ST1706T.BIN and DAT/ST17T.BIN */
EventStep g_ninoEvent39Timeline[7] = {
    EVENT_STEP(0, 0, 150, StartPlayerStandAnimation),
    EVENT_STEP(0, 1, 120, NinoEvent39_ChangeArea),
    EVENT_STEP(0, 2, 190, ResetEventCueStep),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoEvent39_FadeToNextAreaAndPlayVoice),
    EVENT_STEP(0, 4, 345, NinoEvent39_TurnPlayerAndUnlockSkip),
    EVENT_STEP(0, 5, 562, NinoEvent39_PlayerTalksThenLeaves),
    EVENT_END,
};
