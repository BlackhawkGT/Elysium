#include "defense_platform_ab_loading.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent35_StartAndPlayVoice(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent35_ChangeAreaAndFinish(EventScene *scene);

/* 0x80105600 */
EventSceneStepFunc g_ninoEvent35Steps[] = {
    NinoEvent35_StartAndPlayVoice,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent35_ChangeAreaAndFinish,
};

/* clang-format off */
/* 0x80105400 */
EntitySpawn g_ninoEvent35Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 96, 27, 0, 0 }, 2048, -2112, -2560, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80105414 */
EntitySpawn g_ninoEvent35Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 96, 27, 1, 0 }, 2048, -2112, 0, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80105428 */
EntitySpawn g_ninoEvent35Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x33, 0, 0, 0, { 96, 27, 2, 0 }, 2048, -2112, 2560, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x8010543C */
EntitySpawn g_ninoEvent35Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x62, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1792, -2560, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x80105450 */
EntitySpawn g_ninoEvent35Slot4Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_MODEL, 0x0A, 0x1B, 1, 0, 0, { 0, 0, 0, 0 }, -1280, -3456, -3584, 2048 },
};
/* clang-format on */
