#include "entity_spawn.h"
#include "event_timeline.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "player.h"
#include "scene_event_steps.h"
#include "state_tables.h"

void NinoEvent3B_StandPlayerAndChangeArea(EventScene *scene);
void NinoEvent3B_ChangeAreaAndShowPlayer(EventScene *scene);
void NinoEvent3B_ShowPlayer(EventScene *scene);
void NinoEvent3B_ClearCuePhase(EventScene *scene);
void NinoEvent3B_RunRoofEffectsAndChangeArea(EventScene *scene);
void NinoEvent3B_ChangeToArea5(EventScene *scene);
void NinoEvent3B_ChangeToArea3(EventScene *scene);
void NinoEvent3B_ChangeToArea1(EventScene *scene);
void NinoEvent3B_ShowPlayerTalkingAndFadeOut(EventScene *scene);

/* 0x80108800 in DAT/ST1802T.BIN */
EventStep g_ninoEvent3BTimeline[10] = {
    EVENT_STEP(0, 0, 574, NinoEvent3B_StandPlayerAndChangeArea),
    EVENT_STEP(0, 1, 180, NinoEvent3B_ChangeAreaAndShowPlayer),
    EVENT_STEP(0, 2, 45, NinoEvent3B_ShowPlayer),
    EVENT_STEP(0, 3, 60, NinoEvent3B_ClearCuePhase),
    EVENT_STEP(0, 4, 460, NinoEvent3B_RunRoofEffectsAndChangeArea),
    EVENT_STEP(0, 5, 90, NinoEvent3B_ChangeToArea5),
    EVENT_STEP(0, 6, 350, NinoEvent3B_ChangeToArea3),
    EVENT_STEP(0, 7, 130, NinoEvent3B_ChangeToArea1),
    EVENT_STEP(0, 8, 350, NinoEvent3B_ShowPlayerTalkingAndFadeOut),
    EVENT_END,
};

void NinoEvent3B_LoadAreaAndStart(EventScene *scene);
void RunEventTimelineAndAnimatePlayerFace(EventScene *scene);
void NinoEvent3B_ChangeAreaAndFinish(EventScene *scene);

/* 0x80108850 in DAT/ST1802T.BIN */
EventSceneStepFunc g_ninoEvent3BSteps[] = {
    NinoEvent3B_LoadAreaAndStart,
    RunEventTimelineAndAnimatePlayerFace,
    NinoEvent3B_ChangeAreaAndFinish,
};

/* 0x80108470 */
EntitySpawn g_ninoEvent3BSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x69, 0, 1, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};

/* 0x80108484 */
EntitySpawn g_ninoEvent3BSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x54, 0, 1, 0, { 0, 0, 0, 0 }, 2048, -2560, 2048, 2048 },
};

/* 0x80108498 */
EntitySpawn g_ninoEvent3BSpawn3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x5E, 1, 4, 0, { 0, 0, 0, 0 }, -128, -3424, 0, 3072 },
};

/* 0x801084AC */
EntitySpawn g_ninoEvent3BSpawn4[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x54, 0, 4, 0, { 0, 0, 0, 0 }, 4096, -1536, 4096, 1024 },
};

/* 0x801084C0 */
EntitySpawn g_ninoEvent3BSpawn5[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x69, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 64, 0 },
};

/* 0x801084D4 */
EntitySpawn g_ninoEvent3BSpawn6[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 3, 3, 0, { 0, 0, 0, 0 }, 0, -32, 128, 0 },
};

/* 0x801084E8 */
EntitySpawn g_ninoEvent3BSpawn7[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -192, -1, 192, 0 },
};

/* 0x801084FC */
EntitySpawn g_ninoEvent3BSpawn8[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 1, 0, 0, 0 }, 160, -1, 208, 0 },
};

/* 0x80108510 */
EntitySpawn g_ninoEvent3BSpawn9[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 3, 1, 0, { 0, 0, 0, 0 }, 240, -1, -64, 1024 },
};

/* 0x80108524 */
EntitySpawn g_ninoEvent3BSpawn10[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x02, 0x2D, 3, 2, 0, { 0, 0, 0, 0 }, 320, -1, -32, 1024 },
};

/* 0x80108538 */
EntitySpawn g_ninoEvent3BSpawn11[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x54, 0, 2, 0, { 0, 0, 0, 0 }, 4096, -1536, 4096, 1024 },
};

/* 0x8010854C */
EntitySpawn g_ninoEvent3BSpawn12[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x5E, 1, 5, 0, { 0, 0, 0, 0 }, -128, -3424, 0, 3072 },
};

/* 0x80108560 */
EntitySpawn g_ninoEvent3BSpawn13[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x54, 0, 3, 0, { 0, 0, 0, 0 }, 9728, -4608, 3584, 128 },
};
