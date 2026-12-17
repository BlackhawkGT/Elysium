#include "entity_spawn.h"
#include "message_ids.h"
#include "player.h"
#include "state_tables.h"

/* clang-format off */
/* 0x800EEF38 */
EntitySpawn g_yosyonkeGalleryArea1Story16To20Entities[7] = {
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 3, 0, 12, 0 }, -448, -344, 768, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 6, 0, 12, 0 }, -416, -360, 768, 0 },
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 0, 0, 12, 0 }, -384, -344, 768, 0 },
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 1, 0, 12, 0 }, 384, -344, 768, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 7, 0, 12, 0 }, 416, -360, 768, 0 },
    { ENTITY_ACTIVE, 8, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x1F, 0, 0, 0, { 4, 0, 12, 0 }, 448, -344, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x19, 0, 0, 0, { MESSAGE_YOSYONKE_GALLERY_ENTER_RUINS_ASK, 1, 0, MESSAGE_DOOR_LOCKED }, 0, -32, 768, 0 },
};
/* clang-format on */
