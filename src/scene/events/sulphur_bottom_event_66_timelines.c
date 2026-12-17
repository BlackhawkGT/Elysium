#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800EDEF0 */
EventStep g_sulphurBottomEvent66Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomEvent66_WalkInAndPraiseSecondKey),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomEvent66_AskAboutGuildmaster),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, SulphurBottomEvent66_DescribeKimotoma),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SulphurBottomEvent66_ReportRuinsAndFadeOut), EVENT_END
};
