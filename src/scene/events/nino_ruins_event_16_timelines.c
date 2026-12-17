#include "event_timeline.h"
#include "game_functions.h"
#include "nino_ruins_event_16_steps.h"

/* 0x800FA784 in DAT/ST3501T.BIN */
EventStep g_ninoRuinsEvent16Timeline[] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent16_PlayVoiceClip),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent16_PlacePlayer),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent16_StartKlaymoorAnimation26),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoRuinsEvent16_AnimateAndSlideKlaymoor),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_ruins_event_16_timelines[] = {
    {"DAT/ST3501T.BIN", (void *)&g_ninoRuinsEvent16Timeline, sizeof(g_ninoRuinsEvent16Timeline)},
    {"DAT/ST35T.BIN", (void *)&g_ninoRuinsEvent16Timeline, sizeof(g_ninoRuinsEvent16Timeline)},
    {0},
};
