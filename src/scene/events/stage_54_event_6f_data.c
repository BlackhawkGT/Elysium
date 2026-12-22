#include "event_scene_render.h"
#include "game_globals.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F6554 */
EventSprite g_eventSprites[15] = {
    { 0, 0, 4, 32, 32, 23, 3, 0 },     { 0, 0, 28, 32, 32, 23, 3, 0 },  { 0, 0, 52, 32, 32, 23, 3, 0 },
    { 0, 0, 76, 32, 32, 23, 3, 0 },    { 0, 0, 100, 32, 32, 23, 3, 0 }, { 0, 0, 124, 32, 32, 23, 3, 0 },
    { 0, 0, 148, 32, 32, 23, 3, 0 },   { 0, 0, 172, 32, 32, 23, 3, 0 }, { 0, 0, 196, 32, 32, 23, 3, 0 },
    { 0, 0, 220, 32, 32, 23, 3, 0 },   { 0, 0, 240, 32, 32, 15, 3, 0 }, { 60, 104, 0, 112, 40, 200, 3, 0 },
    { 56, 168, 0, 64, 40, 208, 3, 0 }, { 48, 32, 0, 0, 16, 224, 3, 0 }, { 80, 56, 0, 16, 16, 160, 3, 0 },
};

/* 0x800F65EA */
uint16_t g_eventSpritesPadding = 0;

void Stage54Event6F_LoadVoiceAndStart(EventScene *scene);
void Stage54Event6F_RunSkippableTimeline(EventScene *scene);
void Stage54Event6F_FadeOutAndFinish(EventScene *scene);

/* 0x800F65EC in DAT/ST54T.BIN */
EventSceneStepFunc g_stage54Event6FSteps[] = {
    Stage54Event6F_LoadVoiceAndStart,
    Stage54Event6F_RunSkippableTimeline,
    Stage54Event6F_FadeOutAndFinish,
};

/* 0x800F6130 */
EntitySpawn g_stage54Event6FSpawn1[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x85, 0, 0, 0, { 0, 0, 0, 0 }, -72, -872, -152, 2048 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 0, 0, 0, 0 }, 688, -640, -656, 1024 },
};

/* 0x800F6158 */
EntitySpawn g_stage54Event6FSpawn2[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, 0x08, 0x19, 0, 1, 0, { 107, 0, 188, 2 }, 0, 0, 0, 0 },
};

/* 0x800F616C */
EntitySpawn g_stage54Event6FSpawn3[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x85, 0, 0, 0, { 1, 0, 0, 0 }, -512, 87, 10064, 1024 },
};

/* 0x800F6180 */
EntitySpawn g_stage54Event6FSpawn4[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x72, 0, 0, 0, { 0, 0, 0, 0 }, 594, 0, -448, 2048 },
};

/* 0x800F6194 */
EntitySpawn g_stage54Event6FSpawn5[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x02, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 512, -6, -456, 2048 },
};

/* 0x800F61A8 */
EntitySpawn g_stage54Event6FSpawn6[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x02, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 434, 2, -432, 2048 },
};

/* 0x800F61BC */
EntitySpawn g_stage54Event6FSpawn7[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 1, 0, 0, 0 }, 848, -40, -560, 1024 },
};

/* 0x800F61D0 */
EntitySpawn g_stage54Event6FSpawn8[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_MODEL, 0x0A, 0x51, 0, 0, 0, { 0, 0, 0, 0 }, 672, -112, -560, 1024 },
};

/* 0x800F61E4 */
EntitySpawn g_stage54Event6FSpawn9[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x09, 0, 0, 0, { 0, 0, 0, 0 }, -57, 0, -575, 0 },
};

/* 0x800F61F8 */
EntitySpawn g_stage54Event6FSpawn10[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x02, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 42, 0, -575, 0 },
};

/* 0x800F620C */
EntitySpawn g_stage54Event6FSpawn11[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x02, 0x63, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -720, 2048 },
};

/* 0x800F6220 */
EntitySpawn g_stage54Event6FSpawn12[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x02, 0x0B, 0, 0, 0, { 2, 0, 0, 0 }, 240, 32, -880, 1024 },
};

/* 0x800F6234 */
EntitySpawn g_stage54Event6FSpawn13[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x02, 0x84, 0, 0, 0, { 0, 1, 0, 0 }, 1680, -1024, 0, 0 },
};

/* 0x800F6248 */
EntitySpawn g_stage54Event6FSpawn14[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x02, 0x84, 0, 0, 0, { 3, 0, 0, 0 }, 1680, -840, 0, 0 },
};
