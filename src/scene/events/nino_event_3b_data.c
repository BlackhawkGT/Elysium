#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"

void NinoEvent3B_StandPlayerAndChangeArea(EventScene *scene);
void NinoEvent3B_ChangeAreaAndShowPlayer(EventScene *scene);
void NinoEvent3B_ShowPlayer(EventScene *scene);
void NinoEvent3B_ClearCuePhase(EventScene *scene);
void NinoEvent3B_RunRoofEffectsAndChangeArea(EventScene *scene);
void NinoEvent3B_ChangeToArea5(EventScene *scene);
void NinoEvent3B_ChangeToArea3(EventScene *scene);
void NinoEvent3B_ChangeToArea1(EventScene *scene);
void NinoEvent3B_ShowPlayerTalkingAndFadeOut(EventScene *scene);

/* 0x80108800 in DAT/ST1802T.BIN */
EventStep g_ninoEvent3BTimeline[10] = {
    EVENT_STEP(0, 0, 574, NinoEvent3B_StandPlayerAndChangeArea),
    EVENT_STEP(0, 1, 180, NinoEvent3B_ChangeAreaAndShowPlayer),
    EVENT_STEP(0, 2, 45, NinoEvent3B_ShowPlayer),
    EVENT_STEP(0, 3, 60, NinoEvent3B_ClearCuePhase),
    EVENT_STEP(0, 4, 460, NinoEvent3B_RunRoofEffectsAndChangeArea),
    EVENT_STEP(0, 5, 90, NinoEvent3B_ChangeToArea5),
    EVENT_STEP(0, 6, 350, NinoEvent3B_ChangeToArea3),
    EVENT_STEP(0, 7, 130, NinoEvent3B_ChangeToArea1),
    EVENT_STEP(0, 8, 350, NinoEvent3B_ShowPlayerTalkingAndFadeOut),
    EVENT_END,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_scene_events_nino_event_3b_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BTimeline, sizeof(g_ninoEvent3BTimeline)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BTimeline, sizeof(g_ninoEvent3BTimeline)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BTimeline, sizeof(g_ninoEvent3BTimeline)},
    {0},
};
