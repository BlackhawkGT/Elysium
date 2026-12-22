#include "encounter_geometry.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void SaulKadaRuinsEvent43_LoadVoiceAndStart(EventScene *scene);
void SaulKadaRuinsEvent43_RunSkippableTimeline(EventScene *scene);
void SaulKadaRuinsEvent43_LoadDataAndFinish(EventScene *scene);

/* 0x80107844 */
EventSceneStepFunc g_saulKadaRuinsEvent43Steps[] = {
    SaulKadaRuinsEvent43_LoadVoiceAndStart,
    SaulKadaRuinsEvent43_RunSkippableTimeline,
    SaulKadaRuinsEvent43_LoadDataAndFinish,
};

/* 0x80107644 */
EntitySpawn g_saulKadaRuinsEvent43HoverGustaff[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x51, 1, 1, 0, { 0, 0, 0, 0 }, 1024, -128, 512, 1024 },
};

/* 0x80107658 */
EntitySpawn g_saulKadaRuinsEvent43Slot1Servbot[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x0B, 2, 1, 0, { 0, 0, 0, 0 }, -256, 16, -256, 2560 },
};

/* 0x8010766C */
EntitySpawn g_saulKadaRuinsEvent43Slot2Servbot[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x0B, 2, 1, 0, { 1, 0, 0, 0 }, -288, 16, 1408, 3584 },
};
