#include "background_layer_data.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "cavern_stages.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "miitan_callbacks.h"
#include "player.h"
#include "stage_functions.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"
#include "scene_script.h"

void UpdateGolbesh(Actor *self);
void UpdateFingerii(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateMirumijee(Actor *self);
void UpdateMiroc(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateJuunid(Model *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateGolbeshStatusSpray(SceneObject *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateFingeriiEnergyRing(Unit *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void UpdateGuildRuinsArea0(StageEventState *state);
void GuildRuins_KeepDoorsUnlocked(StageEventState *state);
void GuildRuins_KeepDoorsUnlocked2(StageEventState *state);
void GuildRuins_KeepDoorsUnlocked3(StageEventState *state);
void UpdateGuildRuinsArea4(StageEventState *state);
void GuildRuins_KeepDoorsUnlocked4(StageEventState *state);
void UpdateGuildRuinsArea6(StageEventState *state);
void UpdateGuildRuinsArea7(StageEventState *state);
void GuildRuins_UnlockAllDoors2(StageEventState *state);
void GuildRuins_UnlockAllDoors(StageEventState *state);

/* 0x801006C4 */
ActorFunc g_guildRuinsGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x801006C8 */
ActorFunc g_guildRuinsFingeriiSubtypes[] = {
    UpdateFingerii,
};

/* 0x801006CC */
ActorFunc g_guildRuinsTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x801006D4 */
ActorFunc g_guildRuinsKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x801006D8 */
ActorFunc g_guildRuinsMirumijeeSubtypes[] = {
    UpdateMirumijee,
};

/* 0x801006DC */
ActorFunc g_guildRuinsMirocSubtypes[] = {
    UpdateMiroc,
};

/* 0x80100864 */
ModelFunc g_guildRuinsRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x80100868 */
ModelFunc g_guildRuinsMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x8010086C */
ModelFunc g_guildRuinsBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x80100870 */
ModelFunc g_guildRuinsRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x80100874 */
ModelFunc g_guildRuinsModelType45Subtypes[] = {
    UpdateJuunid,
};

/* 0x801009B8 */
SceneObjectFunc g_guildRuinsObjectTypes[] = {
    0,
    0,
    0,
    0,
    UpdateFingeriiEnergyBall,
    UpdateFlameSpray,
    0,
    UpdateLobbedShot,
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateGolbeshStatusSpray,
};

/* 0x80100A44 */
UnitFunc g_guildRuinsUnitTypes[] = {
    0, 0, 0, 0, UpdateFingeriiChargeArcs, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, UpdateFingeriiEnergyRing, 0, 0,
};

/* 0x80101CEC */
EventSceneStepFunc g_guildRuinsEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x80102078 */
StageAreaUpdate g_guildRuinsLayout1AreaUpdates[] = {
    UpdateGuildRuinsArea0,         GuildRuins_KeepDoorsUnlocked, GuildRuins_KeepDoorsUnlocked2,
    GuildRuins_KeepDoorsUnlocked3, UpdateGuildRuinsArea4,        GuildRuins_KeepDoorsUnlocked4,
    UpdateGuildRuinsArea6,         UpdateGuildRuinsArea7,        GuildRuins_UnlockAllDoors,
};

/* 0x8010209C */
StageAreaUpdate g_guildRuinsLayout2AreaUpdates[] = {
    UpdateGuildRuinsArea0,         GuildRuins_KeepDoorsUnlocked, GuildRuins_KeepDoorsUnlocked2,
    GuildRuins_KeepDoorsUnlocked3, UpdateGuildRuinsArea4,        GuildRuins_KeepDoorsUnlocked4,
    GuildRuins_UnlockAllDoors2,    UpdateGuildRuinsArea7,        GuildRuins_UnlockAllDoors,
};

/* 0x801020C0 */
StageAreaUpdate g_guildRuinsLayout3AreaUpdates[] = {
    UpdateGuildRuinsArea0,         GuildRuins_KeepDoorsUnlocked, GuildRuins_KeepDoorsUnlocked2,
    GuildRuins_KeepDoorsUnlocked3, UpdateGuildRuinsArea4,        GuildRuins_KeepDoorsUnlocked4,
    UpdateGuildRuinsArea6,         UpdateGuildRuinsArea7,        GuildRuins_UnlockAllDoors,
};

extern ActorFunc g_guildRuinsGolbeshSubtypes[];
extern ActorFunc g_guildRuinsFingeriiSubtypes[];
extern ActorFunc g_guildRuinsTreasureChestSubtypes[];
extern ActorFunc g_guildRuinsKuruguruSubtypes[];
extern ActorFunc g_guildRuinsMirumijeeSubtypes[];
extern ActorFunc g_guildRuinsMirocSubtypes[];
extern ModelFunc g_guildRuinsRisingSmokeSubtypes[];
extern ModelFunc g_guildRuinsMiitanSubtypes[];
extern ModelFunc g_guildRuinsRuinsElevatorSubtypes[];
extern ModelFunc g_guildRuinsModelType45Subtypes[];

/* 0x801006C0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_guildRuinsEmptyActorSubtypes[1] = { 0 };

/* 0x801006E0 */
ActorFunc *g_guildRuinsActorTypes[96] = {
    /* 0x00 */ g_guildRuinsEmptyActorSubtypes,
    0,
    0,
    0,
    g_guildRuinsGolbeshSubtypes,
    0,
    0,
    0,
    /* 0x08 */ g_guildRuinsFingeriiSubtypes,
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
    g_guildRuinsTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_guildRuinsKuruguruSubtypes,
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
    g_guildRuinsMirumijeeSubtypes,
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
    0,
    /* 0x50 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_guildRuinsMirocSubtypes,
    0,
    /* 0x58 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x80100860 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_guildRuinsEmptyModelSubtypes[1] = { 0 };

/* 0x80100878 */
ModelFunc *g_guildRuinsModelTypes[80] = {
    /* 0x00 */ g_guildRuinsEmptyModelSubtypes,
    0,
    0,
    g_guildRuinsRisingSmokeSubtypes,
    g_guildRuinsMiitanSubtypes,
    g_guildRuinsBouncingDebrisSubtypes,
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
    g_guildRuinsRuinsElevatorSubtypes,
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
    g_guildRuinsModelType45Subtypes,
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

/* 0x801012FC */
GroupSpawn g_guildRuinsLayout2SpawnGroup1[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x45, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -256, -128, 2048, 9 },
    { LIST_END },
};

/* clang-format off */
/* 0x8010166C */
GroupSpawn g_guildRuinsSpawnGroup0[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  512, 0, 1536,  256, 1 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -768, 0,  512, 3072, 2 }, /* Kuruguru */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL, 0x02, 0x13, 0, 2, 0, { 1, 7, 0, 0 },    0, 0, -512,    0, 0 }, /* spawn group trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801016CC */
GroupSpawn g_guildRuinsSpawnGroup2[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x08, 0, 0, 1, { 0, 0, 0, 1 }, -1536, 0, 640, 0, 17 }, /* Fingerii */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801016FC */
GroupSpawn g_guildRuinsSpawnGroup3[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -2048, 0,  -128, 64512, 33 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -2048, 0,   128,  3072, 34 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0,  -640,  2448, 35 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1408, 0,  -128,     0, 36 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  1024, 0,  -896,  2128, 37 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  1024, 0,  1024, 65184, 38 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  2176, 0,  1024,   352, 39 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  2176, 0, -1152,  1616, 40 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801017D4 */
GroupSpawn g_guildRuinsSpawnGroup4[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  512, 0,  512,   512, 41 }, /* Kuruguru */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, -128, 0,    0, 64944, 42 }, /* Miroc */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, -512, 0, 1664,     0, 43 }, /* Miroc */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x56, 0, 0, 0, { 0, 0, 0, 0 }, 1664, 0, 1280,  1488, 44 }, /* Miroc */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010184C */
GroupSpawn g_guildRuinsSpawnGroup5[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -1024, -512,    0, 0, 49 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -512, 1280, 0, 50 }, /* Miitan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -608, 1792, 0, 51 }, /* Miitan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801018AC */
GroupSpawn g_guildRuinsSpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 1, { 0, 0, 0, 0 }, 0, 0, 0, 1024, 57 }, /* Mimic */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801018DC */
GroupSpawn g_guildRuinsSpawnGroup7[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  768, -608, 1152,     0, 3 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -128, -608,  896, 65360, 4 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -640, -608, 1408, 64944, 5 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  128, -608, 1408,   528, 6 }, /* Mirumijee */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },    0, -608, 1920,   720, 7 }, /* Mirumijee */
    { LIST_END },
};
/* clang-format on */

/* 0x8010196C */
GroupSpawn *g_guildRuinsSpawnGroups[8] = { g_guildRuinsSpawnGroup0, g_guildRuinsLayout2SpawnGroup1,
                                           g_guildRuinsSpawnGroup2, g_guildRuinsSpawnGroup3,
                                           g_guildRuinsSpawnGroup4, g_guildRuinsSpawnGroup5,
                                           g_guildRuinsSpawnGroup6, g_guildRuinsSpawnGroup7 };

extern GroupSpawn g_guildRuinsLayout1SpawnGroup0[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup1[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup2[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup3[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup4[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup5[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup6[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup7[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup8[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup9[];
extern GroupSpawn g_guildRuinsLayout1SpawnGroup10[];

/* 0x80101160 */
SpawnTrigger g_guildRuinsLayout1Area0SpawnTriggers[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x80101168 */
SpawnTrigger g_guildRuinsLayout1Area1SpawnTriggers[4] = {
    { 0, 0, 0, 0, -1, -3, 2, 1 },
    { 1, 0, 0, 0, -3,  1, 1, 2 },
    { 2, 0, 0, 0,  2, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101188 */
SpawnTrigger g_guildRuinsLayout1Area2SpawnTriggers[3] = {
    { 0, 0, 1, 0,  2, -1, 1, 2 },
    { 1, 0, 1, 0, -3, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801011A0 */
SpawnTrigger g_guildRuinsLayout1Area3SpawnTriggers[3] = {
    { 0, 0, 2, 0, -1, -8, 1, 2 },
    { 1, 0, 2, 0,  1,  6, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801011B8 */
SpawnTrigger g_guildRuinsLayout1Area4SpawnTriggers[3] = {
    { 0, 0, 3, 0, -3, -6, 1, 2 },
    { 1, 0, 3, 0,  2, -6, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801011D0 */
SpawnTrigger g_guildRuinsLayout1Area5SpawnTriggers[3] = {
    { 0, 0, 4, 0, -5, -1, 1, 2 },
    { 1, 0, 4, 0,  4, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801011E8 */
SpawnTrigger g_guildRuinsLayout1Area6SpawnTriggers[3] = {
    { 0, 0, 5, 0, -4,  0, 1, 2 },
    { 1, 0, 5, 0,  0, -4, 2, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101200 */
SpawnTrigger g_guildRuinsLayout1Area7SpawnTriggers[3] = {
    { 0, 0, 6, 0, -3,  4, 2, 1 },
    { 1, 0, 6, 0, -5, -5, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101218 */
SpawnTrigger g_guildRuinsLayout1Area8SpawnTriggers[3] = {
    { 0, 0, 8, SPAWN_TRIGGER_MIRROR,  2, -1, 1, 2 },
    { 1, 0, 7,                    0, -3, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

extern GroupSpawn g_guildRuinsLayout2SpawnGroup0[];
extern GroupSpawn g_guildRuinsLayout2SpawnGroup2[];
extern GroupSpawn g_guildRuinsLayout2SpawnGroup3[];
extern GroupSpawn g_guildRuinsLayout2SpawnGroup4[];
extern GroupSpawn g_guildRuinsLayout2SpawnGroup5[];
extern GroupSpawn g_guildRuinsLayout2SpawnGroup6[];

/* clang-format off */
/* 0x801015E8 */
SpawnTrigger g_guildRuinsLayout2Area5SpawnTriggers[3] = {
    { 0, 0, 3, 0, -5, -1, 1, 2 },
    { 1, 0, 3, 0,  4, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101600 */
SpawnTrigger g_guildRuinsLayout2Area6SpawnTriggers[3] = {
    { 0, 0, 4, 0, -4,  0, 1, 2 },
    { 1, 0, 4, 0,  0, -4, 2, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101618 */
SpawnTrigger g_guildRuinsLayout2Area7SpawnTriggers[3] = {
    { 0, 0, 5, SPAWN_TRIGGER_MIRROR, -3,  4, 2, 1 },
    { 1, 0, 5,                    0, -5, -5, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101630 */
SpawnTrigger g_guildRuinsLayout2Area8SpawnTriggers[3] = {
    { 0, 0, 6, 0,  2, -1, 1, 2 },
    { 1, 0, 6, 0, -3, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010198C */
SpawnTrigger g_guildRuinsArea3SpawnTriggers[3] = {
    { 0, 0, 2,                    0, -1, -8, 1, 2 },
    { 1, 0, 2, SPAWN_TRIGGER_MIRROR,  1,  6, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801019A4 */
SpawnTrigger g_guildRuinsArea5SpawnTriggers[3] = {
    { 0, 0, 3, SPAWN_TRIGGER_MIRROR, -5, -1, 1, 2 },
    { 1, 0, 3,                    0,  4, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801019BC */
SpawnTrigger g_guildRuinsArea6SpawnTriggers[3] = {
    { 0, 0, 4, 0, -4,  0, 1, 2 },
    { 1, 0, 4, 0,  0, -4, 2, 1 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801019D4 */
SpawnTrigger g_guildRuinsArea7SpawnTriggers[3] = {
    { 0, 0, 5, SPAWN_TRIGGER_MIRROR, -3,  4, 2, 1 },
    { 1, 0, 5,                    0, -5, -5, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801019EC */
SpawnTrigger g_guildRuinsArea8SpawnTriggers[3] = {
    { 0, 0, 6, 0,  2, -1, 1, 2 },
    { 1, 0, 6, 0, -3, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* 0x80101134 */
GroupSpawn *g_guildRuinsLayout1SpawnGroups[11] = {
    g_guildRuinsLayout1SpawnGroup0, g_guildRuinsLayout1SpawnGroup1,  g_guildRuinsLayout1SpawnGroup2,
    g_guildRuinsLayout1SpawnGroup3, g_guildRuinsLayout1SpawnGroup4,  g_guildRuinsLayout1SpawnGroup5,
    g_guildRuinsLayout1SpawnGroup6, g_guildRuinsLayout1SpawnGroup7,  g_guildRuinsLayout1SpawnGroup8,
    g_guildRuinsLayout1SpawnGroup9, g_guildRuinsLayout1SpawnGroup10,
};

/* 0x80101230 */
SpawnTrigger *g_guildRuinsLayout1SpawnTriggers[9] = {
    g_guildRuinsLayout1Area0SpawnTriggers, g_guildRuinsLayout1Area1SpawnTriggers, g_guildRuinsLayout1Area2SpawnTriggers,
    g_guildRuinsLayout1Area3SpawnTriggers, g_guildRuinsLayout1Area4SpawnTriggers, g_guildRuinsLayout1Area5SpawnTriggers,
    g_guildRuinsLayout1Area6SpawnTriggers, g_guildRuinsLayout1Area7SpawnTriggers, g_guildRuinsLayout1Area8SpawnTriggers,
};

/* 0x801015CC */
GroupSpawn *g_guildRuinsLayout2SpawnGroups[7] = {
    g_guildRuinsLayout2SpawnGroup0, g_guildRuinsLayout2SpawnGroup1, g_guildRuinsLayout2SpawnGroup2,
    g_guildRuinsLayout2SpawnGroup3, g_guildRuinsLayout2SpawnGroup4, g_guildRuinsLayout2SpawnGroup5,
    g_guildRuinsLayout2SpawnGroup6,
};

/* 0x80101648 */
SpawnTrigger *g_guildRuinsLayout2SpawnTriggers[9] = {
    g_guildRuinsLayout1Area0SpawnTriggers, g_guildRuinsLayout1Area1SpawnTriggers, g_guildRuinsLayout1Area2SpawnTriggers,
    g_guildRuinsLayout1Area3SpawnTriggers, g_guildRuinsLayout1Area0SpawnTriggers, g_guildRuinsLayout2Area5SpawnTriggers,
    g_guildRuinsLayout2Area6SpawnTriggers, g_guildRuinsLayout2Area7SpawnTriggers, g_guildRuinsLayout2Area8SpawnTriggers,
};

/* 0x80101A04 */
SpawnTrigger *g_guildRuinsSpawnTriggers[9] = {
    g_guildRuinsLayout1Area0SpawnTriggers, g_guildRuinsLayout1Area1SpawnTriggers, g_guildRuinsLayout1Area2SpawnTriggers,
    g_guildRuinsArea3SpawnTriggers,        g_guildRuinsLayout1Area0SpawnTriggers, g_guildRuinsArea5SpawnTriggers,
    g_guildRuinsArea6SpawnTriggers,        g_guildRuinsArea7SpawnTriggers,        g_guildRuinsArea8SpawnTriggers,
};

/* clang-format off */
/* 0x80101A28 */
AreaDoor g_guildRuinsArea0Doors[3] = {
    { 0x01, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x1B, 1, { 0, 0, -1024, 2048 }, { -352, 0, 384, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 1, { 0, 0, 448, 2048 },   { 0, 0, -1472, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101A70 */
AreaDoor g_guildRuinsArea1Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 0, { 0, 0, -1472, 0 },       { 0, 0, 448, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 2, { -1472, 0, 1024, 1024 }, { 1472, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 8, { 1472, 0, 0, 3072 },     { -1472, 0, 0, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101AD0 */
AreaDoor g_guildRuinsArea2Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 1, { 1472, 0, 0, 3072 },  { -1472, 0, 1024, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 3, { -1472, 0, 0, 1024 }, { -64, 0, -3584, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101B18 */
AreaDoor g_guildRuinsArea3Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 2, { -64, 0, -3584, 3072 }, { -1472, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 4, { 960, 0, 3584, 3072 },  { -1472, 0, -2560, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101B60 */
AreaDoor g_guildRuinsArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 3, { -1472, 0, -2560, 1024 }, { 960, 0, 3584, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 5, { 1472, 0, -2560, 3072 },  { -2496, 0, 0, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101BA8 */
AreaDoor g_guildRuinsArea5Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 4, { -2496, 0, 0, 1024 }, { 1472, 0, -2560, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 6, { 2496, 0, 0, 3072 },  { -1984, 0, 512, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101BF0 */
AreaDoor g_guildRuinsArea6Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 5, { -1984, 0, 512, 1024 }, { 2496, 0, 0, 1024 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 7, { 512, 0, -1984, 0 },    { -1024, 0, 2496, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101C38 */
AreaDoor g_guildRuinsArea7Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 6, { -1024, 0, 2496, 2048 },  { 512, 0, -1984, 2048 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 8, { -2496, 0, -2048, 1024 }, { 1472, 0, 0, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101C80 */
AreaDoor g_guildRuinsArea8Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 7, { 1472, 0, 0, 3072 },  { -2496, 0, -2048, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x4D, 1, { -1472, 0, 0, 1024 }, { 1472, 0, 0, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* 0x80101CC8 */
AreaDoor *g_guildRuinsAreaDoors[9] = { g_guildRuinsArea0Doors, g_guildRuinsArea1Doors, g_guildRuinsArea2Doors,
                                       g_guildRuinsArea3Doors, g_guildRuinsArea4Doors, g_guildRuinsArea5Doors,
                                       g_guildRuinsArea6Doors, g_guildRuinsArea7Doors, g_guildRuinsArea8Doors };

/* clang-format off */
EntitySpawn g_guildRuinsArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 1, 0, 1, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_guildRuinsArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* clang-format off */
EntitySpawn g_guildRuinsArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -896, -1, -256, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_guildRuinsArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1408, -1, 3584, 0 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
EntitySpawn g_guildRuinsArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, 0, -1, -2688, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 33, 0, { 0, 0, 0, 0 }, 0,  0,  2048, 0 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_guildRuinsArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

EntitySpawn g_guildRuinsArea6Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* clang-format off */
EntitySpawn g_guildRuinsArea7Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1, -1920,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 34, 0, { 0, 0, 0, 0 }, 3072,  0, -2048, 1024 }, /* treasure chest */
    { LIST_END },
};
/* clang-format on */

EntitySpawn g_guildRuinsArea8Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x80100CF0 */
EntitySpawn *g_guildRuinsAreaEntities[9] = {
    g_guildRuinsArea0Entities, g_guildRuinsArea1Entities, g_guildRuinsArea2Entities,
    g_guildRuinsArea3Entities, g_guildRuinsArea4Entities, g_guildRuinsArea5Entities,
    g_guildRuinsArea6Entities, g_guildRuinsArea7Entities, g_guildRuinsArea8Entities,
};

void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust(SmallEntity *self);
void UpdateMirumijeeAmbushSpawner(SmallEntity *self);
void TriggerSpawnGroupWhenPlayerCrosses(SmallEntity *callbackSelf);

/* 0x80100A84 */
SmallEntityFunc g_guildRuinsSmallTypes[] = {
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMirumijeeAmbushSpawner,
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
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x8010245C */
extern const TreasureChestContents *g_treasureChestContents[1];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x8010298C */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x80100B04 */
BackgroundLayerSettings **g_guildRuinsBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80100B28 */
uint32_t *g_guildRuinsBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x80100D14 */
GroupSpawn g_guildRuinsLayout1SpawnGroup0[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 },    0, 0, 2048, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 },  768, 0, 2048, 0, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 }, -768, 0, 2048, 0, 3 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100D74 */
GroupSpawn g_guildRuinsLayout1SpawnGroup1[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0, 0,  1024, 1024,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0, 0, -1024, 3072, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -1024, 0,     0, 3072, 10 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100DD4 */
GroupSpawn g_guildRuinsLayout1SpawnGroup2[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 2, { 0, 0, 0, 0 }, -1536,    0, -1024, 0, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -384,  2048, 0, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -384,  2432, 0, 19 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100E34 */
GroupSpawn g_guildRuinsLayout1SpawnGroup3[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, 0, 0, -1536, 0, 25 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100E64 */
GroupSpawn g_guildRuinsLayout1SpawnGroup4[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1664, 0, -896, 2048, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1152, 0,  384,  768, 34 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1664, 0,  896,  512, 35 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  1024, 0, -640, 2128, 36 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  1920, 0, -384, 1376, 37 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  1024, 0,  896, 3232, 38 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 1, { 0, 0, 0, 0 },  1792, 0,  640,  480, 39 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100F24 */
GroupSpawn g_guildRuinsLayout1SpawnGroup5[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 1, { 0, 0, 0, 0 }, 512, 0, 512, 1024, 41 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100F54 */
GroupSpawn g_guildRuinsLayout1SpawnGroup6[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 0, { 0, 0, 0, 0 }, -1024, -512, 0, 0, 49 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100F84 */
GroupSpawn g_guildRuinsLayout1SpawnGroup7[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, 640, 0, 0, 1024, 57 },
    { ENTITY_ACTIVE,                                          0, SPAWN_SMALL, 0x02, 0x13, 0, 0, 0, { 1, 9, 0, 0 },   0, 0, 0,    0,  0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80100FCC */
GroupSpawn g_guildRuinsLayout1SpawnGroup8[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, 640, 0, 0, 1024, 57 },
    { ENTITY_ACTIVE,                                          0, SPAWN_SMALL, 0x02, 0x13, 0, 1, 0, { 1, 9, 0, 0 },   0, 0, 0,    0,  0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101014 */
GroupSpawn g_guildRuinsLayout1SpawnGroup9[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 }, -768, -544, -512,  2000, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 1, 0, 0, 0 }, -768, -544,  512, 64944, 59 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 }, 1024, -544,  640,   464, 60 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },  512, -544, -640,  1232, 61 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },  256, -544, 1024,     0, 62 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801010A4 */
GroupSpawn g_guildRuinsLayout1SpawnGroup10[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },    0, -608,  768,  512, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },  384, -608, 1280,    0, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 }, 1024, -608,  512,  848, 44 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },  256, -608,  128, 2128, 45 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 2, 1, { 0, 0, 0, 0 },  896, -608, 1024,  464, 46 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80101254 */
GroupSpawn g_guildRuinsLayout2SpawnGroup0[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 1, { 0, 0, 0, 0 },    0, 0,  512,     0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 1024, 0,  128,   976, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  768, 0, 1024,   672, 3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -896, 0, 1024, 65024, 4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -896, 0, -256, 64176, 5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  768, 0, -768,  1280, 6 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010132C */
GroupSpawn g_guildRuinsLayout2SpawnGroup2[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -1536,    0, -3584, 64512, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1536,    0, -1280,     0, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1536,    0,  -640,     0, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -512,  -768,     0, 20 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -384,  -128,     0, 21 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -1536,    0,  3584,     0, 22 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801013D4 */
GroupSpawn g_guildRuinsLayout2SpawnGroup3[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 3, 1, { 0, 0, 0, 0 }, -1536, 0,    0, 1024, 33 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  1408, 0, -896, 1792, 34 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  1280, 0, 1024,  256, 35 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  1920, 0,    0, 1024, 36 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010144C */
GroupSpawn g_guildRuinsLayout2SpawnGroup4[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 }, -1024, 0, 2560, 0, 41 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 },     0, 0, 2560, 0, 42 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 },  1024, 0, 2560, 0, 43 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x08, 0, 1, 1, { 0, 0, 0, 1 },  2048, 0, 2560, 0, 44 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801014C4 */
GroupSpawn g_guildRuinsLayout2SpawnGroup5[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 2, { 0, 0, 0, 0 }, -1024, -512,     0,    0, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1280,    0, -1920, 4096, 50 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  -640,    0, -2176, 2048, 51 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -256, -384, -2048, 1024, 52 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010153C */
GroupSpawn g_guildRuinsLayout2SpawnGroup6[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },    0, 0, -512,  1600, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -640, 0,    0,  1232, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0,  640, 64944, 59 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  512, 0,  896,   640, 60 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x2A, 0, 0, 0, { 0, 0, 0, 0 },  768, 0, -640,  1744, 61 },
    { LIST_END },
};
/* clang-format on */

/* 0x80101D28 */
AreaCamera g_guildRuinsAreaCameras[9] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80101D94 */
MapTileTextures g_guildRuinsMapTileTextures = {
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

/* 0x80101E94 */
uint32_t g_guildRuinsFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x80101F14 */
MapRenderSettings g_guildRuinsAreaDrawSettings[9] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4,   1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x80102058 */
AreaSignal g_guildRuinsAreaSignals[4] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x801021FC */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x801024DC */
extern uint8_t g_mimicWakeSteps[8];

/* 0x80102A0C */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80102A2C */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80102A54 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80102A7C */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x80102AA4 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80102AF8 */
uint16_t g_commonMapRoomCells0[8] = {
    514, 517, 522, 524, 528, 530, 532, 0,
};

/* 0x80102B9C */
uint16_t g_commonMapRoomCells2[12] = {
    706, 713, 714, 717, 726, 728, 737, 739, 744, 746, 751, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_guild_ruins_data[] = {
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRoomCells0, sizeof(g_commonMapRoomCells0)},
    {"DAT/ST4AT.BIN", (void *)&g_commonMapRoomCells2, sizeof(g_commonMapRoomCells2)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRoomCells0, sizeof(g_commonMapRoomCells0)},
    {"DAT/ST4DT.BIN", (void *)&g_commonMapRoomCells2, sizeof(g_commonMapRoomCells2)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRoomCells0, sizeof(g_commonMapRoomCells0)},
    {"DAT/ST50T.BIN", (void *)&g_commonMapRoomCells2, sizeof(g_commonMapRoomCells2)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRoomCells0, sizeof(g_commonMapRoomCells0)},
    {"DAT/ST55T.BIN", (void *)&g_commonMapRoomCells2, sizeof(g_commonMapRoomCells2)},
    {0},
};
