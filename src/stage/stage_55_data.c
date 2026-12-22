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
#include "miitan_callbacks.h"
#include "player.h"
#include "scalar_types.h"
#include "spawn_group_triggers.h"
#include "spawner_initializers.h"
#include "staff_roll_steps.h"
#include "stage_55.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateGolbesh(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateMirumijee(Actor *self);
void UpdateAmistal(Actor *self);
void UpdateSharukurusu(Actor *self);
void UpdateBouncingDebris(Model *self);
void UpdateGolbeshStatusSpray(SceneObject *self);
void UpdateAttachedGlow(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateLicenseExamTimer(SmallEntity *self);
void UpdateBalKaccheAreaTrigger(SmallEntity *self);
void UpdateBalKaccheAreaTrigger_KimotomaCaverns(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void UpdateMothSporeCloud(Model *self);

/* 0x800F7734 */
ActorFunc g_stage55GolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800F7738 */
ActorFunc g_stage55KuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800F773C */
ActorFunc g_stage55MirumijeeSubtypes[] = {
    UpdateMirumijee,
};

/* 0x800F7740 */
ActorFunc g_stage55AmistalSubtypes[] = {
    UpdateAmistal,
};

/* 0x800F7744 */
ActorFunc g_stage55SharukurusuSubtypes[] = {
    UpdateSharukurusu,
};

/* 0x800F7910 */
ModelFunc g_stage55MiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800F7914 */
ModelFunc g_stage55BouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x800F791C */
ModelFunc g_stage55ModelType4CSubtypes[] = {
    UpdateMothSporeCloud,
};

/* 0x800F7A60 */
SceneObjectFunc g_stage55ObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, UpdateGolbeshStatusSpray,
    0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0,
};

/* 0x800F7B20 */
UnitFunc g_stage55UnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F7B60 */
SmallEntityFunc g_stage55SmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    0,
    UpdateLicenseExamTimer,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    TriggerSpawnGroupWhenPlayerCrosses,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateBalKaccheAreaTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

/* 0x800F86D4 */
EventSceneStepFunc g_stage55EventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

void UpdateBalKacche_Sleeper(Actor *self);
void UpdateStage55Area0(StageEventState *state);
void UpdateStage55Area1(StageEventState *state);
void UpdateStage55Area2(StageEventState *state);
void UpdateStage55Area3(StageEventState *state);
void UpdateStage55Area4(StageEventState *state);
void UpdateStage55Area5(StageEventState *state);
void UpdateStage55Area6(StageEventState *state);

/* 0x800F7748 */
ActorFunc g_stage55BalKaccheSubtypes[] = {
    UpdateBalKacche_Sleeper,
};

/* 0x800F89FC */
StageAreaUpdate g_stage55AreaUpdates[] = {
    UpdateStage55Area0, UpdateStage55Area1, UpdateStage55Area2, UpdateStage55Area3,
    UpdateStage55Area4, UpdateStage55Area5, UpdateStage55Area6,
};

extern ModelFunc g_stage55ModelType2BSubtypes[];

/* 0x800F7730 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage55EmptyActorSubtypes[1] = { 0 };

/* 0x800F774C */
ActorFunc *g_stage55ActorTypes[112] = {
    /* 0x00 */ g_stage55EmptyActorSubtypes,
    0,
    0,
    0,
    g_stage55GolbeshSubtypes,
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
    g_stage55KuruguruSubtypes,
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
    g_stage55MirumijeeSubtypes,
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
    g_stage55AmistalSubtypes,
    /* 0x50 */ 0,
    0,
    0,
    g_stage55SharukurusuSubtypes,
    0,
    0,
    0,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x60 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage55BalKaccheSubtypes,
    /* 0x68 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800F790C */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage55EmptyModelSubtypes[1] = { 0 };

/* 0x800F7920 */
ModelFunc *g_stage55ModelTypes[80] = {
    /* 0x00 */ g_stage55EmptyModelSubtypes,
    0,
    0,
    0,
    g_stage55MiitanSubtypes,
    g_stage55BouncingDebrisSubtypes,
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
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    g_stage55ModelType2BSubtypes,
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
    0,
    0,
    0,
    /* 0x48 */ 0,
    0,
    0,
    0,
    g_stage55ModelType4CSubtypes,
    0,
    0,
    0
};

/* clang-format off */
/* 0x800F7E18 */
GroupSpawn g_stage55SpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2944,  0, -1152, 2048, 1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -3200,  0, -1536, 2048, 2 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  2304,  0, -2048, 1024, 3 }, /* Golbesh */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL, 0x02, 0x13, 0, 3, 0, { 2, 1, 0, 0 }, -3072, -1,   256,    0, 0 }, /* spawn group trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7E90 */
GroupSpawn g_stage55SpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 1, 1, { 0, 0, 0, 0 }, -3200, -576, -768, 512, STAGE_FLAG_STAGE55_AREA1_MIRUMIJEE_DEFEATED }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7EC0 */
GroupSpawn g_stage55SpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 }, -256, 0, -512, 1360, 1 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 }, -256, 0,  640,  512, 2 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  256, 0, -640, 1744, 3 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  256, 0,  256,  768, 4 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7F38 */
GroupSpawn g_stage55SpawnGroup3[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  768, -256, -2048, 1024, 1 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 2560,    0,  1280,    0, 2 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7F80 */
GroupSpawn g_stage55SpawnGroup4[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 1, 1, { 0, 0, 0, 0 },  512,    0,   64, 0, 1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 1, 1, { 0, 0, 0, 0 },  512,    0, 1024, 0, 2 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  512, -416,  256, 0, 4 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -416, -256, 0, 5 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -416,  768, 0, 6 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },    0, -416, -256, 0, 7 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8028 */
GroupSpawn g_stage55SpawnGroup5[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 61, 66, 61, 66 }, -896, -128, -256, 3072, 1 }, /* Amistal */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },     -128,    0, -640,  768, 4 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },     -128,    0,  640, 3072, 5 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8088 */
GroupSpawn g_stage55SpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 1, 1, { 0, 0, 0, 0 }, -1024, 0, 0, 3072, 1 }, /* Sharukurusu */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F80B8 */
GroupSpawn g_stage55SpawnGroup7[11] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -2944,    0,  -256, 2048,  1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, -3200,    0,  -896, 2048,  2 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2048,    0, -2176, 1024,  3 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2048,    0, -1792, 1024,  4 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -3200, -384,  -256, 2048,  5 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2944, -384,  -768, 2048,  6 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -3200, -384, -1408, 2048,  7 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -384, -1920, 1024,  8 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -384, -2176, 1024,  9 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -384, -1920, 1024, 10 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F81C0 */
GroupSpawn g_stage55SpawnGroup8[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 62, 65, 61, 66 }, 0, -128,  896,    0, 1 }, /* Amistal */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  -384,    0, -256, 1536, 2 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  -128,    0,  256,  896, 3 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },   128,    0, -128, 1232, 4 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },   256,    0,  384,  976, 5 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8250 */
GroupSpawn g_stage55SpawnGroup9[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2688,    0, -1024,    0, 1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 1, { 0, 0, 0, 0 }, 2432,    0,  -384,    0, 2 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  256, -256, -2048, 1024, 3 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1152, -512, -2048, 1024, 6 }, /* Miitan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL, 0x02, 0x21, 0, 1, 0, { 2, 1, 0, 0 },    0,    0,     0,    0, 0 }, /* Bal Kacche area trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F82E0 */
GroupSpawn g_stage55SpawnGroup10[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 62, 67, 62, 67 },  512, -128, 1408,    0, 1 }, /* Amistal */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 62, 67, 62, 67 }, 1664, -128,  512, 1024, 2 }, /* Amistal */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4F, 0, 0, 0, { 62, 67, 62, 67 }, -768, -128,  512, 3072, 3 }, /* Amistal */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8340 */
GroupSpawn g_stage55SpawnGroup11[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280,    0, -128, 3072, 1 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1280,    0,  128, 3072, 2 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },   256, -416, 1024, 3328, 3 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -256, -320,  384, 3072, 4 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -640, -384,  768, 2896, 5 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },   256, -384, -640, 2560, 6 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -256, -320, -640, 3152, 7 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -768, -384, -640, 3072, 8 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F8418 */
GroupSpawn g_stage55SpawnGroup12[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0,  1, 1, { 0, 0, 0, 0 }, -1024, 0, -640, 3072, 1 }, /* Sharukurusu */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x53, 0, 17, 1, { 0, 0, 0, 0 }, -1024, 0,  640, 3072, 2 }, /* Sharukurusu */
    { LIST_END },
};
/* clang-format on */

/* 0x800F8460 */
GroupSpawn *g_stage55SpawnGroups[13] = { g_stage55SpawnGroup0, g_stage55SpawnGroup1,  g_stage55SpawnGroup2,
                                         g_stage55SpawnGroup3, g_stage55SpawnGroup4,  g_stage55SpawnGroup5,
                                         g_stage55SpawnGroup6, g_stage55SpawnGroup7,  g_stage55SpawnGroup8,
                                         g_stage55SpawnGroup9, g_stage55SpawnGroup10, g_stage55SpawnGroup11,
                                         g_stage55SpawnGroup12 };

/* 0x800F8494 */
SpawnTrigger g_stage55Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F84A4 */
SpawnTrigger *g_stage55SpawnTriggers[7] = {
    g_stage55Area0SpawnTriggers, g_stage55Area0SpawnTriggers, g_stage55Area0SpawnTriggers, g_stage55Area0SpawnTriggers,
    g_stage55Area0SpawnTriggers, g_stage55Area0SpawnTriggers, g_stage55Area0SpawnTriggers,
};

void UpdateSmallAmistal(Model *self);

/* 0x800F7918 */
ModelFunc g_stage55ModelType2BSubtypes[] = {
    UpdateSmallAmistal,
};

/* clang-format off */
/* 0x800F7C58 */
EntitySpawn g_stage55Area0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },                                                                                             /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F7C94 */
EntitySpawn g_stage55Area1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01,             0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3072, -1, 1024, 0 }, /* MegaMan */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0, -1,  512, 0 }, /* exam timer */
    { LIST_END },
};
/* clang-format on */

/* 0x800F7CD0 */
EntitySpawn g_stage55Area2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};

/* clang-format off */
/* 0x800F7D0C */
EntitySpawn g_stage55Area3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -2048, 0 },                                                                                             /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};
/* clang-format on */

/* 0x800F7D48 */
EntitySpawn g_stage55Area4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};

/* 0x800F7D84 */
EntitySpawn g_stage55Area5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};

/* 0x800F7DC0 */
EntitySpawn g_stage55Area6Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 }, /* exam timer */
    { LIST_END },
};

/* 0x800F7DFC */
EntitySpawn *g_stage55AreaEntities[7] = { g_stage55Area0Entities, g_stage55Area1Entities, g_stage55Area2Entities,
                                          g_stage55Area3Entities, g_stage55Area4Entities, g_stage55Area5Entities,
                                          g_stage55Area6Entities };

/* 0x800F84C0 */
AreaDoor g_stage55Area0Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 1, { 0, 0, -960, 0 }, { -3072, 0, 1472, 0 } },
    { 0x02, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 6, { 1472, 0, 512, 3072 }, { -2496, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F8508 */
AreaDoor g_stage55Area1Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 0, { -3072, 0, 1472, 2048 }, { 0, 0, -960, 2048 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 2, { 2496, 0, -2048, 3072 }, { -960, 0, 0, 3072 } },
    { LIST_END },
};

/* 0x800F8550 */
AreaDoor g_stage55Area2Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 1, { -960, 0, 0, 1024 }, { 2496, 0, -2048, 1024 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 3, { 960, 0, 0, 3072 }, { -1984, 0, -2048, 3072 } },
    { LIST_END },
};

/* 0x800F8598 */
AreaDoor g_stage55Area3Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 2, { -1984, 0, -2048, 1024 }, { 960, 0, 0, 1024 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 4, { 2560, 0, 1472, 2048 }, { 512, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x800F85E0 */
AreaDoor g_stage55Area4Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 3, { 512, 0, -960, 0 }, { 2560, 0, 1472, 0 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 5, { -960, 0, 512, 1024 }, { 1472, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F8628 */
AreaDoor g_stage55Area5Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 4, { 1472, 0, 0, 3072 }, { -960, 0, 512, 3072 } },
    { 0x02, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 6, { -1472, 0, 0, 1024 }, { 2496, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800F8670 */
AreaDoor g_stage55Area6Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 5, { 2496, 0, 0, 3072 }, { -1472, 0, 0, 3072 } },
    { 0x02, 1, 0, 0, MESSAGE_DOOR_LOCKED, 0x55, 0, { -2496, 0, 0, 1024 }, { 1472, 0, 512, 1024 } },
    { LIST_END },
};

/* 0x800F86B8 */
AreaDoor *g_stage55AreaDoors[7] = { g_stage55Area0Doors, g_stage55Area1Doors, g_stage55Area2Doors, g_stage55Area3Doors,
                                    g_stage55Area4Doors, g_stage55Area5Doors, g_stage55Area6Doors };

/* 0x800F7C20 */
BackgroundLayerSettings **g_stage55BackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F7C3C */
uint32_t *g_stage55Backdrops[] = {
    0, 0, 0, 0, 0, 0, 0,
};

/* 0x800F8714 */
AreaCamera g_stage55AreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F8768 */
MapTileTextures g_stage55MapTileTextures = {
    { { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 }, { 0, 0, 31, 0 },
      { 0, 0, 31, 0 }, { 0, 0, 31, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

/* 0x800F8868 */
uint8_t g_stage55FogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F88E8 */
MapRenderSettings g_stage55AreaDrawSettings[7] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 80, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800F89E4 */
AreaSignal g_stage55AreaSignals[3] = {
    { 0x32A0020, 0, 0 },
    { 0x1670020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800F8F18 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800F8F38 */
extern uint16_t g_commonMapRoomCells0[8];

/* 0x800F8FDC */
extern uint16_t g_commonMapRoomCells2[12];

void DrawLicenseExamTimer(SmallEntity *self);

/* 0x800F8DD0 */
SmallEntityFunc g_licenseExamTimerStates[] = {
    ResetSpawnerAndStart,
    DrawLicenseExamTimer,
};

/* 0x800F8DD8 */
uint16_t g_timerFrameTextureSpots[24] = {
    144, 28, 148, 32, 176, 128, 180, 132, 144, 20, 148, 24, 176, 128, 180, 132, 164, 28, 168, 32, 176, 128, 180, 132,
};

/* 0x800F8E08 */
uint16_t g_timerDigitColumns[6] = {
    128, 136, 148, 156, 168, 176,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_55_data[] = {
    {"DAT/ST55T.BIN", &g_stage55AreaSignals, sizeof(g_stage55AreaSignals)},
    {0},
};
