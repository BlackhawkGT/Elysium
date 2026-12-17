#include "event_timeline.h"
#include "game_functions.h"
#include "nino_sulphur_scene_steps.h"

/* 0x800EDDC4 */
EventStep g_sulphurBottomEvent65Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent65_WalkInAndHearKeyPraise),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent65_TalkAboutNextKey),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SulphurBottomEvent65_TalkAboutNinoIsland),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SulphurBottomEvent65_TalkAboutNinoDefensesAndFade), EVENT_END
};
