#include "entity.h"
#include "entity_spawn.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "state_tables.h"

/* 0x800FEBE0 */
SwirlPoint g_stage03EventCutsceneBattleEffectSpots[4] = {
    { 3552, -864, 2432, -114, 0 },
    { 3216, -64, 2152, -114, 0 },
    { 4592, -56, 1584, -114, 0 },
    { 4240, -848, 2176, -114, 0 },
};

/* 0x800FECF4 */
Stage03BattleEffectPosition g_stage03EventCutsceneBattleEffectPositions[20] = {
    { { 3874, -779, 2414, 192 } },   { { 4344, -768, 2328, 4288 } },  { { 3608, -752, 2464, 8384 } },
    { { 4004, -610, 2020, 12480 } }, { { 4104, -524, 2298, 16576 } }, { { 3768, -500, 2122, 20672 } },
    { { 4456, -500, 2158, 24768 } }, { { 3528, -474, 2243, 28864 } }, { { 3652, -406, 2220, 32960 } },
    { { 4320, -398, 2173, 37056 } }, { { 3416, -384, 2500, 41152 } }, { { 4608, -356, 2170, 45248 } },
    { { 3848, -340, 2314, 49344 } }, { { 4080, -324, 2170, 53440 } }, { { 4168, -176, 2160, 57536 } },
    { { 3784, -172, 1968, 61632 } }, { { 4334, -157, 1954, 192 } },   { { 3560, -156, 2052, 4288 } },
    { { 4664, -152, 1984, 8384 } },  { { 3320, -144, 2312, 12480 } },
};

/* 0x800FED94 */
EntitySpawn g_stage03EventSnowstormOverlay[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 31, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x09, 0, 0, 0, { 255, 15, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FEDA8 */
EntitySpawn g_stage03EventStormLightning[1] = {
    { ENTITY_ACTIVE, 30, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x15, 0, 1, 0, { 0, 1, 0, 0 }, 1300, 400, 3600, 0 },
};
