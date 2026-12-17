#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"

void SulphurBottomEvent64_WalkInAndGreet(EventScene *scene);
void SulphurBottomEvent64_SizeUpPlayer(EventScene *scene);
void SulphurBottomEvent64_UrgeTheRequest(EventScene *scene);
void SulphurBottomEvent64_MakeRequest(EventScene *scene);
void SulphurBottomEvent64_ApologizeForRequest(EventScene *scene);
void SulphurBottomEvent64_AskForHelp(EventScene *scene);
void SulphurBottomEvent64_SendPlayerToPokte(EventScene *scene);
void SulphurBottomEvent64_AskToBringKeyBackAndFade(EventScene *scene);

/* 0x800EDBF0 */
EventStep g_sulphurBottomEvent64Timeline[9] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent64_WalkInAndGreet),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent64_SizeUpPlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SulphurBottomEvent64_UrgeTheRequest),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SulphurBottomEvent64_MakeRequest),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, SulphurBottomEvent64_ApologizeForRequest),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, SulphurBottomEvent64_AskForHelp),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, SulphurBottomEvent64_SendPlayerToPokte),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, SulphurBottomEvent64_AskToBringKeyBackAndFade),
    EVENT_END,
};
