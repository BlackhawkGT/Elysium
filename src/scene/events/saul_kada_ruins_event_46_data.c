#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* clang-format off */
/* 0x80107D00 */
EntitySpawn g_saulKadaRuinsEvent46MotherZoneKey[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x40, 0, 0, 0, { 1, MESSAGE_SAUL_KADA_RUINS_C_GOT_ITEM, 86, 0 }, 662, -160, -670, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x80107D64 */
EntitySpawn g_saulKadaRuinsEvent46MessageTrigger[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x1B, 0, 14, 0, { MESSAGE_SAUL_KADA_RUINS_C_GET_KEY_BACK, 0, 13, 0 }, 450, -1, -1, 0x599 },
};
/* clang-format on */

void SaulKadaRuinsEvent46_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineDimOnSkip(EventScene *scene);
void SaulKadaRuinsEvent46_SpawnKeyAndFinish(EventScene *scene);

/* 0x80107E6C */
EventSceneStepFunc g_saulKadaRuinsEvent46Steps[] = {
    SaulKadaRuinsEvent46_StartAndPlayVoice,
    RunEventTimelineDimOnSkip,
    SaulKadaRuinsEvent46_SpawnKeyAndFinish,
};
