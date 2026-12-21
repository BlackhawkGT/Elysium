#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800FC150 in DAT/ST2502T.BIN */
EventStep g_mandaEvent1BTimeline[] = { EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, MandaEvent1B_OpenOnTronAndSwitchArea),
                                       EVENT_STEP(0, 1, 112, MandaEvent1B_PlayerRunsIn),
                                       EVENT_STEP(0, 2, 40, MandaEvent1B_PlacePlayerAndWalkIn),
                                       EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, MandaEvent1B_PlacePlayerAndSwitchArea),
                                       EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, MandaEvent1B_HidePlayerForTronShot),
                                       EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, MandaEvent1B_TronThenPlayerSpeak),
                                       EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, MandaEvent1B_HidePlayerForSecondTronShot),
                                       EVENT_STEP(0, 7, 380, MandaEvent1B_PlayerThenTronSpeak),
                                       EVENT_STEP(0, 8, EVENT_UNTIL_TOLD, MandaEvent1B_PlayerAndTronTalk),
                                       EVENT_STEP(0, 9, EVENT_UNTIL_TOLD, MandaEvent1B_HidePlayerForThirdTronShot),
                                       EVENT_STEP(0, 10, 170, MandaEvent1B_ShowJagdKrabbeAndPlayerReplies),
                                       EVENT_STEP(0, 11, 300, MandaEvent1B_ListenThenPlayerSpeaks),
                                       EVENT_STEP(0, 12, 355, MandaEvent1B_HidePlayerWhileTronSpeaks),
                                       EVENT_STEP(0, 13, EVENT_UNTIL_TOLD, MandaEvent1B_PlayerAnswersAndSwitchArea),
                                       EVENT_STEP(0, 14, EVENT_UNTIL_TOLD, MandaEvent1B_HidePlayerAndDim),
                                       EVENT_END };
