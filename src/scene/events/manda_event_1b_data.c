#include "scene_event_steps.h"
#include "state_tables.h"

void MandaEvent1B_StartAndPlayVoice(EventScene *scene);
void MandaEvent1B_RunTimelineAndAnimatePlayerFace(EventScene *scene);
void MandaEvent1B_ChangeAreaAndSetMapPieces(EventScene *scene);

/* 0x800FC2AC in DAT/ST2502T.BIN */
EventSceneStepFunc g_mandaEvent1BSteps[] = {
    MandaEvent1B_StartAndPlayVoice,
    MandaEvent1B_RunTimelineAndAnimatePlayerFace,
    MandaEvent1B_ChangeAreaAndSetMapPieces,
};
