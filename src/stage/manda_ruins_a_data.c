#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "manda_ruins_stage.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "staff_roll_steps.h"
#include "stage_data.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateKimotomaB_Area0(StageEventState *state);
void UpdateKimotomaB_Area1(StageEventState *state);
void UpdateKimotomaB_Area2_Story12(StageEventState *state);
void UpdateKimotomaB_Area3_Story12(StageEventState *state);
void UpdateKimotomaB_Area4_Story12(StageEventState *state);
void UpdateBola_MandaRuinsA_Variant1(Actor *self);

/* 0x800F0514 */
StageAreaUpdate g_kimotomaBAreaUpdatesStory12[] = {
    UpdateKimotomaB_Area0,         UpdateKimotomaB_Area1,         UpdateKimotomaB_Area2_Story12,
    UpdateKimotomaB_Area3_Story12, UpdateKimotomaB_Area4_Story12,
};

/* 0x800F0528 */
StageAreaUpdate g_kimotomaBAreaUpdatesStory0To11And13To20[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

void UpdateJakko_MandaRuins(Actor *self);
void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateVanishingTreasureChest(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateInmii(Actor *self);
void UpdateTarble(Actor *self);
void UpdateMirumijee(Actor *self);
void UpdateFrongel_Variant1(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateSlidingStonePillar(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateRisingPillar(Model *self);

extern ActorFunc g_mandaRuinsABolaSubtypes[];
extern ModelFunc g_mandaRuinsABouncingDebrisSubtypes[];
extern ModelFunc g_mandaRuinsAModelType17Subtypes[];

/* 0x8010635C */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_mandaRuinsAEmptyActorSubtypes[1] = { 0 };

/* 0x80106360 */
ActorFunc g_mandaRuinsAJakkoSubtypes[1] = { UpdateJakko_MandaRuins };

/* 0x80106364 */
ActorFunc g_mandaRuinsAGolbeshSubtypes[1] = { UpdateGolbesh };

/* 0x80106368 */
ActorFunc g_mandaRuinsATreasureChestSubtypes[2] = { UpdateTreasureChest, UpdateVanishingTreasureChest };

/* 0x80106370 */
ActorFunc g_mandaRuinsAKuruguruSubtypes[1] = { UpdateKuruguru };

/* 0x80106374 */
ActorFunc g_mandaRuinsAInmiiSubtypes[1] = { UpdateInmii };

/* 0x80106378 */
ActorFunc g_mandaRuinsATarbleSubtypes[1] = { UpdateTarble };

/* 0x80106388 */
ActorFunc g_mandaRuinsAMirumijeeSubtypes[1] = { UpdateMirumijee };

/* 0x8010638C */
ActorFunc g_mandaRuinsAFrongelSubtypes[1] = { UpdateFrongel_Variant1 };

/* 0x80106390 in DAT/ST12T.BIN */
ActorFunc *g_mandaRuinsAActorTypes[50] = {
    g_mandaRuinsAEmptyActorSubtypes, /* 0x00 */
    0,
    0,                            /* 0x01..0x02 */
    g_mandaRuinsAJakkoSubtypes,   /* 0x03 */
    g_mandaRuinsAGolbeshSubtypes, /* 0x04 */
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
    0,
    0,                                  /* 0x05..0x14 */
    g_mandaRuinsATreasureChestSubtypes, /* 0x15 */
    0,
    0,
    0,                             /* 0x16..0x18 */
    g_mandaRuinsAKuruguruSubtypes, /* 0x19 */
    0,                             /* 0x1A */
    g_mandaRuinsAInmiiSubtypes,    /* 0x1B */
    0,
    0,
    0,
    0,
    0,
    0,                           /* 0x1C..0x21 */
    g_mandaRuinsATarbleSubtypes, /* 0x22 */
    0,                           /* 0x23 */
    g_mandaRuinsABolaSubtypes,   /* 0x24 */
    0,
    0,
    0,
    0,
    0,                              /* 0x25..0x29 */
    g_mandaRuinsAMirumijeeSubtypes, /* 0x2A */
    0,
    0,
    0,
    0,
    0,
    0,                           /* 0x2B..0x30 */
    g_mandaRuinsAFrongelSubtypes /* 0x31 */
};

/* 0x80106458 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_mandaRuinsAEmptyModelSubtypes[1] = { 0 };

/* 0x8010645C */
ModelFunc g_mandaRuinsARisingSmokeSubtypes[1] = { UpdateRisingSmoke };

/* 0x80106464 */
ModelFunc g_mandaRuinsAModelType13Subtypes[1] = {
    UpdateSlidingStonePillar,
};

/* 0x80106474 */
ModelFunc g_mandaRuinsAModelType19Subtypes[1] = {
    UpdateRuinsElevator,
};

/* 0x80106478 */
ModelFunc g_mandaRuinsAModelType29Subtypes[3] = {
    UpdateRisingPillar,
    UpdateRisingPillar,
    UpdateRisingPillar,
};

/* 0x80106484 in DAT/ST12T.BIN */
ModelFunc *g_mandaRuinsAModelTypes[42] = {
    g_mandaRuinsAEmptyModelSubtypes, /* 0x00 */
    0,
    0,                                   /* 0x01..0x02 */
    g_mandaRuinsARisingSmokeSubtypes,    /* 0x03 */
    0,                                   /* 0x04 */
    g_mandaRuinsABouncingDebrisSubtypes, /* 0x05 */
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
    0,                                /* 0x06..0x12 */
    g_mandaRuinsAModelType13Subtypes, /* 0x13 */
    0,
    0,
    0,                                /* 0x14..0x16 */
    g_mandaRuinsAModelType17Subtypes, /* 0x17 */
    0,                                /* 0x18 */
    g_mandaRuinsAModelType19Subtypes, /* 0x19 */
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
    0,                               /* 0x1A..0x28 */
    g_mandaRuinsAModelType29Subtypes /* 0x29 */
};

/* clang-format off */
/* 0x801068F0 */
GroupSpawn g_mandaRuinsASpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -128, -272, 1280, 65344, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -640, -272, 1664,   672, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 },  512, -272, 1664,  1552, 6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 0, 0, { 0, 0, 0, 0 }, -256, -272, 2048, 64800, 7 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106968 */
GroupSpawn g_mandaRuinsASpawnGroup1[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, -3712, -320, -1792, 1024, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, -4480, -320,   256, 3072, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, -3712, -320,  2304, 1024, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, -1920, -192,  3712, 1024, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 },  -128, -192,  3328, 1024, 20 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 },  2304, -192,  3712, 1024, 21 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 },  3968, -192,  3456, 1280, 22 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106A28 */
GroupSpawn g_mandaRuinsASpawnGroup2[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 },  96, -192, -1280, 2048, 40 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -96, -192, -1280, 2048, 41 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106A70 */
GroupSpawn g_mandaRuinsASpawnGroup3[11] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  384, -192,  -128,   512, 32 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -896, -192,  -128, 63920, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  640, -192,   384, 63024, 34 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -896, -192,   640, 64304, 35 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  768, -192,   896,   736, 36 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  128, -192,  -896,  1792, 37 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -192,  -512,  1104, 38 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -256, -192,   256,  1616, 39 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 },   96, -192, -1280,  2048, 40 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 },  -96, -192, -1280,  2048, 41 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106B78 */
GroupSpawn g_mandaRuinsASpawnGroup4[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 1, 0, { 4, 0, 0, 0 },   640, -2064,    0, 3072, 12 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 0, 1, { 0, 0, 0, 0 },  -128, -2304, -896,    0, STAGE_FLAG_MANDA_RUINS_A_JAKKO_1_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 0, 1, { 0, 0, 0, 0 },  1024, -2304, 1152,    0, STAGE_FLAG_MANDA_RUINS_A_JAKKO_2_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 0, 1, { 0, 0, 0, 0 }, -1024, -2304, 1280,    0, STAGE_FLAG_MANDA_RUINS_A_JAKKO_3_DEFEATED },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106BF0 */
GroupSpawn g_mandaRuinsASpawnGroup5[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1620, 64, 4106, 592, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1528, 64, 4322, 1872, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1672, 64, 3786, 63664, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1708, 64, 4466, 65456, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, 1460, 64, 3902, 0, 20 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106C80 */
GroupSpawn g_mandaRuinsASpawnGroup6[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 16, 0, { 0, 0, 0, 0 }, -128, -272, 1280, 65344,  8 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 16, 0, { 0, 0, 0, 0 }, -640, -272, 1664,   672,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 16, 0, { 0, 0, 0, 0 },  512, -272, 1664,  1552, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 0, 16, 0, { 0, 0, 0, 0 }, -256, -272, 2048, 64800, 11 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106CF8 */
GroupSpawn g_mandaRuinsASpawnGroup7[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -192, -1152, 3072, 48 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -192,  -768, 3072, 49 },
    { LIST_END }
};
/* clang-format on */

/* 0x80106D40 in DAT/ST12T.BIN */
GroupSpawn *g_mandaRuinsASpawnGroups[8] = { g_mandaRuinsASpawnGroup0, g_mandaRuinsASpawnGroup1,
                                            g_mandaRuinsASpawnGroup2, g_mandaRuinsASpawnGroup3,
                                            g_mandaRuinsASpawnGroup4, g_mandaRuinsASpawnGroup5,
                                            g_mandaRuinsASpawnGroup6, g_mandaRuinsASpawnGroup7 };

/* clang-format off */
/* 0x80106D60 */
SpawnTrigger g_mandaRuinsAArea0SpawnTriggers[6] = {
    { LIST_END },
    { 0, 0, 0, 0, -1, -7, 2, 1 },
    { 1, 0, 0, 0, -5,  1, 1, 2 },
    { 2, 0, 0, 0, -1,  4, 2, 1 },
    { 3, 0, 0, 0,  4, -3, 1, 2 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106D90 */
SpawnTrigger g_mandaRuinsAArea2SpawnTriggers[3] = {
    { 0, 0, 1, 0,                    -9, -6, 2, 1 },
    { 1, 0, 1, SPAWN_TRIGGER_MIRROR,  7,  4, 2, 1 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106DA8 */
SpawnTrigger g_mandaRuinsAArea4SpawnTriggers[4] = {
    { 0, 0, 7, 0,  3,  6, 2, 1 },
    { 1, 0, 7, 0,  3, -7, 2, 1 },
    { 2, 0, 7, 0, -5, -3, 1, 2 },
    { LIST_END }
};
/* clang-format on */

/* 0x80106DC8 in DAT/ST12T.BIN */
SpawnTrigger *g_mandaRuinsASpawnTriggers[7] = { g_mandaRuinsAArea0SpawnTriggers, g_mandaRuinsAArea0SpawnTriggers,
                                                g_mandaRuinsAArea2SpawnTriggers, g_mandaRuinsAArea0SpawnTriggers,
                                                g_mandaRuinsAArea4SpawnTriggers, g_mandaRuinsAArea0SpawnTriggers,
                                                g_mandaRuinsAArea0SpawnTriggers };

/* clang-format off */
/* 0x80106DE4 */
AreaDoor g_mandaRuinsAArea0Doors[7] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 1, { -2512, -272, 1024, 1024 }, { 3024, -192, 6144, 1024 } },
    { 0x01, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 2, { 0, -272, 2512, 2048 },     { -4096, -192, -3024, 2048 } },
    { 0x02, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 4, { 2512, -272, -1024, 3072 }, { -2512, -192, -1024, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x13, 5, { 2512, -2064, 0, 3072 },    { -2000, -192, 2048, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x13, 6, { -2512, -2064, 0, 1024 },   { 1488, -192, -3072, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x24, 2, { 0, -272, -3072, 2048 },    { 0, -16, 256, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106E8C */
AreaDoor g_mandaRuinsAArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 0, { 3024, -192, 6144, 3072 },   { -2512, -272, 1024, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x13, 0, { -3584, -192, -6144, 2048 }, { -2560, -193, -4608, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106ED4 */
AreaDoor g_mandaRuinsAArea2Doors[3] = {
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 0, { -4096, -192, -3024, 0 }, { 0, -272, 2512, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 3, { 4096, -192, 2096, 0 },   { 0, -192, 1488, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106F1C */
AreaDoor g_mandaRuinsAArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 2, { 0, -192, 1488, 2048 },  { 4096, -192, 2096, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 4, { 0, -192, -1488, 0 }, { 2048, -192, 3536, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106F64 */
AreaDoor g_mandaRuinsAArea4Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 3, { 2048, -192, 3536, 2048 },   { 0, -192, -1488, 2048 } },
    { 0x02, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 0, { -2512, -192, -1024, 1024 }, { 2512, -272, -1024, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 5, { 2048, -192, -3536, 0 },  { 0, -192, 976, 0 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106FC4 */
AreaDoor g_mandaRuinsAArea5Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x12, 4, { 0, -192, 976, 2048 }, { 2048, -192, -3536, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x80106FF4 */
AreaDoor g_mandaRuinsANoDoors[1] = {
    { LIST_END }
};
/* clang-format on */

/* 0x8010700C in DAT/ST12T.BIN */
AreaDoor *g_stageAreaDoors[7] = { g_mandaRuinsAArea0Doors, g_mandaRuinsAArea1Doors, g_mandaRuinsAArea2Doors,
                                  g_mandaRuinsAArea3Doors, g_mandaRuinsAArea4Doors, g_mandaRuinsAArea5Doors,
                                  g_mandaRuinsANoDoors };

void UpdateSpinningArmTrap(Actor *self);
void UpdateBola_Variant0(Actor *self);
void UpdateBola_MandaRuinsB_Variant1(Actor *self);
void UpdateBola_MandaRuinsB_Variant2(Actor *self);
void UpdateFrongel_MandaRuins(Actor *self);
void UpdateSpinningPlatform(Model *self);
void UpdateSpinningBladeTrap(Model *self);
void UpdateEnergyBallShot(SceneObject *self);
void UpdateExplosivePod(SceneObject *self);
void UpdateBolaShot(SceneObject *self);
void UpdateGolbeshStatusSpray(SceneObject *self);
void UpdateAttachedGlow(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateMandaRuinsUnit(Unit *self);
void UpdateAttachedFlame(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust_MandaRuinsB(SmallEntity *self);
void UpdateMandaRuinsBSpawner(SmallEntity *self);
void UpdateBolaShotSpinTrail(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void MandaRuins_CheckEventSceneRequest(StageEventState *state);
void UpdateMandaRuinsB_Area1_Story4(StageEventState *state);
void UpdateMandaRuinsB_Area2(StageEventState *state);
void MandaRuins_CheckEventSceneRequest2(StageEventState *state);
void MandaRuins_CheckEventSceneRequest3(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest8(StageEventState *state);
void UpdateMandaRuinsB_Area6(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest9(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest10(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest11(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest12(StageEventState *state);
void UpdateBola_MandaRuinsB_Variant1(Actor *self);
void UpdateBola_MandaRuinsA_Variant2(Actor *self);
void UpdateRaceHourglass(Model *self);
void UpdateSpinningPlatform_Variant1(Model *self);
void UpdateSpinningPlatform_Variant2(Model *self);
void RunDoorScene6(EventScene *scene);
void UpdateMandaRuinsA_Area0_Story4(StageEventState *state);
void UpdateMandaRuinsA_Area4_Story4(StageEventState *state);
void UpdateMandaRuinsA_Area5_Story4(StageEventState *state);
void MandaRuinsASpawner_Init(SmallEntity *self);
void MandaRuinsASpawner_RunVariant(SmallEntity *self);
void MandaRuinsASpawner_StartWaveByProgress(SmallEntity *self);
void MandaRuinsASpawner_WaitForFirstWaveDefeated(SmallEntity *self);
void SpawnJakkoKind2AtRandomSpots(SmallEntity *self);
void MandaRuinsASpawner_SpawnGroupByAmbushFlag(SmallEntity *self);
void MandaRuinsASpawner_WaitForPlayerPastZ(SmallEntity *self);
void MandaRuinsASpawner_DropMirumijeesAroundPlayer(SmallEntity *self);

/* 0x801034C4 */
ActorFunc g_mandaRuinsBTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x801034CC */
ActorFunc g_mandaRuinsBSpinningArmTrapSubtypes[] = {
    UpdateSpinningArmTrap,
};

/* 0x801034D4 */
ActorFunc g_mandaRuinsBBolaSubtypes[] = {
    UpdateBola_Variant0,
    UpdateBola_MandaRuinsB_Variant1,
    UpdateBola_MandaRuinsB_Variant2,
};

/* 0x801034E4 */
ActorFunc g_mandaRuinsBFrongelSubtypes[] = {
    UpdateFrongel_MandaRuins,
    UpdateFrongel_Variant1,
};

/* 0x801035BC */
ModelFunc g_mandaRuinsBSpinningPlatformSubtypes[] = {
    UpdateSpinningPlatform,
};

/* 0x801035C0 */
ModelFunc g_mandaRuinsBModelType18Subtypes[] = {
    UpdateSpinningBladeTrap,
};

/* 0x80104A24 */
StageAreaUpdate g_mandaRuinsBAreaUpdatesStory4[] = {
    MandaRuins_CheckEventSceneRequest,
    UpdateMandaRuinsB_Area1_Story4,
    UpdateMandaRuinsB_Area2,
    MandaRuins_CheckEventSceneRequest2,
    MandaRuins_CheckEventSceneRequest3,
    MandaRuinsB_CheckEventSceneRequest8,
    UpdateMandaRuinsB_Area6,
    MandaRuinsB_CheckEventSceneRequest9,
    MandaRuinsB_CheckEventSceneRequest10,
    MandaRuinsB_CheckEventSceneRequest11,
    MandaRuinsB_CheckEventSceneRequest12,
};

/* 0x80104A7C */
StageAreaUpdate g_mandaRuinsBAreaUpdatesStory0To3[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x8010637C */
ActorFunc g_mandaRuinsABolaSubtypes[] = {
    UpdateBola_Variant0,
    UpdateBola_MandaRuinsA_Variant1,
    UpdateBola_MandaRuinsA_Variant2,
};

/* 0x80106468 */
ModelFunc g_mandaRuinsAModelType17Subtypes[] = {
    UpdateSpinningPlatform,
    UpdateSpinningPlatform_Variant1,
    UpdateSpinningPlatform_Variant2,
};

void MandaRuinsA_DoNothing(StageEventState *state);

/* 0x8010755C */
StageAreaUpdate g_mandaRuinsAAreaUpdatesStory4[] = {
    UpdateMandaRuinsA_Area0_Story4,
    MandaRuins_CheckEventSceneRequest,
    MandaRuins_CheckEventSceneRequest2,
    MandaRuins_CheckEventSceneRequest3,
    UpdateMandaRuinsA_Area4_Story4,
    UpdateMandaRuinsA_Area5_Story4,
    MandaRuinsA_DoNothing,
};

/* 0x80108230 */
SmallEntityFunc g_mandaRuinsASpawnerStates[] = {
    MandaRuinsASpawner_Init,
    MandaRuinsASpawner_RunVariant,
};

/* 0x80108250 */
SmallEntityFunc g_mandaRuinsASpawnerVariant0Steps[] = {
    MandaRuinsASpawner_StartWaveByProgress,
    MandaRuinsASpawner_WaitForFirstWaveDefeated,
    SpawnJakkoKind2AtRandomSpots,
};

/* 0x801082DC */
SmallEntityFunc g_mandaRuinsASpawnerVariant3Steps[] = {
    MandaRuinsASpawner_SpawnGroupByAmbushFlag,
    MandaRuinsASpawner_WaitForPlayerPastZ,
    MandaRuinsASpawner_DropMirumijeesAroundPlayer,
};

void UpdateMandaRuinsB_Area0(StageEventState *state);
void UpdateMandaRuinsB_Area1_Story5To20(StageEventState *state);
void UpdateMandaRuinsA_Area0_Story5To20(StageEventState *state);
void UpdateMandaRuinsA_Area4_Story5To20(StageEventState *state);
void UpdateMandaRuinsA_Area5_Story5To20(StageEventState *state);

/* 0x8010666C - Manda Ruins A has no background layers or backdrops */
BackgroundLayerSettings **g_stageBackgroundLayers[7] = { 0, 0, 0, 0, 0, 0, 0 };

/* 0x80106688 */
uint32_t *g_stageBackdrops[7] = { 0, 0, 0, 0, 0, 0, 0 };

void UpdateBouncingDebris(Model *self);

/* 0x80106460 */
ModelFunc g_mandaRuinsABouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

void UpdateEnergyBallShot(SceneObject *self);
void UpdateExplosionBlast(SceneObject *self);
void UpdateExplosionBlast_SulphurBottomDeck(SceneObject *self);
void UpdateExplosionBlast_PokteVillage(SceneObject *self);
void UpdateExplosionBlast_PokteCavernsB(SceneObject *self);
void UpdateExplosionBlast_MotherZoneF(SceneObject *self);
void UpdateExplosionBlast_MotherZoneD(SceneObject *self);
void UpdateExplosionBlast_MotherZoneA(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsC(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsA(SceneObject *self);
void UpdateExplosionBlast_KimotomaE(SceneObject *self);
void UpdateExplosionBlast_KimotomaC(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaB(SceneObject *self);
void UpdateExplosionBlast_DefenseAreaA(SceneObject *self);
void UpdateExplosionBlast_AbandonedMine(SceneObject *self);
void UpdateBolaShot(SceneObject *self);
void UpdateGolbeshStatusSpray(SceneObject *self);

/* 0x8010652C */
SceneObjectFunc g_mandaRuinsAObjectTypes[35] = {
    UpdateEnergyBallShot,
    0,
    0,
    UpdateExplosionBlast_MandaRuinsA,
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
    UpdateBolaShot,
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
    0,
    0,
    0,
    0,
    0,
    UpdateGolbeshStatusSpray,
};

void UpdateBlastRing(Unit *self);
void UpdateAttachedGlow(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateMandaRuinsUnit(Unit *self);
void UpdateAttachedFlame(Unit *self);

/* 0x801065B8 */
UnitFunc g_mandaRuinsAUnitTypes[17] = {
    0, 0, 0, UpdateBlastRing,     0, 0, UpdateAttachedGlow, 0, UpdateEnergyBallBurst, 0, 0, 0, UpdateMandaRuinsUnit,
    0, 0, 0, UpdateAttachedFlame,
};

void UpdateSightCheck(SmallEntity *self);
void UpdateMandaRuinsASpawner(SmallEntity *self);
void UpdateGrayParticleBurst(SmallEntity *self);
void UpdateBolaShotSpinTrail(SmallEntity *self);
void UpdateMirumijeeAmbushSpawner(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);

/* 0x801065FC */
SmallEntityFunc g_mandaRuinsASmallTypes[28] = {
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
    UpdateMandaRuinsASpawner,
    0,
    0,
    0,
    0,
    UpdateGrayParticleBurst,
    UpdateBolaShotSpinTrail,
    0,
    UpdateMirumijeeAmbushSpawner,
    0,
    0,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
};

extern EntitySpawn g_mandaRuinsAArea0Entities[];
extern EntitySpawn g_mandaRuinsAArea1Entities[];
extern EntitySpawn g_mandaRuinsANoEntities[];
extern EntitySpawn g_mandaRuinsAArea3Entities[];
extern EntitySpawn g_mandaRuinsAArea4Entities[];
extern EntitySpawn g_mandaRuinsAArea5Entities[];
extern EntitySpawn g_mandaRuinsAArea6Entities[];

/* 0x801068D4 */
EntitySpawn *g_stageAreaEntities[] = {
    g_mandaRuinsAArea0Entities, g_mandaRuinsAArea1Entities, g_mandaRuinsANoEntities,    g_mandaRuinsAArea3Entities,
    g_mandaRuinsAArea4Entities, g_mandaRuinsAArea5Entities, g_mandaRuinsAArea6Entities,
};

void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x80107028 */
EventSceneStepFunc g_mandaRuinsAEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x80107998 */
extern const TreasureChestContents *g_treasureChestContents[1];

void BolaShared_DefeatAndVanish(Actor *self);

/* 0x80107C68 */
ActorFunc g_bolaDefeatUpdates[] = {
    BolaShared_DefeatAndVanish,
};

extern MapItemMarker g_mandaRuinsNoMapMarkers[];
extern MapItemMarker g_mandaRuinsRoom5MapMarkers[];
extern MapItemMarker g_mandaRuinsRoom9MapMarkers[];
extern MapItemMarker g_mandaRuinsRoom13MapMarkers[];
extern MapItemMarker g_mandaRuinsRoom14MapMarkers[];
extern MapItemMarker g_mandaRuinsRoom16MapMarkers[];
extern MapItemMarker g_mandaRuinsRoom19MapMarkers[];

/* 0x80108BCC */
MapItemMarker *g_mandaRuinsMapMarkers[] = {
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsNoMapMarkers,     g_mandaRuinsNoMapMarkers,
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsNoMapMarkers,     g_mandaRuinsRoom5MapMarkers,
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsNoMapMarkers,     g_mandaRuinsNoMapMarkers,
    g_mandaRuinsRoom9MapMarkers, g_mandaRuinsNoMapMarkers,     g_mandaRuinsNoMapMarkers,
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsRoom13MapMarkers, g_mandaRuinsRoom14MapMarkers,
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsRoom16MapMarkers, g_mandaRuinsNoMapMarkers,
    g_mandaRuinsNoMapMarkers,    g_mandaRuinsRoom19MapMarkers, g_mandaRuinsNoMapMarkers,
    g_mandaRuinsNoMapMarkers,
};

/* 0x80108C24 - unused bytes */
uint32_t g_mandaRuinsMapMarkersPadding[2] = { 0, 0 };

/* 0x801070B8 */
MapTileTextures g_stageMapTileTextures = {
    { { 0x40, 0x00, 0x5F, 0x00 }, { 0x60, 0x00, 0x7F, 0x00 }, { 0x80, 0x00, 0x9F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 },
      { 0x80, 0x20, 0x9F, 0x20 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0xA0, 0xC0, 0xBF, 0xC0 }, { 0xC0, 0xC0, 0xDF, 0xC0 },
      { 0xE0, 0xC0, 0xFF, 0xC0 }, { 0x00, 0xE0, 0x1F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xA0, 0x00, 0xBF, 0x00 },
      { 0xC0, 0x00, 0xDF, 0x00 }, { 0xC0, 0xE0, 0xDF, 0xE0 }, { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x14, 0x15, 0x1C, 0x1D },
      { 0x16, 0x17, 0x1E, 0x1F }, { 0x00, 0x01, 0x08, 0x32 }, { 0x14, 0x15, 0x33, 0x20 }, { 0x16, 0x17, 0x21, 0x22 },
      { 0x00, 0x01, 0x23, 0x09 }, { 0x00, 0x31, 0x08, 0x30 }, { 0x24, 0x01, 0xA5, 0x09 }, { 0x00, 0x2F, 0x08, 0x2E },
      { 0x26, 0x01, 0x27, 0x09 }, { 0x00, 0x2D, 0x08, 0x09 }, { 0x2C, 0x2B, 0x18, 0x19 }, { 0x10, 0x11, 0x18, 0x0D },
      { 0x12, 0x13, 0x0E, 0x1B }, { 0x2A, 0x29, 0x1A, 0x1B }, { 0x28, 0x01, 0x08, 0x09 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x80107334 */
PaletteFadeKey g_mandaRuinsAPaletteFade0Keys[3] = {
    { 0xB1, 0x00, 1, 0x00 },
    { 0xFB, 0x00, 30, 0x00 },
    { 0xFC, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80107340 */
PaletteFadeKey g_mandaRuinsAPaletteFade1Keys[3] = {
    { 0xF2, 0x00, 1, 0x00 },
    { 0xF3, 0x00, 30, 0x00 },
    { 0xF4, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x8010734C */
PaletteFadeKey g_mandaRuinsAPaletteFade2Keys[3] = {
    { 0xF5, 0x00, 1, 0x00 },
    { 0xF6, 0x00, 30, 0x00 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80107358 */
PaletteFadeKey g_mandaRuinsAPaletteFade3Keys[3] = {
    { 0xF8, 0x00, 1, 0x00 },
    { 0xF9, 0x00, 30, 0x00 },
    { 0xFA, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80107364 */
StagePaletteFade g_mandaRuinsAPaletteFades[4] = {
    { g_mandaRuinsAPaletteFade0Keys, 0 },
    { g_mandaRuinsAPaletteFade1Keys, 0 },
    { g_mandaRuinsAPaletteFade2Keys, 0 },
    { g_mandaRuinsAPaletteFade3Keys, 0 },
};

void MandaRuinsA_CheckEventSceneRequest2(StageEventState *state);
void MandaRuinsA_CheckEventSceneRequest3(StageEventState *state);
void MandaRuinsA_CheckEventSceneRequest(StageEventState *state);
void MandaRuinsA_DoNothing2(StageEventState *state);

/* 0x80107578 */
StageAreaUpdate g_mandaRuinsAAreaUpdatesStory5To20[] = {
    UpdateMandaRuinsA_Area0_Story5To20,
    MandaRuinsA_CheckEventSceneRequest,
    MandaRuinsA_CheckEventSceneRequest2,
    MandaRuinsA_CheckEventSceneRequest3,
    UpdateMandaRuinsA_Area4_Story5To20,
    UpdateMandaRuinsA_Area5_Story5To20,
    MandaRuinsA_DoNothing2,
};

/* 0x80107594 */
StageAreaUpdate g_mandaRuinsAAreaUpdatesStory0To3[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x801075B0 */
StageAreaUpdate *g_mandaRuinsAStageAreaUpdates[] = {
    g_mandaRuinsAAreaUpdatesStory0To3,  g_mandaRuinsAAreaUpdatesStory0To3,  g_mandaRuinsAAreaUpdatesStory0To3,
    g_mandaRuinsAAreaUpdatesStory0To3,  g_mandaRuinsAAreaUpdatesStory4,     g_mandaRuinsAAreaUpdatesStory5To20,
    g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20,
    g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20,
    g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20,
    g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20,
    g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20, g_mandaRuinsAAreaUpdatesStory5To20,
};

/* clang-format off */
/* 0x801066A4 */
EntitySpawn g_mandaRuinsAArea0Entities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -273, -3072, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 1, 0, 0, 0 }, 0, -272, -3072, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_MANDA_RUINS_A_FIRST_DIGGER_HERE, 0, 4, 0 }, 0, 0, 0, 0x590 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 4, 0, { MESSAGE_MANDA_RUINS_A_CONTROL_PANEL_IN_ROOM, 0, 4, 0 }, -1536, -1, 0, 0x591 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_MANDA_RUINS_A_LOWER_DOOR_OPEN, 0, 4, 0 }, 5, -1, -1, 0x595 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_MANDA_RUINS_A_TOWER_OPEN, 0, 4, 0 }, 1439, -1, -1, 0x598 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80106758 */
EntitySpawn g_mandaRuinsAArea1Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3584, -193, -6144, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, -3584, -192, -6144, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x13, 0, 0, 0, { 3, 0, 0, 0 }, -3712, -800, -4352, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 4, 0, { MESSAGE_MANDA_RUINS_A_TOWER_TRAP, 0, 4, 0 }, -2560, 1462, 0, 0x599 },
    { LIST_END },
};
/* clang-format on */

/* 0x801067D0 */
EntitySpawn g_mandaRuinsANoEntities[1] = {
    { LIST_END },
};

/* 0x801067E4 */
EntitySpawn g_mandaRuinsAArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -193, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x02, 0x0A, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
    { LIST_END },
};

/* clang-format off */
/* 0x80106820 */
EntitySpawn g_mandaRuinsAArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -1, 3072, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 5, 0, { MESSAGE_MANDA_RUINS_A_TWO_CONTROL_PANELS, 0, 4, 0 }, 0, 1459, 512, 0x597 },
    { LIST_END },
};
/* clang-format on */

/* 0x80106870 */
EntitySpawn g_mandaRuinsAArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, -512, 2048 },
    { LIST_END },
};

/* 0x801068AC */
EntitySpawn g_mandaRuinsAArea6Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x80107064 */
AreaCamera g_stageAreaCameras[7] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x801071B8 in DAT/ST12T.BIN */
uint32_t g_stageFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80107238 */
MapRenderSettings g_stageAreaDrawSettings[7] = {
    { { 0x40, 0x40, 0x40 },
      0,
      1536,
      8,
      1,
      { 2048, 1024, 512 },
      32,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      1536,
      8,
      1,
      { 2048, 1024, 512 },
      80,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      1024,
      1024,
      1280,
      384 },
};

#if MML2_REGION_JP
/* 0x80107384 */
MainDiscSegment g_mandaRuinsAVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7352 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#else
/* 0x80107384 */
MainDiscSegment g_mandaRuinsAVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },        { 14, 0, 4696, { { 0, 0, 7432 } } },
    { 14, 0, 0, { { 0x1, 0, 2089 } } },      { 14, 0, 2088, { { 0x1, 0, 5929 } } },
    { 14, 0, 5928, { { 0x1, 0, 13201 } } },  { 14, 0, 13200, { { 0x1, 0, 21289 } } },
    { 14, 0, 0, { { 0x2, 0, 22906 } } },     { 14, 0, 0, { { 0x3, 0, 15275 } } },
    { 14, 0, 15272, { { 0x3, 0, 16259 } } }, { 14, 0, 0, { { 0x4, 0, 10052 } } },
    { 14, 0, 10048, { { 0x4, 0, 19692 } } }, { 14, 0, 0, { { 0x5, 0, 8133 } } },
    { 14, 0, 8128, { { 0x5, 0, 12301 } } },  { 14, 0, 0, { { 0x6, 0, 27438 } } },
    { 14, 0, 0, { { 0x7, 0, 7927 } } },      { 14, 0, 7920, { { 0x7, 0, 9127 } } },
    { 14, 0, 9120, { { 0x7, 0, 10031 } } },  { 14, 0, 10024, { { 0x7, 0, 13135 } } },
    { 14, 0, 13128, { { 0x7, 0, 14775 } } }, { 14, 0, 14768, { { 0x7, 0, 17879 } } },
    { 14, 0, 17872, { { 0x7, 0, 22535 } } }, { 14, 0, 22528, { { 0x7, 0, 25519 } } },
    { 14, 0, 25512, { { 0x7, 0, 26343 } } },
};
#endif

#if MML2_REGION_JP
/* 0x8010743C */
MainDiscSegment g_mandaRuinsAVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1216 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 738 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 612 } } },  { 15, 0, 0, { { 0x85, 0, 805 } } },
    { 15, 0, 0, { { 0x86, 0, 1158 } } }, { 15, 0, 0, { { 0x87, 0, 519 } } },  { 15, 0, 0, { { 0x88, 0, 200 } } },
    { 15, 0, 0, { { 0x89, 0, 2217 } } }, { 15, 0, 0, { { 0x8A, 0, 618 } } },  { 15, 0, 0, { { 0x8B, 0, 1707 } } },
    { 15, 0, 0, { { 0x8C, 0, 620 } } },  { 15, 0, 0, { { 0x8D, 0, 1485 } } }, { 15, 0, 0, { { 0x8E, 0, 302 } } },
    { 15, 0, 0, { { 0x8F, 0, 623 } } },  { 15, 0, 0, { { 0x90, 0, 816 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 562 } } },  { 15, 0, 0, { { 0x93, 0, 755 } } },  { 15, 0, 0, { { 0x94, 0, 1268 } } },
    { 15, 0, 0, { { 0x95, 0, 213 } } },  { 15, 0, 0, { { 0x96, 0, 534 } } },  { 15, 0, 0, { { 0x97, 0, 631 } } },
    { 15, 0, 0, { { 0x98, 0, 376 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 474 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 444 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 543 } } },
};
#else
/* 0x8010743C */
MainDiscSegment g_mandaRuinsAVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1248 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 642 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 292 } } },  { 15, 0, 0, { { 0x85, 0, 581 } } },
    { 15, 0, 0, { { 0x86, 0, 1062 } } }, { 15, 0, 0, { { 0x87, 0, 487 } } },  { 15, 0, 0, { { 0x88, 0, 168 } } },
    { 15, 0, 0, { { 0x89, 0, 1801 } } }, { 15, 0, 0, { { 0x8A, 0, 586 } } },  { 15, 0, 0, { { 0x8B, 0, 1483 } } },
    { 15, 0, 0, { { 0x8C, 0, 524 } } },  { 15, 0, 0, { { 0x8D, 0, 1197 } } }, { 15, 0, 0, { { 0x8E, 0, 270 } } },
    { 15, 0, 0, { { 0x8F, 0, 367 } } },  { 15, 0, 0, { { 0x90, 0, 784 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 466 } } },  { 15, 0, 0, { { 0x93, 0, 691 } } },  { 15, 0, 0, { { 0x94, 0, 1044 } } },
    { 15, 0, 0, { { 0x95, 0, 277 } } },  { 15, 0, 0, { { 0x96, 0, 406 } } },  { 15, 0, 0, { { 0x97, 0, 407 } } },
    { 15, 0, 0, { { 0x98, 0, 344 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 346 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 316 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 447 } } },
};
#endif

/* 0x8010753C */
AreaSignal g_mandaRuinsAAreaSignals[4] = {
    { 0x240020, 0, 0 },
    { 0x310020, 0, 0 },
    { 0x32A0020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80107738 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x8010827C */
SpawnSpot g_mandaRuinsAInmiiSpots0[4] = {
    { 1664, 64, 3488, 2048 },
    { 1408, 64, 3488, 2048 },
    { 1664, 64, 5728, 0 },
    { 1408, 64, 5728, 0 },
};

/* 0x8010829C */
SpawnSpot g_mandaRuinsAInmiiSpots1[4] = {
    { -1408, 64, -608, 2048 },
    { -1664, 64, -608, 2048 },
    { -1408, 64, 2656, 0 },
    { -1664, 64, 2656, 0 },
};

/* 0x801082BC */
SpawnSpot g_mandaRuinsAInmiiSpots2[4] = {
    { -3456, 64, -4704, 2048 },
    { -3712, 64, -4704, 2048 },
    { -3456, 64, -1440, 0 },
    { -3712, 64, -1440, 0 },
};

/* 0x801082E8 */
int16_t g_mandaRuinsASpawnDistances[16] = {
    16384, 12288, 16384, 16384, 8192, 12288, 16384, 12288, 12288, 16384, 16384, 12288, 12288, 16384, 12288, 16384,
};

/* 0x80108408 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80108428 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80108450 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80108478 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x801084A0 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x8010888C */
EntitySpawn g_mandaRuinsEvent0FSpawn1[1] = {
    { 0x43, 0, SPAWN_MODEL, 0x08, 0x29, 0, 0, 0, { 0, 0, 0, 0 }, 256, -128, 256, 0 },
};

/* 0x801088A0 */
EntitySpawn g_mandaRuinsEvent0FSpawn2[1] = {
    { 0x43, 1, SPAWN_MODEL, 0x08, 0x29, 0, 1, 0, { 0, 0, 0, 0 }, 1232, -832, 256, 0 },
};

/* 0x801088B4 */
EntitySpawn g_mandaRuinsEvent0FSpawn3[1] = {
    { 0x43, 2, SPAWN_MODEL, 0x08, 0x29, 0, 2, 0, { 0, 0, 0, 0 }, -720, -832, 256, 0 },
};

/* 0x80108B3C */
MapItemMarker g_mandaRuinsNoMapMarkers[1] = {
    { MAP_MARKERS_END },
};

/* 0x80108B44 */
MapItemMarker g_mandaRuinsRoom5MapMarkers[2] = {
    { 0x3E4, 0, 0, -512 },
    { MAP_MARKERS_END },
};

/* 0x80108B54 */
MapItemMarker g_mandaRuinsRoom9MapMarkers[3] = {
    { 0x282, 0, 1152, -384 },
    { 0x283, 0, -1152, -384 },
    { MAP_MARKERS_END },
};

/* 0x80108B6C */
MapItemMarker g_mandaRuinsRoom13MapMarkers[4] = {
    { 0x285, 0, -896, -768 },
    { 0x284, 0, -896, 0 },
    { 0x286, 0, -896, 640 },
    { MAP_MARKERS_END },
};

/* 0x80108B8C */
MapItemMarker g_mandaRuinsRoom14MapMarkers[3] = {
    { 0x287, 0, -512, -896 },
    { 0x288, 0, -512, 1024 },
    { MAP_MARKERS_END },
};

/* 0x80108BA4 */
MapItemMarker g_mandaRuinsRoom16MapMarkers[2] = {
    { 0x289, 0, 512, 896 },
    { MAP_MARKERS_END },
};

/* 0x80108BB4 */
MapItemMarker g_mandaRuinsRoom19MapMarkers[3] = {
    { 0x280, 0, -1792, 512 },
    { 0x281, 0, -1024, 1024 },
    { MAP_MARKERS_END },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_manda_ruins_a_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_bolaDefeatUpdates, sizeof(g_bolaDefeatUpdates)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAActorTypes, sizeof(g_mandaRuinsAActorTypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea0Doors, sizeof(g_mandaRuinsAArea0Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea0Entities, sizeof(g_mandaRuinsAArea0Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea0SpawnTriggers, sizeof(g_mandaRuinsAArea0SpawnTriggers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea1Doors, sizeof(g_mandaRuinsAArea1Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea1Entities, sizeof(g_mandaRuinsAArea1Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea2Doors, sizeof(g_mandaRuinsAArea2Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea2SpawnTriggers, sizeof(g_mandaRuinsAArea2SpawnTriggers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea3Doors, sizeof(g_mandaRuinsAArea3Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea3Entities, sizeof(g_mandaRuinsAArea3Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea4Doors, sizeof(g_mandaRuinsAArea4Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea4Entities, sizeof(g_mandaRuinsAArea4Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea4SpawnTriggers, sizeof(g_mandaRuinsAArea4SpawnTriggers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea5Doors, sizeof(g_mandaRuinsAArea5Doors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea5Entities, sizeof(g_mandaRuinsAArea5Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAArea6Entities, sizeof(g_mandaRuinsAArea6Entities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAAreaSignals, sizeof(g_mandaRuinsAAreaSignals)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAAreaUpdatesStory0To3, sizeof(g_mandaRuinsAAreaUpdatesStory0To3)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAAreaUpdatesStory4, sizeof(g_mandaRuinsAAreaUpdatesStory4)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAAreaUpdatesStory5To20, sizeof(g_mandaRuinsAAreaUpdatesStory5To20)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsABolaSubtypes, sizeof(g_mandaRuinsABolaSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsABouncingDebrisSubtypes, sizeof(g_mandaRuinsABouncingDebrisSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAEmptyActorSubtypes, sizeof(g_mandaRuinsAEmptyActorSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAEmptyModelSubtypes, sizeof(g_mandaRuinsAEmptyModelSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAEventScenes, sizeof(g_mandaRuinsAEventScenes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAFrongelSubtypes, sizeof(g_mandaRuinsAFrongelSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAGolbeshSubtypes, sizeof(g_mandaRuinsAGolbeshSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAInmiiSpots0, sizeof(g_mandaRuinsAInmiiSpots0)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAInmiiSpots1, sizeof(g_mandaRuinsAInmiiSpots1)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAInmiiSpots2, sizeof(g_mandaRuinsAInmiiSpots2)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAInmiiSubtypes, sizeof(g_mandaRuinsAInmiiSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAJakkoSubtypes, sizeof(g_mandaRuinsAJakkoSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAKuruguruSubtypes, sizeof(g_mandaRuinsAKuruguruSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAMirumijeeSubtypes, sizeof(g_mandaRuinsAMirumijeeSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAModelType13Subtypes, sizeof(g_mandaRuinsAModelType13Subtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAModelType17Subtypes, sizeof(g_mandaRuinsAModelType17Subtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAModelType19Subtypes, sizeof(g_mandaRuinsAModelType19Subtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAModelType29Subtypes, sizeof(g_mandaRuinsAModelType29Subtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAModelTypes, sizeof(g_mandaRuinsAModelTypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsANoDoors, sizeof(g_mandaRuinsANoDoors)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsANoEntities, sizeof(g_mandaRuinsANoEntities)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAObjectTypes, sizeof(g_mandaRuinsAObjectTypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAPaletteFade0Keys, sizeof(g_mandaRuinsAPaletteFade0Keys)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAPaletteFade1Keys, sizeof(g_mandaRuinsAPaletteFade1Keys)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAPaletteFade2Keys, sizeof(g_mandaRuinsAPaletteFade2Keys)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAPaletteFade3Keys, sizeof(g_mandaRuinsAPaletteFade3Keys)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAPaletteFades, sizeof(g_mandaRuinsAPaletteFades)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsARisingSmokeSubtypes, sizeof(g_mandaRuinsARisingSmokeSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASmallTypes, sizeof(g_mandaRuinsASmallTypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnDistances, sizeof(g_mandaRuinsASpawnDistances)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup0, sizeof(g_mandaRuinsASpawnGroup0)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup1, sizeof(g_mandaRuinsASpawnGroup1)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup2, sizeof(g_mandaRuinsASpawnGroup2)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup3, sizeof(g_mandaRuinsASpawnGroup3)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup4, sizeof(g_mandaRuinsASpawnGroup4)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup5, sizeof(g_mandaRuinsASpawnGroup5)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup6, sizeof(g_mandaRuinsASpawnGroup6)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroup7, sizeof(g_mandaRuinsASpawnGroup7)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnGroups, sizeof(g_mandaRuinsASpawnGroups)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnTriggers, sizeof(g_mandaRuinsASpawnTriggers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnerStates, sizeof(g_mandaRuinsASpawnerStates)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnerVariant0Steps, sizeof(g_mandaRuinsASpawnerVariant0Steps)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsASpawnerVariant3Steps, sizeof(g_mandaRuinsASpawnerVariant3Steps)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAStageAreaUpdates, sizeof(g_mandaRuinsAStageAreaUpdates)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsATarbleSubtypes, sizeof(g_mandaRuinsATarbleSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsATreasureChestSubtypes, sizeof(g_mandaRuinsATreasureChestSubtypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAUnitTypes, sizeof(g_mandaRuinsAUnitTypes)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAVoiceClips, sizeof(g_mandaRuinsAVoiceClips)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsAVoiceClipsHigh, sizeof(g_mandaRuinsAVoiceClipsHigh)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsEvent0FSpawn1, sizeof(g_mandaRuinsEvent0FSpawn1)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsEvent0FSpawn2, sizeof(g_mandaRuinsEvent0FSpawn2)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsEvent0FSpawn3, sizeof(g_mandaRuinsEvent0FSpawn3)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsMapMarkers, sizeof(g_mandaRuinsMapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsMapMarkersPadding, sizeof(g_mandaRuinsMapMarkersPadding)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsNoMapMarkers, sizeof(g_mandaRuinsNoMapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom13MapMarkers, sizeof(g_mandaRuinsRoom13MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom14MapMarkers, sizeof(g_mandaRuinsRoom14MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom16MapMarkers, sizeof(g_mandaRuinsRoom16MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom19MapMarkers, sizeof(g_mandaRuinsRoom19MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom5MapMarkers, sizeof(g_mandaRuinsRoom5MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_mandaRuinsRoom9MapMarkers, sizeof(g_mandaRuinsRoom9MapMarkers)},
    {"DAT/ST12T.BIN", (void *)&g_stageAreaCameras, sizeof(g_stageAreaCameras)},
    {"DAT/ST12T.BIN", (void *)&g_stageAreaDoors, sizeof(g_stageAreaDoors)},
    {"DAT/ST12T.BIN", (void *)&g_stageAreaDrawSettings, sizeof(g_stageAreaDrawSettings)},
    {"DAT/ST12T.BIN", (void *)&g_stageAreaEntities, sizeof(g_stageAreaEntities)},
    {"DAT/ST12T.BIN", (void *)&g_stageBackdrops, sizeof(g_stageBackdrops)},
    {"DAT/ST12T.BIN", (void *)&g_stageBackgroundLayers, sizeof(g_stageBackgroundLayers)},
    {"DAT/ST12T.BIN", (void *)&g_stageFogLevels, sizeof(g_stageFogLevels)},
    {"DAT/ST12T.BIN", (void *)&g_stageMapTileTextures, sizeof(g_stageMapTileTextures)},
    {"DAT/ST13T.BIN", (void *)&g_bolaDefeatUpdates, sizeof(g_bolaDefeatUpdates)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsAGolbeshSubtypes, sizeof(g_mandaRuinsAGolbeshSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsAKuruguruSubtypes, sizeof(g_mandaRuinsAKuruguruSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsAModelType19Subtypes, sizeof(g_mandaRuinsAModelType19Subtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsATarbleSubtypes, sizeof(g_mandaRuinsATarbleSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBAreaUpdatesStory0To3, sizeof(g_mandaRuinsBAreaUpdatesStory0To3)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBAreaUpdatesStory4, sizeof(g_mandaRuinsBAreaUpdatesStory4)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBBolaSubtypes, sizeof(g_mandaRuinsBBolaSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBFrongelSubtypes, sizeof(g_mandaRuinsBFrongelSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBModelType18Subtypes, sizeof(g_mandaRuinsBModelType18Subtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBSpinningArmTrapSubtypes, sizeof(g_mandaRuinsBSpinningArmTrapSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBSpinningPlatformSubtypes, sizeof(g_mandaRuinsBSpinningPlatformSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBTreasureChestSubtypes, sizeof(g_mandaRuinsBTreasureChestSubtypes)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsMapMarkers, sizeof(g_mandaRuinsMapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsNoMapMarkers, sizeof(g_mandaRuinsNoMapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom13MapMarkers, sizeof(g_mandaRuinsRoom13MapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom14MapMarkers, sizeof(g_mandaRuinsRoom14MapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom16MapMarkers, sizeof(g_mandaRuinsRoom16MapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom19MapMarkers, sizeof(g_mandaRuinsRoom19MapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom5MapMarkers, sizeof(g_mandaRuinsRoom5MapMarkers)},
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsRoom9MapMarkers, sizeof(g_mandaRuinsRoom9MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsMapMarkers, sizeof(g_mandaRuinsMapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsNoMapMarkers, sizeof(g_mandaRuinsNoMapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom13MapMarkers, sizeof(g_mandaRuinsRoom13MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom14MapMarkers, sizeof(g_mandaRuinsRoom14MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom16MapMarkers, sizeof(g_mandaRuinsRoom16MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom19MapMarkers, sizeof(g_mandaRuinsRoom19MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom5MapMarkers, sizeof(g_mandaRuinsRoom5MapMarkers)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsRoom9MapMarkers, sizeof(g_mandaRuinsRoom9MapMarkers)},
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaBAreaUpdatesStory0To11And13To20, sizeof(g_kimotomaBAreaUpdatesStory0To11And13To20)},
    {"DAT/ST2AT.BIN", (void *)&g_kimotomaBAreaUpdatesStory12, sizeof(g_kimotomaBAreaUpdatesStory12)},
    {"DAT/ST5CT.BIN", (void *)&g_stageFogLevels, sizeof(g_stageFogLevels)},
    {0},
};
