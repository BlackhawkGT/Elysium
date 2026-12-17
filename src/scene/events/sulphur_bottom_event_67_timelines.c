#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800EE01C */
EventStep g_sulphurBottomEvent67Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent67_WalkInAndHearThreeKeysDown),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent67_TalkAboutLastKey),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SulphurBottomEvent67_TalkAboutAttackersManpower),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SulphurBottomEvent67_ProtectCityFirstAndFade), EVENT_END
};
