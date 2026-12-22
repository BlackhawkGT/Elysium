#include "entity_spawn.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

/* 0x80106134 */
EntitySpawn g_ninoDefenseGun1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 0, 0 }, -2048, -2176, 1536, 1024 },
};

/* clang-format off */
/* 0x80106148 */
EntitySpawn g_ninoDefenseGun2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 32, 73, 1, 0 }, -2048, -2176, -1536, 1024 },
};
/* clang-format on */

void NinoEvent34_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent34_ChangeStageAndFinish(EventScene *scene);

/* 0x80106324 */
EventSceneStepFunc g_ninoEvent34Steps[] = {
    NinoEvent34_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent34_ChangeStageAndFinish,
};

/* 0x8010615C */
EntitySpawn g_ninoEvent34Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x62, 0, 1, 0, { 0, 0, 0, 0 }, 2048, -2048, 512, 1024 },
};

/* 0x80106170 */
EntitySpawn g_ninoEvent34Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, 0x0A, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 1632, -2048, 192, 1024 },
};

/* 0x80106184 */
EntitySpawn g_ninoEvent34Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, 0x0A, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 1632, -2048, 832, 1024 },
};

/* 0x80106198 */
EntitySpawn g_ninoEvent34Slot5Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x49, 1, 0, 0, { 0, 0, 0, 0 }, -1920, -3328, -1792, 2432 },
};

/* 0x801061AC */
EntitySpawn g_ninoEvent34Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x08, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, 1472, -2360, 80, 1024 },
};
