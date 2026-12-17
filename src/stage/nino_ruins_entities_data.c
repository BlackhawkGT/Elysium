#include "entity.h"
#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x800FBABC */
EntitySpawn g_ninoRuinsBArea3Entity = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, -768, 0, 1792, 0
};

/* 0x800FBAD0 */
EntitySpawn g_ninoRuinsBArea4Crates[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE,
      1,
      SPAWN_MODEL,
      SPAWN_STAGE_TYPE,
      0x25,
      0,
      4,
      0,
      { 0, 0, 0, 0 },
      -2048,
      0,
      -1664,
      0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,
      2,
      SPAWN_MODEL,
      SPAWN_STAGE_TYPE,
      0x25,
      0,
      4,
      0,
      { 0, 0, 0, 0 },
      1984,
      0,
      -1440,
      0 },
};

/* clang-format off */
/* 0x800FBAF8 */
EntitySpawn g_ninoRuinsBArea5Models[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 2048, 0, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN,
      2,
      SPAWN_MODEL,
      SPAWN_STAGE_TYPE,
      0x01,
      0,
      1,
      0,
      { 0, 0, 0, 0 },
      1600,
      -512,
      1024,
      1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN,
      3,
      SPAWN_MODEL,
      SPAWN_STAGE_TYPE,
      0x01,
      0,
      2,
      0,
      { 0, 0, 0, 0 },
      1600,
      -512,
      1024,
      1024 },
};
/* clang-format on */

/* 0x800FE7F0 */
EntitySpawn g_ninoRuinsDArea2Entity = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, 768, 0, 1024, 0
};

/* clang-format off */
/* 0x800FE804 */
EntitySpawn g_ninoRuinsDArea7Crates[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, 768, 0, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, -304, 0, 512, 0 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ruins_entities_data[] = {
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsBArea3Entity, sizeof(g_ninoRuinsBArea3Entity)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsBArea4Crates, sizeof(g_ninoRuinsBArea4Crates)},
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsBArea5Models, sizeof(g_ninoRuinsBArea5Models)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsDArea2Entity, sizeof(g_ninoRuinsDArea2Entity)},
    {"DAT/ST38T.BIN", (void *)&g_ninoRuinsDArea7Crates, sizeof(g_ninoRuinsDArea7Crates)},
    {0},
};
