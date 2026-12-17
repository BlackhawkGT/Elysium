#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "miitan_callbacks.h"
#include "nino_ruins_b_ambush.h"
#include "nino_ruins_stage.h"
#include "player.h"
#include "player_underwater_bubbles.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "nino_ruins_map.h"

void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateMirumijee(Actor *self);
void UpdateNinoRuinsFish(Actor *self);
void UpdateNinoRuinsPressurePlate(Model *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateCrate(Model *self);
void UpdateJuunid(Model *self);
void UpdateUnderwaterBubbles(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateGolbeshSprayShot(SceneObject *self);
void UpdateAttachedGlow(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust(SmallEntity *self);
void UpdateNinoRuinsBEnvironment(SmallEntity *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void UpdateScreenWave(Unit *self);

/* 0x800F994C */
ActorFunc g_ninoRuinsBGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800F9950 */
ActorFunc g_ninoRuinsBTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800F9954 */
ActorFunc g_ninoRuinsBKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800F9958 */
ActorFunc g_ninoRuinsBMirumijeeSubtypes[] = {
    UpdateMirumijee,
};

/* 0x800F995C */
ActorFunc g_ninoRuinsBNinoRuinsFishSubtypes[] = {
    UpdateNinoRuinsFish,
};

/* 0x800F9AA4 */
ModelFunc g_ninoRuinsBNinoRuinsPressurePlateSubtypes[] = {
    UpdateNinoRuinsPressurePlate,
};

/* 0x800F9AA8 */
ModelFunc g_ninoRuinsBMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800F9AAC */
ModelFunc g_ninoRuinsBBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x800F9AB0 */
ModelFunc g_ninoRuinsBRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800F9AB4 */
ModelFunc g_ninoRuinsBCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800F9AB8 */
ModelFunc g_ninoRuinsBModelType45Subtypes[] = {
    UpdateJuunid,
};

/* 0x800F9ABC */
ModelFunc g_ninoRuinsBModelType48Subtypes[] = {
    UpdateUnderwaterBubbles,
};

/* 0x800F9C00 */
SceneObjectFunc g_ninoRuinsBObjectTypes[] = {
    0, 0, 0, 0, 0, UpdateFlameSpray,       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, UpdateGolbeshSprayShot,
};

/* 0x800F9C84 */
UnitFunc g_ninoRuinsBUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, 0, 0, UpdateScreenWave, 0, 0, 0, 0, 0,
};

/* 0x800F9CC4 */
SmallEntityFunc g_ninoRuinsBSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    UpdateCrumbleDust,
    UpdateNinoRuinsBEnvironment,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    WatchLinkedEntityCollision,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
    0,
    0,
    0,
    0,
    SpawnUnderwaterBubblesOnPlayer,
};

/* 0x800FAAD8 */
EventSceneStepFunc g_ninoRuinsBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14, 0,
};

void NinoRuinsB_UpdateAreaDefault(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault2(StageEventState *state);
void UpdateNinoRuinsB_Area4(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault3(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault4(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault5(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault6(StageEventState *state);
void UpdateNinoRuinsB_Area10(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault7(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault8(StageEventState *state);
void NinoRuinsB_UpdateAreaDefault9(StageEventState *state);

/* 0x800FB180 */
StageAreaUpdate g_ninoRuinsBAreaUpdatesStory10To20[] = {
    NinoRuinsB_UpdateAreaDefault,  UpdateNinoRuinsArea1,          UpdateNinoRuinsB_Area2,
    NinoRuinsB_UpdateAreaDefault2, UpdateNinoRuinsB_Area4,        UpdateNinoRuinsB_Area5,
    NinoRuinsB_UpdateAreaDefault3, NinoRuinsB_UpdateAreaDefault4, NinoRuinsB_UpdateAreaDefault5,
    NinoRuinsB_UpdateAreaDefault6, UpdateNinoRuinsB_Area10,       NinoRuinsB_UpdateAreaDefault7,
    NinoRuinsB_UpdateAreaDefault8, NinoRuinsB_UpdateAreaDefault9,
};

/* 0x800FB1B8 */
StageAreaUpdate g_ninoRuinsBAreaUpdatesStory0To9[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800F9948 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_ninoRuinsBEmptyActorSubtypes[1] = { 0 };

/* 0x800F9960 */
ActorFunc *g_ninoRuinsBActorTypes[80] = {
    /* 0x00 */ g_ninoRuinsBEmptyActorSubtypes,
    0,
    0,
    0,
    g_ninoRuinsBGolbeshSubtypes,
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
    g_ninoRuinsBTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_ninoRuinsBKuruguruSubtypes,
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
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    g_ninoRuinsBMirumijeeSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ 0,
    0,
    g_ninoRuinsBNinoRuinsFishSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x48 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800F9AA0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ninoRuinsBEmptyModelSubtypes[1] = { 0 };

/* 0x800F9AC0 */
ModelFunc *g_ninoRuinsBModelTypes[80] = {
    /* 0x00 */ g_ninoRuinsBEmptyModelSubtypes,
    g_ninoRuinsBNinoRuinsPressurePlateSubtypes,
    0,
    0,
    g_ninoRuinsBMiitanSubtypes,
    g_ninoRuinsBBouncingDebrisSubtypes,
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
    g_ninoRuinsBRuinsElevatorSubtypes,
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
    g_ninoRuinsBCrateSubtypes,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x30 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x38 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x40 */ 0,
    0,
    0,
    0,
    0,
    g_ninoRuinsBModelType45Subtypes,
    0,
    0,
    /* 0x48 */ g_ninoRuinsBModelType48Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* clang-format off */
/* 0x800FA228 */
GroupSpawn g_ninoRuinsBSpawnGroup0[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  512, 0,     0, 1664, 1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -336, 0,  -512, 2208, 2 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -480, 0, -1520, 2064, 3 }, /* Kuruguru */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA288 */
GroupSpawn g_ninoRuinsBSpawnGroup1[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -2048,    0, -2048, 2048, 4 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },   768,    0,     0, 1024, 5 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -512, -1536, 2048, 6 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  1024, -512,     0, 1024, 7 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -512, -2048, 2048, 8 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA318 */
GroupSpawn g_ninoRuinsBSpawnGroup2[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -192, -256, 2048, 12 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1120,    0, 1344, 2048, 10 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },   928,    0, 1344, 2048, 11 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  1792, -512, 2560, 1024, 13 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  2304, -512, 2560, 1024, 14 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA3A8 */
GroupSpawn g_ninoRuinsBSpawnGroup3[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -192, -256, 2048, 12 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },  1120,    0, 1344, 2048, 10 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },   928,    0, 1344, 2048, 11 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  1792, -512, 2560, 1024, 13 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  2304, -512, 2560, 1024, 14 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA438 */
GroupSpawn g_ninoRuinsBSpawnGroup4[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, 1944, -512,  616,  768, 15 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, 2198, -512,  854, 1280, 16 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, 2008, -512, 1263, 2560, 17 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, 1906, -512, 1024, 1792, 18 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, 2291, -512,  552, 2048, 19 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA4C8 */
GroupSpawn g_ninoRuinsBSpawnGroup5[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0, 0, 0, 0, 20 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA4F8 */
GroupSpawn g_ninoRuinsBSpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 0, 0, 0, 0, 20 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA528 */
GroupSpawn g_ninoRuinsBSpawnGroup7[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 1328,    0, -2, 1024, 21 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 3120, -512, -2, 1024, 22 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 3672, -512, 38, 1024, 23 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA588 */
GroupSpawn g_ninoRuinsBSpawnGroup8[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 1328,    0, -2, 1024, 21 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 3120, -512, -2, 1024, 22 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 3672, -512, 38, 1024, 23 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA5E8 */
GroupSpawn g_ninoRuinsBSpawnGroup9[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  705, 0, -1966, 2027, 24 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  983, 0,  1029,  736, 25 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -530, 0,  1343, 4040, 26 }, /* Kuruguru */
    { LIST_END },
};
/* clang-format on */

/* 0x800FA648 */
GroupSpawn *g_ninoRuinsBSpawnGroups[10] = { g_ninoRuinsBSpawnGroup0, g_ninoRuinsBSpawnGroup1, g_ninoRuinsBSpawnGroup2,
                                            g_ninoRuinsBSpawnGroup3, g_ninoRuinsBSpawnGroup4, g_ninoRuinsBSpawnGroup5,
                                            g_ninoRuinsBSpawnGroup6, g_ninoRuinsBSpawnGroup7, g_ninoRuinsBSpawnGroup8,
                                            g_ninoRuinsBSpawnGroup9 };

/* 0x800FA670 */
SpawnTrigger g_ninoRuinsBArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FA678 */
SpawnTrigger *g_ninoRuinsBSpawnTriggers[14] = { g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers,
                                                g_ninoRuinsBArea0SpawnTriggers, g_ninoRuinsBArea0SpawnTriggers };

/* 0x800FBA68 */
BubblePlacement g_ninoRuinsBNoBubblePlacements[1] = {
    { 0, 0, 0, 0, 0, 0, -1 },
};

/* 0x800FB95C */
BubblePlacement g_ninoRuinsBArea1BubblePlacements[3] = {
    { 0, 0, 0, 0, 0, 15, 7 },
    { -640, 0, -512, 0, 0, 15, 7 },
    { -384, 0, 1152, 0, 0, 7, 7 },
};

/* 0x800FB97C */
BubblePlacement g_ninoRuinsBArea2BubblePlacements[4] = {
    { 128, 0, 128, 0, 0, 15, 10 },
    { 128, -16, -2432, 0, 64, 15, 10 },
    { 128, -16, -2432, 0, 64, 7, 7 },
    { 128, -16, -2432, 0, 64, 7, 7 },
};

/* 0x800FB9A4 */
BubblePlacement g_ninoRuinsBArea3BubblePlacements[4] = {
    { 128, 0, 128, 0, 0, 15, 10 },
    { 704, 0, -1216, 0, 0, 15, 10 },
    { 704, 0, 1536, 0, 0, 15, 10 },
    { -512, 0, 1280, 0, 0, 15, 10 },
};

/* 0x800FB9CC */
BubblePlacement g_ninoRuinsBArea4BubblePlacements[3] = {
    { -896, 0, 0, 0, 0, 15, 10 },
    { 768, 0, -1792, 0, 0, 15, 10 },
    { 1408, -16, 1920, 48, 64, 15, 10 },
};

/* 0x800FB9EC */
BubblePlacement g_ninoRuinsBArea5BubblePlacements[3] = {
    { -256, 0, 512, 0, 0, 15, 15 },
    { 128, -16, -2432, 0, 64, 15, 15 },
    { 128, -16, -2432, 0, 64, 7, 15 },
};

/* 0x800FBA0C */
BubblePlacement g_ninoRuinsBArea8BubblePlacements[3] = {
    { 0, 0, -256, 0, 0, 15, 15 },
    { 0, 0, -256, 0, 0, 7, 15 },
    { 1792, 0, -816, 0, 0, 15, 15 },
};

/* 0x800FBA2C */
BubblePlacement g_ninoRuinsBArea10BubblePlacements[4] = {
    { -1920, 0, -320, 0, 0, 15, 7 },
    { -1920, 0, -320, 0, 0, 7, 3 },
    { 3456, -16, 640, 48, 32, 15, 15 },
    { 3456, -16, 640, 48, 32, 7, 7 },
};

/* 0x800FBA54 */
BubblePlacement g_ninoRuinsBArea11BubblePlacements[2] = {
    { -128, -192, -640, 32, 64, 15, 7 },
    { -128, -192, -640, 32, 64, 7, 7 },
};

/* 0x800FBA74 */
BubblePlacement *g_ninoRuinsBUnderwaterBubblePlacements[14] = {
    g_ninoRuinsBNoBubblePlacements,    g_ninoRuinsBArea1BubblePlacements,  g_ninoRuinsBArea2BubblePlacements,
    g_ninoRuinsBArea3BubblePlacements, g_ninoRuinsBArea4BubblePlacements,  g_ninoRuinsBArea5BubblePlacements,
    g_ninoRuinsBNoBubblePlacements,    g_ninoRuinsBNoBubblePlacements,     g_ninoRuinsBArea8BubblePlacements,
    g_ninoRuinsBNoBubblePlacements,    g_ninoRuinsBArea10BubblePlacements, g_ninoRuinsBArea11BubblePlacements,
    g_ninoRuinsBNoBubblePlacements,    g_ninoRuinsBNoBubblePlacements,
};

/* 0x800FB1F0 */
StageAreaUpdate *g_ninoRuinsBAreaUpdates[21] = {
    g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,
    g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,
    g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory0To9,
    g_ninoRuinsBAreaUpdatesStory0To9,   g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20,
    g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20,
    g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20,
    g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20, g_ninoRuinsBAreaUpdatesStory10To20,
};

/* clang-format off */
/* 0x800F9DB8 */
EntitySpawn g_ninoRuinsBArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 0,  0, 1024, 0 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9DF4 */
EntitySpawn g_ninoRuinsBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9E30 */
EntitySpawn g_ninoRuinsBArea2Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   0, -1, 0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },   0,  0, 0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 0, 0, { MESSAGE_NINO_RUINS_B_CLIFF_AHEAD, 0, 10, 0 }, 0,  0, 0, 0x595 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9E80 */
EntitySpawn g_ninoRuinsBArea3Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0,   -1,    0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 38, 0, { 0, 0, 0, 0 }, 2304, -864, 1024,  1024 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },    0,    0,    0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  6, 0, { MESSAGE_NINO_RUINS_B_DOOR_TOO_HIGH, 0, 10, 0 },  0,   -1, -768, 0x596 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9EE4 */
EntitySpawn g_ninoRuinsBArea4Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },   1024, -1,     0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },      0,  0,     0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 15, 0, { MESSAGE_NINO_RUINS_B_STEP_TOO_HIGH, 0, 10, 4 }, 1024,  0, -1024, 0x597 }, /* message trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  7, 0, { MESSAGE_NINO_RUINS_B_AREA_FLOODED, 0, 10, 0 },  144, -1,    -1, 0x598 }, /* message trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  7, 0, { MESSAGE_NINO_RUINS_B_CANNOT_BREAK_WALL, 0, 10, 0 },  160, -1,    -1, 0x5A1 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9F5C */
EntitySpawn g_ninoRuinsBArea5Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 39, 0, { 0, 0, 0, 0 }, 2048,  0, 2304, 0 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },    0,  0,    0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9FAC */
EntitySpawn g_ninoRuinsBArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     0, -1, 0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 40, 0, { 0, 0, 0, 0 }, -1024,  0, 0, 3072 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9FFC */
EntitySpawn g_ninoRuinsBArea7Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA038 */
EntitySpawn g_ninoRuinsBArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0,   -1, 0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, 2048, -256, 0, 1024 }, /* Juunid */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,    0, 0,    0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA088 */
EntitySpawn g_ninoRuinsBArea9Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 8, 1, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA0C4 */
EntitySpawn g_ninoRuinsBArea10Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -1,  0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,  0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 7, 0, { MESSAGE_NINO_RUINS_B_CANNOT_BREAK_WALL, 0, 10, 0 }, 160, -1, -1, 0x5A1 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA114 */
EntitySpawn g_ninoRuinsBArea11Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024,   -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, 1024, -256, -1024, 1024 }, /* Juunid */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,    0,     0,    0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA164 */
EntitySpawn g_ninoRuinsBArea12Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 41, 0, { 0, 0, 0, 0 }, 0,  0, 1024, 0 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA1B4 */
EntitySpawn g_ninoRuinsBArea13Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   0, -1, 0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 8, 1, 0, 0 }, 512,  0, 0, 1024 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800FA1F0 */
EntitySpawn *g_ninoRuinsBAreaEntities[14] = {
    g_ninoRuinsBArea0Entities,  g_ninoRuinsBArea1Entities,  g_ninoRuinsBArea2Entities,  g_ninoRuinsBArea3Entities,
    g_ninoRuinsBArea4Entities,  g_ninoRuinsBArea5Entities,  g_ninoRuinsBArea6Entities,  g_ninoRuinsBArea7Entities,
    g_ninoRuinsBArea8Entities,  g_ninoRuinsBArea9Entities,  g_ninoRuinsBArea10Entities, g_ninoRuinsBArea11Entities,
    g_ninoRuinsBArea12Entities, g_ninoRuinsBArea13Entities,
};

/* 0x800FA6B0 */
AreaDoor g_ninoRuinsBArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 1, { 0, 0, -464, 0 }, { 0, 0, 2000, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 1, { 0, 0, 1024, 0 }, { 0, 0, 1024, 0 } },
    { LIST_END },
};

/* 0x800FA6F8 */
AreaDoor g_ninoRuinsBArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 0, { 0, 0, 2000, 2048 }, { 0, 0, -464, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 2, { 0, 0, -2000, 0 }, { -1024, 0, 1488, 0 } },
    { LIST_END },
};

/* 0x800FA740 */
AreaDoor g_ninoRuinsBArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 1, { -1024, 0, 1488, 2048 }, { 0, 0, -2000, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 3, { 1488, 0, 0, 3072 }, { -2512, -3168, 1024, 3072 } },
    { LIST_END },
};

/* 0x800FA788 */
AreaDoor g_ninoRuinsBArea3Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 2, { -2512, -3168, 1024, 1024 }, { 1488, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 4, { 0, 0, -2512, 0 }, { -1024, 0, 3024, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 10, { 2512, -864, -1024, 3072 }, { -3536, 0, -2048, 3072 } },
    { LIST_END },
};

/* 0x800FA7E8 */
AreaDoor g_ninoRuinsBArea4Doors[5] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 3, { -1024, 0, 3024, 2048 }, { 0, 0, -2512, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 5, { -3536, 0, -1536, 1024 }, { 1488, 0, -2048, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 7, { 2048, 0, -3024, 0 }, { 0, 0, 464, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 8, { 3536, 0, 2560, 3072 }, { -1488, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800FA860 */
AreaDoor g_ninoRuinsBArea5Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 4, { 1488, 0, -2048, 3072 }, { -3536, 0, -1536, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 6, { -1488, 0, 0, 1024 }, { 464, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800FA8A8 */
AreaDoor g_ninoRuinsBArea6Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 5, { 464, 0, 0, 3072 }, { -1488, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800FA8D8 */
AreaDoor g_ninoRuinsBArea7Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 4, { 0, 0, 464, 2048 }, { 2048, 0, -3024, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x35, 2, { 0, 0, -1024, 2048 }, { 0, 0, -512, 2048 } },
    { LIST_END },
};

/* 0x800FA920 */
AreaDoor g_ninoRuinsBArea8Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 4, { -1488, 0, 0, 1024 }, { 3536, 0, 2560, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 9, { 2048, 0, -1488, 0 }, { 0, 0, 464, 0 } },
    { LIST_END },
};

/* 0x800FA968 */
AreaDoor g_ninoRuinsBArea9Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 8, { 0, 0, 464, 2048 }, { 2048, 0, -1488, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x37, 0, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800FA9B0 */
AreaDoor g_ninoRuinsBArea10Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 3, { -3536, 0, -2048, 1024 }, { 2512, -864, -1024, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 11, { 3072, 0, 1488, 2048 }, { 0, 0, -2512, 2048 } },
    { LIST_END },
};

/* 0x800FA9F8 */
AreaDoor g_ninoRuinsBArea11Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 10, { 0, 0, -2512, 0 }, { 3072, 0, 1488, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 12, { 0, 0, 2512, 2048 }, { 0, 0, -464, 2048 } },
    { LIST_END },
};

/* 0x800FAA40 */
AreaDoor g_ninoRuinsBArea12Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x36, 11, { 0, 0, -464, 0 }, { 0, 0, 2512, 0 } },
    { LIST_END },
};

/* 0x800FAA70 */
AreaDoor g_ninoRuinsBArea13Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x37, 3, { 512, 0, 0, 1024 }, { 1024, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800FAAA0 */
AreaDoor *g_ninoRuinsBAreaDoors[14] = { g_ninoRuinsBArea0Doors,  g_ninoRuinsBArea1Doors,  g_ninoRuinsBArea2Doors,
                                        g_ninoRuinsBArea3Doors,  g_ninoRuinsBArea4Doors,  g_ninoRuinsBArea5Doors,
                                        g_ninoRuinsBArea6Doors,  g_ninoRuinsBArea7Doors,  g_ninoRuinsBArea8Doors,
                                        g_ninoRuinsBArea9Doors,  g_ninoRuinsBArea10Doors, g_ninoRuinsBArea11Doors,
                                        g_ninoRuinsBArea12Doors, g_ninoRuinsBArea13Doors };

/* 0x800FAF38 */
PaletteFadeKey g_ninoRuinsBPaletteFade0Steps[3] = {
    { 0xA0, 0x00, 1, 0 },
    { 0xA1, 0x00, 30, 0 },
    { 0xA2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FAF44 */
PaletteFadeKey g_ninoRuinsBPaletteFade1Steps[3] = {
    { 0xB0, 0x00, 1, 0 },
    { 0xB1, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FAF50 */
StagePaletteFade g_ninoRuinsBPaletteFades[2] = { { g_ninoRuinsBPaletteFade0Steps, 0 },
                                                 { g_ninoRuinsBPaletteFade1Steps, 0 } };

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x800FB570 */
extern const TreasureChestContents *g_treasureChestContents[1];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800FB944 */
extern SmallEntityFunc g_crumbleDustVariants[];

extern MapItemMarker g_ninoRuinsNoMapMarkers[];
extern MapItemMarker g_ninoRuinsRoom9MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom11MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom12MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom18MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom31MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom33MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom38MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom43MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom45MapMarkers[];
extern MapItemMarker g_ninoRuinsRoom47MapMarkers[];

/* 0x800FBF64 */
MapItemMarker *g_ninoRuinsBNinoRuinsMapMarkers[] = {
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom9MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom11MapMarkers,
    g_ninoRuinsRoom12MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom18MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom31MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom33MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom38MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom43MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom45MapMarkers,
    g_ninoRuinsNoMapMarkers,
    g_ninoRuinsRoom47MapMarkers,
    g_ninoRuinsNoMapMarkers,
    0,
    0,
};

/* 0x800F9D48 */
BackgroundLayerSettings **g_ninoRuinsBBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F9D80 */
uint32_t *g_ninoRuinsBBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FAB18 */
AreaCamera g_ninoRuinsBAreaCameras[14] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FABC0 */
MapTileTextures g_ninoRuinsBMapTileTextures = {
    { { 0, 0, 31, 0 },    { 32, 0, 63, 0 },  { 64, 0, 95, 0 },   { 96, 0, 127, 0 },  { 128, 0, 159, 0 },
      { 160, 0, 191, 0 }, { 0, 32, 31, 32 }, { 32, 32, 63, 32 }, { 64, 32, 95, 32 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 },   { 0, 0, 31, 0 },    { 0, 0, 31, 0 },    { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },    { 0, 0, 31, 0 } },
    { { 32, 33, 40, 41 }, { 16, 17, 24, 25 }, { 34, 35, 42, 43 }, { 36, 37, 44, 45 }, { 48, 49, 56, 57 },
      { 20, 21, 28, 29 }, { 18, 19, 26, 27 }, { 50, 51, 58, 59 }, { 52, 53, 60, 61 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },     { 0, 0, 0, 0 } },
};

/* 0x800FACC0 */
uint32_t g_ninoRuinsBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FAD40 */
MapRenderSettings g_ninoRuinsBAreaDrawSettings[14] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};

#if MML2_REGION_JP
/* 0x800FAF60 */
MainDiscSegment g_ninoRuinsBVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5523 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10303 } } },  { 5, 0, 10296, { { 0x7, 0, 11287 } } },
    { 5, 0, 11280, { { 0x7, 0, 13943 } } },
};
#else
/* 0x800FAF48 */
MainDiscSegment g_ninoRuinsBVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },        { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },    { 5, 0, 0, { { 0x1, 0, 4329 } } },
    { 5, 0, 4328, { { 0x1, 0, 6617 } } },   { 5, 0, 6616, { { 0x1, 0, 9441 } } },
    { 5, 0, 0, { { 0x2, 0, 3394 } } },      { 5, 0, 3392, { { 0x2, 0, 5762 } } },
    { 5, 0, 5760, { { 0x2, 0, 10498 } } },  { 5, 0, 0, { { 0x3, 0, 4619 } } },
    { 5, 0, 4616, { { 0x3, 0, 5563 } } },   { 5, 0, 0, { { 0x4, 0, 6092 } } },
    { 5, 0, 0, { { 0x5, 0, 11317 } } },     { 5, 0, 0, { { 0x6, 0, 4662 } } },
    { 5, 0, 4656, { { 0x6, 0, 12254 } } },  { 5, 0, 0, { { 0x7, 0, 6503 } } },
    { 5, 0, 6496, { { 0x7, 0, 10383 } } },  { 5, 0, 10376, { { 0x7, 0, 11367 } } },
    { 5, 0, 11360, { { 0x7, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800FAFF8 */
MainDiscSegment g_ninoRuinsBVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1600 } } },    { 6, 0, 1600, { { 0x80, 0, 2592 } } }, { 6, 0, 0, { { 0x81, 0, 705 } } },
    { 6, 0, 704, { { 0x81, 0, 1089 } } },  { 6, 0, 0, { { 0x82, 0, 770 } } },     { 6, 0, 768, { { 0x82, 0, 1090 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 484 } } },
    { 6, 0, 480, { { 0x84, 0, 740 } } },   { 6, 0, 0, { { 0x85, 0, 229 } } },     { 6, 0, 224, { { 0x85, 0, 453 } } },
    { 6, 0, 0, { { 0x86, 0, 198 } } },     { 6, 0, 192, { { 0x86, 0, 806 } } },   { 6, 0, 0, { { 0x87, 0, 839 } } },
    { 6, 0, 832, { { 0x87, 0, 1127 } } },  { 6, 0, 0, { { 0x88, 0, 680 } } },     { 6, 0, 672, { { 0x88, 0, 1224 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1449 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 844 } } },     { 6, 0, 832, { { 0x8C, 0, 1644 } } },  { 6, 0, 0, { { 0x8D, 0, 589 } } },
    { 6, 0, 576, { { 0x8D, 0, 1613 } } },  { 6, 0, 0, { { 0x8E, 0, 1518 } } },    { 6, 0, 1504, { { 0x8E, 0, 2062 } } },
    { 6, 0, 0, { { 0x8F, 0, 1039 } } },    { 6, 0, 1024, { { 0x8F, 0, 2863 } } }, { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 658 } } },     { 6, 0, 640, { { 0x92, 0, 1202 } } },  { 6, 0, 0, { { 0x93, 0, 1107 } } },
    { 6, 0, 1088, { { 0x93, 0, 2099 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 3092 } } },
    { 6, 0, 0, { { 0x95, 0, 501 } } },     { 6, 0, 480, { { 0x95, 0, 1749 } } },  { 6, 0, 0, { { 0x96, 0, 1686 } } },
    { 6, 0, 1664, { { 0x96, 0, 2262 } } }, { 6, 0, 0, { { 0x97, 0, 919 } } },     { 6, 0, 896, { { 0x97, 0, 2135 } } },
    { 6, 0, 0, { { 0x98, 0, 632 } } },
};
#else
/* 0x800FAFE0 */
MainDiscSegment g_ninoRuinsBVoiceClipsHigh[49] = {
    { 6, 0, 0, { { 0x80, 0, 1376 } } },    { 6, 0, 1376, { { 0x80, 0, 2240 } } }, { 6, 0, 0, { { 0x81, 0, 641 } } },
    { 6, 0, 640, { { 0x81, 0, 897 } } },   { 6, 0, 0, { { 0x82, 0, 738 } } },     { 6, 0, 736, { { 0x82, 0, 962 } } },
    { 6, 0, 0, { { 0x83, 0, 259 } } },     { 6, 0, 256, { { 0x83, 0, 579 } } },   { 6, 0, 0, { { 0x84, 0, 356 } } },
    { 6, 0, 352, { { 0x84, 0, 612 } } },   { 6, 0, 0, { { 0x85, 0, 197 } } },     { 6, 0, 192, { { 0x85, 0, 421 } } },
    { 6, 0, 0, { { 0x86, 0, 166 } } },     { 6, 0, 160, { { 0x86, 0, 774 } } },   { 6, 0, 0, { { 0x87, 0, 679 } } },
    { 6, 0, 672, { { 0x87, 0, 967 } } },   { 6, 0, 0, { { 0x88, 0, 456 } } },     { 6, 0, 448, { { 0x88, 0, 872 } } },
    { 6, 0, 0, { { 0x89, 0, 809 } } },     { 6, 0, 800, { { 0x89, 0, 1353 } } },  { 6, 0, 0, { { 0x8A, 0, 138 } } },
    { 6, 0, 128, { { 0x8A, 0, 266 } } },   { 6, 0, 0, { { 0x8B, 0, 171 } } },     { 6, 0, 160, { { 0x8B, 0, 331 } } },
    { 6, 0, 0, { { 0x8C, 0, 748 } } },     { 6, 0, 736, { { 0x8C, 0, 1388 } } },  { 6, 0, 0, { { 0x8D, 0, 525 } } },
    { 6, 0, 512, { { 0x8D, 0, 1453 } } },  { 6, 0, 0, { { 0x8E, 0, 1166 } } },    { 6, 0, 1152, { { 0x8E, 0, 1614 } } },
    { 6, 0, 0, { { 0x8F, 0, 719 } } },     { 6, 0, 704, { { 0x8F, 0, 2191 } } },  { 6, 0, 0, { { 0x90, 0, 464 } } },
    { 6, 0, 448, { { 0x90, 0, 944 } } },   { 6, 0, 0, { { 0x91, 0, 273 } } },     { 6, 0, 256, { { 0x91, 0, 497 } } },
    { 6, 0, 0, { { 0x92, 0, 594 } } },     { 6, 0, 576, { { 0x92, 0, 1042 } } },  { 6, 0, 0, { { 0x93, 0, 1043 } } },
    { 6, 0, 1024, { { 0x93, 0, 1811 } } }, { 6, 0, 0, { { 0x94, 0, 852 } } },     { 6, 0, 832, { { 0x94, 0, 2516 } } },
    { 6, 0, 0, { { 0x95, 0, 469 } } },     { 6, 0, 448, { { 0x95, 0, 1301 } } },  { 6, 0, 0, { { 0x96, 0, 1206 } } },
    { 6, 0, 1184, { { 0x96, 0, 1782 } } }, { 6, 0, 0, { { 0x97, 0, 631 } } },     { 6, 0, 608, { { 0x97, 0, 1687 } } },
    { 6, 0, 0, { { 0x98, 0, 504 } } },
};
#endif

/* clang-format off */
/* 0x800FB244 */
EntitySpawn g_ninoRuinsBUnderwaterEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT,  SPAWN_STAGE_TYPE,  0x0A, 0, 1, 0, { 96, 96, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL, SPAWN_LATE_UPDATE, 0x20, 0, 0, 0, { 0, 0, 0, 0 },     0, 0, 0, 0 },
};
/* clang-format on */

/* 0x800FB310 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x800FBAAC */
signed char g_ninoRuinsBUnderwaterBubblePlacementCounts[16] = {
    1, 3, 4, 4, 3, 3, 1, 1, 3, 1, 4, 2, 1, 1, 0, 0,
};

/* 0x800FBBDC */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FBBFC */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FBC24 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FBC4C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FBC74 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FBEB4 */
extern MapItemMarker g_ninoRuinsNoMapMarkers[1];

/* 0x800FBEBC */
extern MapItemMarker g_ninoRuinsRoom9MapMarkers[2];

/* 0x800FBEDC */
extern MapItemMarker g_ninoRuinsRoom12MapMarkers[2];

/* 0x800FBEEC */
extern MapItemMarker g_ninoRuinsRoom18MapMarkers[2];

/* 0x800FBEFC */
extern MapItemMarker g_ninoRuinsRoom31MapMarkers[2];

/* 0x800FBF0C */
extern MapItemMarker g_ninoRuinsRoom33MapMarkers[2];

/* 0x800FBF1C */
extern MapItemMarker g_ninoRuinsRoom38MapMarkers[2];

/* 0x800FBF2C */
extern MapItemMarker g_ninoRuinsRoom43MapMarkers[2];

/* 0x800FBF3C */
extern MapItemMarker g_ninoRuinsRoom45MapMarkers[2];

/* 0x800FBF4C */
extern MapItemMarker g_ninoRuinsRoom47MapMarkers[3];

/* 0x800FBECC */
extern MapItemMarker g_ninoRuinsRoom11MapMarkers[2];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_ruins_b_data[] = {
    {"DAT/ST36T.BIN", (void *)&g_ninoRuinsBNinoRuinsMapMarkers, sizeof(g_ninoRuinsBNinoRuinsMapMarkers)},
    {0},
};
