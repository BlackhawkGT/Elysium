#include "event_timeline.h"
#include "game_functions.h"
#include "scene_functions.h"

/* 0x800FAA94 in DAT/ST3501T.BIN */
EventStep g_ninoRuinsEvent19Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent19_StartVoice),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent19_ClearActorsAndPlacePlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent19_AnimateKlaymoorAndStepBack),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoRuinsEvent19_RevealBola),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, NinoRuinsEvent19_FadeOutKlaymoorAndRunForward),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_19_timelines[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent19Timeline, sizeof(g_ninoRuinsEvent19Timeline)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent19Timeline, sizeof(g_ninoRuinsEvent19Timeline)},
    {0},
};
