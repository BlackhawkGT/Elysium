#include "calbania_base_front_stage.h"
#include "calbania_event_26_steps.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void CalbaniaEvent26_StartByCardKey(EventScene *scene);
void CalbaniaEvent26_RunSkippableTimeline(EventScene *scene);
void CalbaniaEvent26_EnterBaseOrGameOver(EventScene *scene);

/* 0x80108D74 in DAT/ST1F01T.BIN */
EventSceneStepFunc g_calbaniaEvent26Steps[] = {
    CalbaniaEvent26_StartByCardKey,
    CalbaniaEvent26_RunSkippableTimeline,
    CalbaniaEvent26_EnterBaseOrGameOver,
};

/* 0x80108CD0 */
PositionSpot g_calbaniaEvent26ExplosionSpots[15] = {
    { 8192, -1536, -3584, 1200 }, { 7680, -2048, -4608, 800 }, { 7680, -2560, -4864, 500 },
    { 7680, -2816, -4992, 400 },  { 7680, -3072, -5120, 400 }, { 7680, -3328, -5248, 400 },
    { 8192, -1536, -3840, 1000 }, { 8192, -2048, -4096, 600 }, { 8192, -2560, -4352, 400 },
    { 8192, -2816, -4480, 400 },  { 8192, -3072, -4608, 400 }, { 8192, -3328, -4736, 400 },
    { 8192, -1536, -3584, 1500 }, { 6144, -1536, -6656, 800 }, { 7168, -1536, -2816, 1000 },
};

/* 0x80108D48 */
int16_t g_calbaniaEvent26StageModelSpots[22] = {
    6912,  -1280, -3584, 7040,  -1408, -4864, 7680,  -1152, -2816, 7552,  -896,
    -4352, 7424,  -1408, -3328, 7424,  -1408, -3776, 7680,  -1152, -5248, 0,
};

/* 0x80108C50 */
EntitySpawn g_calbaniaEvent26Entity[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x71, 0, 6, 0, { 0, 0, 0, 0 }, 768, -432, -3624, 1024 },
};
