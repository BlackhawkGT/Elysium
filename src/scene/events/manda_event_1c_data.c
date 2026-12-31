#include "entity_spawn.h"
#include "game_functions.h"
#include "player.h"
#include "scene_data.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800FC2B8 */
EntitySpawn g_mandaEvent1CJagdKrabbe[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x11, 2, 0, 0, { 0, 0, 0, 0 }, 0, -224, 0, 0 },
};

void MandaEvent1C_LoadVoiceAndStart(EventScene *scene);
void MandaEvent1B_RunTimelineAndAnimatePlayerFace(EventScene *scene);
void MandaEvent1C_ChangeAreaAndResetMapPieces(EventScene *scene);

/* 0x800FC6A0 in DAT/ST2502T.BIN */
EventSceneStepFunc g_mandaEvent1CSteps[] = {
    MandaEvent1C_LoadVoiceAndStart,
    MandaEvent1B_RunTimelineAndAnimatePlayerFace,
    MandaEvent1C_ChangeAreaAndResetMapPieces,
};
