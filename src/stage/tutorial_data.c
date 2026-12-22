#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "message_triggers_near_player.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "sulphur_bottom_stage.h"
#include "treasure_chest_contents.h"

void UpdateTownsperson(Actor *self);
void UpdateJumpingHorokko(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateCrate(Model *self);
void RunDoorScene6(EventScene *scene);

/* 0x800EF31C */
ActorFunc g_tutorialTownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EF320 */
ActorFunc g_tutorialJumpingHorokkoSubtypes[] = {
    UpdateJumpingHorokko,
};

/* 0x800EF324 */
ActorFunc g_tutorialTreasureChestSubtypes[] = {
    UpdateTreasureChest_Tutorial,
};

/* 0x800EF3A8 */
ModelFunc g_tutorialCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800EFBD0 */
EventSceneStepFunc g_tutorialEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void WatchLinkedEntityCollision(SmallEntity *watcher);
void UpdateTutorialArea0(StageEventState *state);
void Tutorial_UnlockDoors0To2(StageEventState *state);
void UpdateTutorialArea2(StageEventState *state);
void Tutorial_UnlockDoors0To2_2(StageEventState *state);
void UpdateTutorialArea4(StageEventState *state);
void Tutorial_UnlockDoors0To2_3(StageEventState *state);
void UpdateTutorialArea6(StageEventState *state);

/* 0x800EF4EC */
SmallEntityFunc g_tutorialSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateTutorialHints, 0, 0, 0, 0, 0, 0, 0, 0, 0, WatchLinkedEntityCollision,
};

/* 0x800EFEF0 */
StageAreaUpdate g_tutorialAreaUpdates[] = {
    UpdateTutorialArea0, Tutorial_UnlockDoors0To2,   UpdateTutorialArea2, Tutorial_UnlockDoors0To2_2,
    UpdateTutorialArea4, Tutorial_UnlockDoors0To2_3, UpdateTutorialArea6,
};

/* 0x800EF328 */
ActorFunc *g_tutorialActorTypes[32] = {
    /* 0x00 */ g_tutorialTownspersonSubtypes,
    0,
    0,
    0,
    0,
    g_tutorialJumpingHorokkoSubtypes,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    g_tutorialTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800EF3AC */
ModelFunc *g_tutorialModelTypes[48] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x10 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x18 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x20 */ 0,
    0,
    0,
    0,
    0,
    g_tutorialCrateSubtypes,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* clang-format off */
/* 0x800EF7D8 */
GroupSpawn g_tutorialSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 128, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 255, 255 }, 768, 0, -64, 1040, STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_1_DEFEATED }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 128, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 255, 255 }, 768, 0, 64, 1024, STAGE_FLAG_TUTORIAL_AREA2_HOROKKO_2_DEFEATED }, /* jumping Horokko */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF820 */
GroupSpawn g_tutorialSpawnGroup1[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x25, 0, 3, 0, { 0, 0, 0, 0 }, 2656, 0, 1280, 0, 0 }, /* Crate */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x25, 0, 3, 0, { 0, 0, 0, 0 }, 2464, 0, 1280, 0, 0 }, /* Crate */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF868 */
GroupSpawn g_tutorialSpawnGroup2[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x25, 0, 3, 0, { 0, 0, 0, 0 }, 2656, 0, 768, 0, 0 }, /* Crate */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x25, 0, 3, 0, { 0, 0, 0, 0 }, 2464, 0, 768, 0, 0 }, /* Crate */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF8B0 */
GroupSpawn g_tutorialSpawnGroup3[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 131, 6 }, 0, 0, 0, 3072, STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_1_DEFEATED }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 131, 6 }, 768, 0, 768, 3072, STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_2_DEFEATED }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 131, 6 }, -768, 0, 896, 3072, STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_3_DEFEATED }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 131, 6 }, -768, 0, -768, 3072, STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_4_DEFEATED }, /* jumping Horokko */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 6, 1, { 0, 0, 131, 6 }, 768, 0, -768, 3072, STAGE_FLAG_TUTORIAL_AREA6_HOROKKO_5_DEFEATED }, /* jumping Horokko */
    { LIST_END },
};
/* clang-format on */

/* 0x800EF940 */
GroupSpawn *g_tutorialSpawnGroups[4] = { g_tutorialSpawnGroup0, g_tutorialSpawnGroup1, g_tutorialSpawnGroup2,
                                         g_tutorialSpawnGroup3 };

/* 0x800EF9BC */
AreaDoor g_tutorialArea0Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 1, { 0, 0, -960, 0 }, { -3072, 0, 1472, 0 } },
    { 0x02, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 6, { 1472, 0, 512, 3072 }, { -2496, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800EFA04 */
AreaDoor g_tutorialArea1Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 0, { -3072, 0, 1472, 2048 }, { 0, 0, -960, 2048 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 2, { 2496, 0, -2048, 3072 }, { -960, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800EFA4C */
AreaDoor g_tutorialArea2Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 1, { -960, 0, 0, 1024 }, { 2496, 0, -2048, 1024 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 3, { 960, 0, 0, 3072 }, { -1984, 0, -2048, 3072 } },
    { LIST_END },
};

/* 0x800EFA94 */
AreaDoor g_tutorialArea3Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 2, { -1984, 0, -2048, 1024 }, { 960, 0, 0, 1024 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 4, { 2560, 0, 1472, 2048 }, { 512, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x800EFADC */
AreaDoor g_tutorialArea4Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 3, { 512, 0, -960, 0 }, { 2560, 0, 1472, 0 } },
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 5, { -960, 0, 512, 1024 }, { 1472, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800EFB24 */
AreaDoor g_tutorialArea5Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 4, { 1472, 0, 0, 3072 }, { -960, 0, 512, 3072 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 6, { -1472, 0, 0, 1024 }, { 2496, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800EFB6C */
AreaDoor g_tutorialArea6Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 5, { 2496, 0, 0, 3072 }, { -1472, 0, 0, 3072 } },
    { 0x02, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x4A, 0, { -2496, 0, 0, 1024 }, { 1472, 0, 512, 1024 } },
    { LIST_END },
};

/* 0x800EFBB4 */
AreaDoor *g_tutorialAreaDoors[7] = { g_tutorialArea0Doors, g_tutorialArea1Doors, g_tutorialArea2Doors,
                                     g_tutorialArea3Doors, g_tutorialArea4Doors, g_tutorialArea5Doors,
                                     g_tutorialArea6Doors };

extern EntitySpawn g_tutorialArea0Entities[];
extern EntitySpawn g_tutorialArea1Entities[];
extern EntitySpawn g_tutorialArea2Entities[];
extern EntitySpawn g_tutorialArea3Entities[];
extern EntitySpawn g_tutorialArea4Entities[];
extern EntitySpawn g_tutorialArea5Entities[];
extern EntitySpawn g_tutorialArea6Entities[];

/* 0x800EF950 */
SpawnTrigger g_tutorialArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x800EF958 */
SpawnTrigger g_tutorialArea2SpawnTriggers[3] = {
    { 0, 0, 0, 0,                    -2, -1, 1, 2 },
    { 1, 0, 0, SPAWN_TRIGGER_MIRROR,  1, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF970 */
SpawnTrigger g_tutorialArea3SpawnTriggers[3] = {
    { 0, 0, 1, 0, -4, -4, 1, 2 },
    { 1, 0, 2, 0,  4,  2, 2, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF988 */
SpawnTrigger g_tutorialArea6SpawnTriggers[3] = {
    { 0, 0, 3, 0,  4, -1, 1, 2 },
    { 0, 0, 3, 0, -5, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EF7BC */
EntitySpawn *g_tutorialAreaEntities[7] = {
    g_tutorialArea0Entities, g_tutorialArea1Entities, g_tutorialArea2Entities, g_tutorialArea3Entities,
    g_tutorialArea4Entities, g_tutorialArea5Entities, g_tutorialArea6Entities,
};

/* 0x800EF9A0 */
SpawnTrigger *g_tutorialSpawnTriggers[7] = {
    g_tutorialArea0SpawnTriggers, g_tutorialArea0SpawnTriggers, g_tutorialArea2SpawnTriggers,
    g_tutorialArea3SpawnTriggers, g_tutorialArea0SpawnTriggers, g_tutorialArea0SpawnTriggers,
    g_tutorialArea6SpawnTriggers,
};

extern TreasureChestContents g_tutorialTreasureChestContents[];

/* 0x800F05EC */
const TreasureChestContents *g_stage4ATreasureChestContents[1] = {
    g_tutorialTreasureChestContents,
};

/* 0x800EF46C */
SceneObjectFunc g_tutorialObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF4AC */
UnitFunc g_tutorialUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF540 */
BackgroundLayerSettings **g_tutorialBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EF55C */
uint32_t *g_tutorialBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* A hint's last field is the game flag that removes it. */
/* 0x800EF578 */
EntitySpawn g_tutorialArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -256, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_MOVE_HINT, 0, 127, 0 }, 0, 0, 0, 0x691 },
    { LIST_END },
};

/* clang-format off */
/* 0x800EF5B4 */
EntitySpawn g_tutorialArea1Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3072, -1, 1024, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 6, 0, { MESSAGE_TUTORIAL_LOOK_AROUND_HINT, 0, 127, 0 }, 0, -1, -1280, 0x690 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 3, 0, { MESSAGE_TUTORIAL_JUMP_HINT, 0, 127, 0 }, -2304, -1, 0, 0x685 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF604 */
EntitySpawn g_tutorialArea2Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_BUSTER_HINT, 0, 127, 0 }, 0, 0, 0, 0x686 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 3, 0, { MESSAGE_TUTORIAL_PICKUPS_HINT, 0, 127, 0 }, 0, -1, 0, 0x687 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x05, 0x0A, 0, 255, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF668 */
EntitySpawn g_tutorialArea3Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -2048, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 5, 0, { MESSAGE_TUTORIAL_SPECIAL_WEAPONS_HINT, 0, 127, 0 }, 0, -1, -512, 0x688 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x05, 0x0A, 0, 255, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF6B8 */
EntitySpawn g_tutorialArea4Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_TREASURE_CHEST_HINT, 0, 127, 0 }, 0, 0, 0, 0x689 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 7, 0, { MESSAGE_TUTORIAL_BUSTER_PART_HINT, 0, 127, 0 }, 946, -1, -1, 0x68B },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 11, 0, { 0, 0, 0, 0 }, 512, 0, 1536, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF71C */
EntitySpawn g_tutorialArea5Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_LOOK_UP_AND_DOWN_HINT, 0, 127, 0 }, 0, 0, 0, 0x68C },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 4, 0, { MESSAGE_TUTORIAL_QUICK_TURN_HINT, 0, 127, 0 }, -1024, -1, 0, 0x68F },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800EF76C */
EntitySpawn g_tutorialArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_FIGHT_AGAIN_HINT, 0, 127, 0 }, 0, 0, 0, 0x68D },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x05, 0x0A, 0, 255, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800EFC10 */
AreaCamera g_tutorialAreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EFC64 */
MapTileTextures g_tutorialMapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EFD64 */
uint8_t g_tutorialFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800EFDE4 */
MapRenderSettings g_tutorialAreaDrawSettings[7] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800EFEE0 */
AreaSignal g_tutorialAreaSignals[2] = {
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x800EFF0C */
EntitySpawn g_tutorialArea0Actor[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x00, 0, 11, 0, { 0, 128, 0, MESSAGE_TUTORIAL_ROLL_TALK }, -256, -1, -512, 2048 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EFF20 */
EntitySpawn g_tutorialArea0ActorAfterFight[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x00, 0, 11, 0, { 0, 128, 0, MESSAGE_TUTORIAL_ROLL_TALK }, 512, -1, 512, 3072 },
};
/* clang-format on */

/* clang-format off */
/* 0x800EFF34 */
EntitySpawn g_tutorialArea2SmallEntity[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { MESSAGE_TUTORIAL_PICKUPS_HINT, 0, 127, 0 }, 0, 0, 0, 0x687 },
};
/* clang-format on */

/* 0x800F038C */
TreasureChestContents g_tutorialTreasureChestContents[76] = {
    { 996, MESSAGE_MANDA_RUINS_A_FOUND_BLUE_CARD_KEY, 0x5000000 },
    { 640, MESSAGE_MANDA_RUINS_C_FOUND_NORMAL_HELMET, 0x60003B9 },
    { 641, MESSAGE_MANDA_RUINS_C_FOUND_RUSTED_MINE, 0x600041B },
    { 1007, MESSAGE_CALINCA_RUINS_A_FOUND_BLUE_BARRIER_KEY, 0x5000000 },
    { 1008, MESSAGE_CALINCA_RUINS_B_FOUND_RED_BARRIER_KEY, 0x5000000 },
    { 689, MESSAGE_ABANDONED_MINE_FOUND_100_ZENNY, 0x2000000 },
    { 690, MESSAGE_ABANDONED_MINE_FOUND_300_ZENNY, 0x2000000 },
    { 691, MESSAGE_ABANDONED_MINE_FOUND_OLD_HOVERJETS, 0x600040A },
    { 0, 0, 0x2000000 },
    { 0, 0, 0x2000000 },
    { 902, 28, 0x1000006 },
    { 946, MESSAGE_TUTORIAL_FOUND_ACCESSORY_PACK_ALPHA, 0x3000000 },
    { 710, MESSAGE_SAUL_KADA_RUINS_B_FOUND_AUTOFIRE_UNIT_OMEGA, 0x30003AA },
    { 707, MESSAGE_SAUL_KADA_RUINS_B_FOUND_MECHANIC_NOTES_5, 0x600042F },
    { 708, MESSAGE_SAUL_KADA_RUINS_C_FOUND_SOFT_BALL, 0x600042A },
    { 704, MESSAGE_SAUL_KADA_RUINS_C_FOUND_30000_ZENNY, 0x2000000 },
    { 705, MESSAGE_SAUL_KADA_RUINS_C_FOUND_24000_ZENNY, 0x2000000 },
    { 709, MESSAGE_SAUL_KADA_RUINS_E_FOUND_MECHANIC_NOTES_4, 0x600042C },
    { 706, MESSAGE_SAUL_KADA_RUINS_E_FOUND_15000_ZENNY, 0x2000000 },
    { 0, 0, 0x2000000 },
    { 720, MESSAGE_POKTE_CAVERNS_A_FOUND_BOMB_SCHEMATIC, 0x6000420 },
    { 721, MESSAGE_POKTE_CAVERNS_A_FOUND_MECHANIC_NOTES_2, 0x6000422 },
    { 722, MESSAGE_POKTE_CAVERNS_A_FOUND_2800_ZENNY, 0x2000000 },
    { 723, MESSAGE_POKTE_CAVERNS_A_FOUND_2500_ZENNY, 0x2000000 },
    { 724, MESSAGE_POKTE_CAVERNS_A_FOUND_4000_ZENNY, 0x2000000 },
    { 642, MESSAGE_MANDA_RUINS_B_FOUND_10000_ZENNY, 0x2000000 },
    { 643, MESSAGE_MANDA_RUINS_B_FOUND_5000_ZENNY, 0x2000000 },
    { 644, MESSAGE_MANDA_RUINS_B_FOUND_2000_ZENNY, 0x2000000 },
    { 645, MESSAGE_MANDA_RUINS_B_FOUND_8000_ZENNY, 0x2000000 },
    { 646, MESSAGE_MANDA_RUINS_B_FOUND_THICK_PIPE, 0x6000421 },
    { 647, MESSAGE_MANDA_RUINS_B_FOUND_4000_ZENNY, 0x2000000 },
    { 648, MESSAGE_MANDA_RUINS_B_FOUND_2000_ZENNY_2, 0x2000000 },
    { 649, MESSAGE_MANDA_RUINS_B_FOUND_6000_ZENNY, 0x2000000 },
    { 726, MESSAGE_GUILD_RUINS_FOUND_6000_ZENNY, 0x2000000 },
    { 727, MESSAGE_GUILD_RUINS_FOUND_12000_ZENNY, 0x2000000 },
    { 712, MESSAGE_KIMOTOMA_CAVERNS_FOUND_18000_ZENNY, 0x2000000 },
    { 713, MESSAGE_KIMOTOMA_CAVERNS_FOUND_MECHANIC_NOTES_6, 0x6000434 },
    { 714, MESSAGE_KIMOTOMA_CAVERNS_FOUND_15000_ZENNY, 0x2000000 },
    { 672, MESSAGE_NINO_RUINS_B_FOUND_2500_ZENNY, 0x2000000 },
    { 673, MESSAGE_NINO_RUINS_B_FOUND_5000_ZENNY, 0x2000000 },
    { 674, MESSAGE_NINO_RUINS_B_FOUND_MECHANIC_NOTES_3, 0x6000427 },
    { 675, MESSAGE_NINO_RUINS_B_FOUND_12500_ZENNY, 0x2000000 },
    { 676, MESSAGE_NINO_RUINS_C_FOUND_POWER_BLASTER, 0x30003A3 },
    { 677, MESSAGE_NINO_RUINS_C_FOUND_20000_ZENNY, 0x2000000 },
    { 678, MESSAGE_NINO_RUINS_D_FOUND_4000_ZENNY, 0x2000000 },
    { 679, MESSAGE_NINO_RUINS_D_FOUND_RANGE_BOOSTER_ALPHA, 0x300039C },
    { 680, MESSAGE_NINO_RUINS_D_FOUND_SOWER, 0x6000426 },
    { 1002, MESSAGE_NINO_RUINS_D_FOUND_ITEM, 0x5000000 },
    { 681, MESSAGE_NINO_RUINS_D_FOUND_20000_ZENNY, 0x2000000 },
    { 742, MESSAGE_KITO_CAVERNS_FOUND_RUSTY_BAZOOKA, 0x6000431 },
    { 746, MESSAGE_KITO_CAVERNS_FOUND_3000_ZENNY, 0x2000000 },
    { 747, MESSAGE_KITO_CAVERNS_FOUND_SNIPER_UNIT, 0x30003A4 },
    { 745, MESSAGE_KITO_CAVERNS_FOUND_5000_ZENNY, 0x2000000 },
    { 656, MESSAGE_CALINCA_RUINS_A_FOUND_8000_ZENNY, 0x2000000 },
    { 657, MESSAGE_CALINCA_RUINS_A_FOUND_LASER_MANUAL, 0x6000425 },
    { 658, MESSAGE_CALINCA_RUINS_A_FOUND_30000_ZENNY, 0x2000000 },
    { 659, MESSAGE_CALINCA_RUINS_B_FOUND_10000_ZENNY, 0x2000000 },
    { 660, MESSAGE_CALINCA_RUINS_B_FOUND_SHIELD_GENERATOR, 0x600042E },
    { 661, MESSAGE_CALINCA_RUINS_C_FOUND_50000_ZENNY, 0x2000000 },
    { 662, MESSAGE_CALINCA_RUINS_C_FOUND_TURBO_CHARGER_OMEGA, 0x600039A },
    { 752, MESSAGE_DEFENSE_AREA_A_FOUND_40000_ZENNY, 0x2000000 },
    { 753, MESSAGE_DEFENSE_AREA_A_FOUND_ENERGIZER_PACK_OMEGA, 0x60003B0 },
    { 754, MESSAGE_DEFENSE_AREA_A_FOUND_BOOSTER_PACK_OMEGA, 0x60003AF },
    { 755, MESSAGE_DEFENSE_AREA_B_FOUND_SNIPER_UNIT_OMEGA, 0x60003A9 },
    { 756, MESSAGE_DEFENSE_AREA_B_FOUND_10000_ZENNY, 0x60003AE },
    { 757, MESSAGE_DEFENSE_AREA_B_FOUND_36000_ZENNY, 0x2000000 },
    { 758, MESSAGE_DEFENSE_AREA_B_FOUND_GIANT_REFRACTOR, 0x60003E1 },
    { 138, MESSAGE_CALINCA_TUNDRA_A_FOUND_SPIKE_CHIP, 0x600040D },
    { 759, MESSAGE_ELYSIUM_FOUND_ITEM, 0x2000000 },
    { 760, MESSAGE_ELYSIUM_FOUND_60000_ZENNY, 0x60003B2 },
    { 688, MESSAGE_ABANDONED_MINE_FOUND_BROKEN_MODEL_GUN, 0x6000417 },
    { 692, MESSAGE_ABANDONED_MINE_FOUND_500_ZENNY, 0x2000000 },
    { 761, MESSAGE_ELYSIUM_FOUND_GREEN_EYE, 0x6000424 },
    { 762, MESSAGE_MOTHER_ZONE_A_FOUND_100000_ZENNY, 0x2000000 },
    { 763, MESSAGE_MOTHER_ZONE_B_FOUND_150000_ZENNY, 0x2000000 },
    { 764, 17, 0x2000000 },
};

/* 0x800F0700 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F0720 */
extern uint16_t g_commonMapRoomCells0[8];

/* 0x800F07C4 */
extern uint16_t g_commonMapRoomCells2[12];

void TutorialHints_StartDialogueNow(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingXForward(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingXBack(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingZForward(SmallEntity *trigger);
void TutorialHints_StartDialogueOnCrossingZBack(SmallEntity *trigger);
void TutorialHints_StartDialogueWhenAllFlagsSet(SmallEntity *self);
void TutorialHints_StartDialogueForEquippedWeapon(SmallEntity *trigger);

/* 0x800F0670 */
SmallEntityFunc g_tutorialHintVariants[] = {
    TutorialHints_StartDialogueNow,
    TutorialHints_StartDialogueIfPlayerNearXZ,
    TutorialHints_StartDialogueIfPlayerNear3D,
    TutorialHints_StartDialogueOnCrossingXForward,
    TutorialHints_StartDialogueOnCrossingXBack,
    TutorialHints_StartDialogueOnCrossingZForward,
    TutorialHints_StartDialogueOnCrossingZBack,
    TutorialHints_StartDialogueWhenAllFlagsSet,
    TutorialHints_StartDialogueOnCrossingXForward,
    TutorialHints_StartDialogueOnCrossingXBack,
    TutorialHints_StartDialogueOnCrossingZForward,
    TutorialHints_StartDialogueOnCrossingZBack,
    TutorialHints_StartDialogueForEquippedWeapon,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_tutorial_data[] = {
    {"DAT/ST4AT.BIN", &g_tutorialAreaSignals, sizeof(g_tutorialAreaSignals)},
    {0},
};
