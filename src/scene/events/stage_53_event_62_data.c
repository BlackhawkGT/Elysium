#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x800EF3CC */
int16_t g_stage53Event62SmokeSpots[3][4] = {
    { -64, -72, 0, 0 },
    { 0, -448, 1344, 0 },
    { -384, -512, 320, 0 },
};

/* 0x800EF3E4 */
int16_t g_stage53Event62BurstSpot1[4] = { -6952, -1152, -760, 0 };

/* 0x800EF3EC */
int16_t g_stage53Event62BurstSpot2[4] = { -6952, -1152, -660, 0 };

void Stage53Event62_StartAndSpawnSmoke(EventScene *scene);
void RunEventTimelineWithActorCues(EventScene *scene);
void Stage53Event62_ChangeStageAndFinish(EventScene *scene);

/* 0x800EF3F4 in DAT/ST5301T.BIN */
EventSceneStepFunc g_stage53Event62Steps[] = {
    Stage53Event62_StartAndSpawnSmoke,
    RunEventTimelineWithActorCues,
    Stage53Event62_ChangeStageAndFinish,
};

/* 0x800EF2BC */
EntitySpawn g_stage53Event62Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x09, 2, 0, 0, { 0, 0, 0, 0 }, 0, 0, 87, 0 },
};

/* 0x800EF2D0 */
EntitySpawn g_stage53Event62Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x72, 2, 0, 0, { 0, 0, 0, 0 }, -56, 0, 149, 0 },
};

/* 0x800EF2E4 */
EntitySpawn g_stage53Event62Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1152, 768, 3072 },
};
