#include "entity_spawn.h"
#include "game_globals.h"
#include "player.h"
#include "stage_tables.h"

/* 0x80100C28 */
EntitySpawn g_enemyRespawnerList0[5] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 255, 128, 239 }, -512, -1, -4224, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 2, 0, 243 }, 1024, -1, -3328, 1024 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 1, 0, 1 }, 512, -1, 0, 3072 },
    /* 3 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 252, 0, 10 }, -896, -1, 2816, 0 },
    /* 4 */ { LIST_END },
};

/* 0x80100C8C */
EntitySpawn g_enemyRespawnerList1[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 249, 128, 4 }, -1792, -1, 256, 2048 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 244, 0, 4 }, -2560, -1, 0, 2048 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 247, 128, 10 }, -2560, -1, 3072, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100CDC */
EntitySpawn g_enemyRespawnerList2[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 242, 128, 8 }, -3328, -1, 2816, 0 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 241, 128, 6 }, -3840, -1, 1408, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 128, 235, 0, 255 }, -5888, -1, -256, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100D2C */
EntitySpawn g_enemyRespawnerList3[3] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 236, 128, 1 }, -5632, -1, 384, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 240, 0, 2 }, -3840, -1, 512, 1024 },
    /* 2 */ { LIST_END },
};

/* 0x80100D68 */
EntitySpawn g_enemyRespawnerList4[4] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 249, 128, 0 }, -1792, -1, 0, 1024 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 253, 0, 9 }, -768, -1, 2560, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 2, 0, 1 }, 256, -1, 256, 3072 },
    /* 3 */ { LIST_END },
};

/* 0x80100DB8 */
EntitySpawn g_enemyRespawnerList5[7] = {
    /* 0 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 128, 1, 0, 251 }, 256, -1, -1280, 3072 },
    /* 1 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 254, 0, 247 }, -512, -1, -2048, 0 },
    /* 2 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 9, 0, 245 }, 2304, -1, -3072, 2048 },
    /* 3 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 13, 0, 246 }, 3328, -1, -3072, 2048 },
    /* 4 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 4, 0, 242 }, 1280, -1, -3584, 1024 },
    /* 5 */ { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 128, 0, { 0, 6, 0, 241 }, 1792, -1, -3584, 1024 },
    /* 6 */ { LIST_END },
};

/* 0x80100E44 */
EntitySpawn *g_enemyRespawnerLists[6] = {
    g_enemyRespawnerList0, g_enemyRespawnerList1, g_enemyRespawnerList2,
    g_enemyRespawnerList3, g_enemyRespawnerList4, g_enemyRespawnerList5,
};
