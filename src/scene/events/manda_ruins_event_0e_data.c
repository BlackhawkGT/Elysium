#include "entity_spawn.h"
#include "manda_ruins_0e_setup.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x801070C0 */
MandaRuinsEvent0ESpawns g_mandaRuinsEvent0ESpawns = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2B, 2, 0, 0, { 0, 0, 0, 0 }, 1536, -480, 1024, 512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, 0x0A, 0x40, 1, 0, 0, { 0, 0, 0, 0 }, 1536, -736, 1024, 512 },
};

/* clang-format off */
/* 0x801070E8 */
EntitySpawn g_mandaRuinsEvent0EStageEntities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x40, 0, 0, 0, { 1, MESSAGE_MANDA_RUINS_C_GOT_ITEM, 208, 3 }, 512, -192, 0, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x801070FC */
EntitySpawn g_mandaRuinsEvent0EMessageTrigger[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_MANDA_RUINS_C_FIRST_KEY_FOUND, 0, 4, 0 }, 0, 0, 0, 0x59E },
};
/* clang-format on */

void MandaRuinsEvent0E_StartAndPlacePlayer(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void MandaRuinsEvent0E_LoadSceneDataAndFinish(EventScene *scene);

/* 0x80107174 */
EventSceneStepFunc g_mandaRuinsEvent0ESteps[] = {
    MandaRuinsEvent0E_StartAndPlacePlayer,
    RunEventTimelineDimOnSkip,
    MandaRuinsEvent0E_LoadSceneDataAndFinish,
};
