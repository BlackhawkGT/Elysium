#include "scene_event_steps.h"
#include "state_tables.h"

void MandaEvent1C_LoadVoiceAndStart(EventScene *scene);
void MandaEvent1B_RunTimelineAndAnimatePlayerFace(EventScene *scene);
void MandaEvent1C_ChangeAreaAndResetMapPieces(EventScene *scene);

/* 0x800FC6A0 in DAT/ST2502T.BIN */
EventSceneStepFunc g_mandaEvent1CSteps[] = {
    MandaEvent1C_LoadVoiceAndStart,
    MandaEvent1B_RunTimelineAndAnimatePlayerFace,
    MandaEvent1C_ChangeAreaAndResetMapPieces,
};
