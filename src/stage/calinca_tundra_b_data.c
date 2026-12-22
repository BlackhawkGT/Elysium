#include "area_camera.h"
#include "area_signal.h"
#include "auto_nav.h"
#include "background_layer_data.h"
#include "calinca_train_functions.h"
#include "callbacks.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateGemeinschaftGlydeCarGlow_CalincaTundraB(Unit *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateExplosionFlash(Unit *self);
void UpdateCalincaTundraBSpawner(SmallEntity *self);
void UpdateSeraSweepingBeam_CalincaTundra(SceneObject *self);
void UpdateEnergyBallShot(SceneObject *self);
void UpdateJakko(Actor *self);
void UpdateHorokko(Actor *self);
void UpdateServbot_CalincaTundra(Actor *self);
void UpdateServbot_CalincaTundra_Variant1(Actor *self);
void UpdateGemeinschaft_CalincaTundra(Actor *self);
void UpdateGemeinschaftGlydeCar_CalincaTundra(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateGlydeMissile_CalincaTundra(Model *self);
void UpdateGemeinschaftEnergyBall(Model *self);
void UpdateLobbedBomb_CalincaTundra(SceneObject *self);
void UpdateGemeinschaftGlydeCarShot(SceneObject *self);
void UpdateAttachedFlame(Unit *self);

/* 0x800FC0FC in DAT/ST0E01T.BIN */
ActorFunc g_calincaTundraBJakkoSubtypes[] = {
    UpdateJakko,
};

/* 0x800FC100 in DAT/ST0E01T.BIN */
ActorFunc g_calincaTundraBHorokkoSubtypes[] = {
    UpdateHorokko,
};

/* 0x800FC104 in DAT/ST0E01T.BIN */
ActorFunc g_calincaTundraBServbotSubtypes[] = {
    UpdateServbot_CalincaTundra,
    UpdateServbot_CalincaTundra_Variant1,
};

/* 0x800FC110 in DAT/ST0E01T.BIN */
ActorFunc g_calincaTundraBGemeinschaftSubtypes[] = {
    UpdateGemeinschaft_CalincaTundra,
};

/* 0x800FC114 in DAT/ST0E01T.BIN */
ActorFunc g_calincaTundraBGemeinschaftGlydeCarSubtypes[] = {
    UpdateGemeinschaftGlydeCar_CalincaTundra,
};

/* 0x800FC31C in DAT/ST0E01T.BIN */
ModelFunc g_calincaTundraBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FC320 in DAT/ST0E01T.BIN */
ModelFunc g_calincaTundraBGlydeMissileSubtypes[] = {
    UpdateGlydeMissile_CalincaTundra,
};

/* 0x800FC324 in DAT/ST0E01T.BIN */
ModelFunc g_calincaTundraBModelType4ESubtypes[] = {
    UpdateCalincaTrain_CalincaTundra,
};

/* 0x800FC32C in DAT/ST0E01T.BIN */
ModelFunc g_calincaTundraBModelType5CSubtypes[] = {
    UpdateGemeinschaftEnergyBall,
};

/* 0x800FC4B0 in DAT/ST0E01T.BIN */
SceneObjectFunc g_calincaTundraBObjectTypes[] = {
    UpdateEnergyBallShot,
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLobbedBomb_CalincaTundra,
    0,
    0,
    0,
    UpdateSeraSweepingBeam_CalincaTundra,
    0,
    0,
    0,
    0,
    0,
    UpdateGemeinschaftGlydeCarShot,
    0,
};

/* 0x800FC570 in DAT/ST0E01T.BIN */
UnitFunc g_calincaTundraBUnitTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateExplosionFlash,
    UpdateEnergyBallBurst,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateAttachedFlame,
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
    UpdateGemeinschaftGlydeCarGlow_CalincaTundraB,
    0,
    0,
    0,
    0,
};

/* 0x800FC5F0 in DAT/ST0E01T.BIN */
SmallEntityFunc g_calincaTundraBSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCalincaTundraBSpawner,
};

void RunEventScene13(EventScene *scene);

/* 0x800FCC28 in DAT/ST0E01T.BIN */
EventSceneStepFunc g_calincaTundraBEventScenes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13,
};

void UpdateExtendingBeam(Model *self);
void CalincaTundraBSpawner_Init(SmallEntity *context);
void CalincaTundraBSpawner_EnableSpawnsWhileXBelow1792(SmallEntity *self);
void CalincaTundraBSpawner_EnableSpawnsWhileXAboveMinus12288(SmallEntity *self);
void CalincaTundraBSpawner_ResetPicksAndEnableWhileXBelow1792(SmallEntity *self);

/* 0x800FC328 in DAT/ST0E01T.BIN */
ModelFunc g_calincaTundraBModelType56Subtypes[] = {
    UpdateExtendingBeam,
};

/* 0x800FD814 in DAT/ST0E01T.BIN */
SmallEntityFunc g_calincaTundraBSpawnerStates[] = {
    CalincaTundraBSpawner_Init,
    CalincaTundraBSpawner_EnableSpawnsWhileXBelow1792,
    CalincaTundraBSpawner_EnableSpawnsWhileXAboveMinus12288,
    CalincaTundraBSpawner_ResetPicksAndEnableWhileXBelow1792,
};

extern ActorFunc g_calbaniaBaseFrontBirdbotSubtypes[];
extern ActorFunc g_stage1F01CalbaniaBaseFrontBirdbotSubtypes[];

/* 0x800FC0F8 in DAT/ST0ET.BIN */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_calincaTundraBEmptyActorSubtypes[1] = { 0 };

/* 0x800FC118 in DAT/ST0E01T.BIN */
ActorFunc *g_calincaTundraBActorTypes[128] = {
    g_calincaTundraBEmptyActorSubtypes, /* 0x00 */
    0,
    0,                               /* 0x01..0x02 */
    g_calincaTundraBJakkoSubtypes,   /* 0x03 */
    0,                               /* 0x04 */
    g_calincaTundraBHorokkoSubtypes, /* 0x05 */
    0,
    0,
    0,
    0,
    0,                               /* 0x06..0x0A */
    g_calincaTundraBServbotSubtypes, /* 0x0B */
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                  /* 0x0C..0x2C */
    g_calbaniaBaseFrontBirdbotSubtypes, /* 0x2D */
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
    0,                                            /* 0x2E..0x79 */
    g_calincaTundraBGemeinschaftSubtypes,         /* 0x7A */
    g_calincaTundraBGemeinschaftGlydeCarSubtypes, /* 0x7B */
    0,
    0,
    0,
    0 /* 0x7C..0x7F */
};

/* 0x800FC318 in DAT/ST0ET.BIN */
/* Unused model type 0 has one null subtype. */
ModelFunc g_calincaTundraBEmptyModelSubtypes[1] = { 0 };

/* 0x800FC330 in DAT/ST0E01T.BIN */
ModelFunc *g_calincaTundraBModelTypes[96] = {
    g_calincaTundraBEmptyModelSubtypes, /* 0x00 */
    0,
    0,                                   /* 0x01..0x02 */
    g_calincaTundraBRisingSmokeSubtypes, /* 0x03 */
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
    0,
    0,
    0,
    0,
    0,
    0,                                    /* 0x04..0x23 */
    g_calincaTundraBGlydeMissileSubtypes, /* 0x24 */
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
    0,                                   /* 0x25..0x4D */
    g_calincaTundraBModelType4ESubtypes, /* 0x4E */
    0,
    0,
    0,
    0,
    0,
    0,
    0,                                   /* 0x4F..0x55 */
    g_calincaTundraBModelType56Subtypes, /* 0x56 */
    0,
    0,
    0,
    0,
    0,                                   /* 0x57..0x5B */
    g_calincaTundraBModelType5CSubtypes, /* 0x5C */
    0,
    0,
    0 /* 0x5D..0x5F */
};

/* clang-format off */
/* 0x800FCB0C in DAT/ST0ET.BIN */
GroupSpawn g_calincaTundraBSpawnGroup0[1] = {
    { LIST_END }
};

/* 0x800FCB24 in DAT/ST0E01T.BIN */
GroupSpawn *g_calincaTundraBSpawnGroups[1] = { g_calincaTundraBSpawnGroup0 };

/* 0x800FCB28 */
SpawnTrigger g_calincaTundraBAreas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800FCB38 in DAT/ST0ET.BIN */
/* 0x800FCB38 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
SpawnTrigger *g_calincaTundraBSpawnTriggers[3] = {
    g_calincaTundraBAreas0To2SpawnTriggers,
    g_calincaTundraBAreas0To2SpawnTriggers,
    g_calincaTundraBAreas0To2SpawnTriggers,
};
/* clang-format on */

/* clang-format off */
/* 0x800FC878 in DAT/ST0ET.BIN */
/* 0x800FC878 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
EncounterEnemy g_calincaTundraBEncounterEnemies[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 0, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 0, 0, { 1, 0, 0, 0 } },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0, 1, 0, { 1, 0, 0, 0 } },
};
/* clang-format on */

/* 0x800FC89C in DAT/ST0ET.BIN */
/* 0x800FC89C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter0Members[4] = { 0, -1, -1, -1 };

/* 0x800FC8A0 in DAT/ST0ET.BIN */
/* 0x800FC8A0 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter1Members[4] = { 0, 0, -1, -1 };

/* 0x800FC8A4 in DAT/ST0ET.BIN */
/* 0x800FC8A4 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter2Members[4] = { 0, 0, 0, -1 };

/* 0x800FC8A8 in DAT/ST0ET.BIN */
/* 0x800FC8A8 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter3Members[4] = { 2, -1, -1, -1 };

/* 0x800FC8AC in DAT/ST0ET.BIN */
/* 0x800FC8AC in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter4Members[4] = { 2, 2, -1, -1 };

/* 0x800FC8B0 in DAT/ST0ET.BIN */
/* 0x800FC8B0 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter5Members[4] = { 2, 2, 2, -1 };

/* 0x800FC8B4 in DAT/ST0ET.BIN */
/* 0x800FC8B4 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter6Members[4] = { 1, -1, -1, -1 };

/* 0x800FC8B8 in DAT/ST0ET.BIN */
/* 0x800FC8B8 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter7Members[4] = { 1, 1, -1, -1 };

/* 0x800FC8BC in DAT/ST0ET.BIN */
/* 0x800FC8BC in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
signed char g_calincaTundraBEncounter8Members[4] = { 1, 1, 1, -1 };

/* clang-format off */
/* 0x800FC8C0 in DAT/ST0ET.BIN */
/* 0x800FC8C0 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
Encounter g_calincaTundraBEncounterList[9] = {
    { g_calincaTundraBEncounter0Members, 0x0000,  800,  800, 90 },
    { g_calincaTundraBEncounter1Members, 0x0000,  800,  800, 90 },
    { g_calincaTundraBEncounter2Members, 0x0000,  800,  800, 90 },
    { g_calincaTundraBEncounter3Members, 0x0010, 2000, 1000, 90 },
    { g_calincaTundraBEncounter4Members, 0x0010, 2000, 1000, 90 },
    { g_calincaTundraBEncounter5Members, 0x0010, 2000, 1000, 90 },
    { g_calincaTundraBEncounter6Members, 0x0011, 2000, 1000, 90 },
    { g_calincaTundraBEncounter7Members, 0x0011, 2000, 1000, 90 },
    { g_calincaTundraBEncounter8Members, 0x0010, 2000, 1000, 90 },
};
/* clang-format on */

/* 0x800FC92C in DAT/ST0ET.BIN */
/* 0x800FC92C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
uint8_t g_calincaTundraBInitialEncounterPicks[32] = { 0 };

/* clang-format off */
/* 0x800FC94C in DAT/ST0ET.BIN */
/* 0x800FC94C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation0Spots[4] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    { -320, 0,  -861, 0 },
    {  576, 0,  -612, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC96C in DAT/ST0ET.BIN */
/* 0x800FC96C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation1Spots[4] = {
    {  -896, 0, -256, 0 },
    {  -768, 0, -512, 0 },
    { -1024, 0, -512, 0 },
    {  -704, 0, -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC98C in DAT/ST0ET.BIN */
/* 0x800FC98C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation2Spots[4] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    { -416, 0, -320, 0 },
    {  160, 0, -256, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC9AC in DAT/ST0ET.BIN */
/* 0x800FC9AC in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation3Spots[4] = {
    {  896, 0, -256, 0 },
    {  768, 0, -512, 0 },
    { 1024, 0, -512, 0 },
    {  704, 0, -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC9CC in DAT/ST0ET.BIN */
/* 0x800FC9CC in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation4Spots[7] = {
    {    0, 0, -1524, 0 },
    { -256, 0, -1102, 0 },
    {  256, 0, -1102, 0 },
    { -428, 0, -1355, 0 },
    {  428, 0, -1355, 0 },
    { -568, 0,  -925, 0 },
    {  568, 0,  -924, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA04 in DAT/ST0ET.BIN */
/* 0x800FCA04 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation7Spots[6] = {
    { 2062, 0,  1074, 3072 },
    { 2386, 0,   514, 3072 },
    { 2707, 0,   -54, 3072 },
    { 2985, 0,  -735, 3072 },
    { 3335, 0, -1481, 3072 },
    { 3777, 0, -2195, FORMATION_LAST | 0x0C00 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA34 in DAT/ST0ET.BIN */
/* 0x800FCA34 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation5Spots[6] = {
    { -2062, 0,  1074, 1024 },
    { -2386, 0,   514, 1024 },
    { -2707, 0,   -54, 1024 },
    { -2985, 0,  -735, 1024 },
    { -3335, 0, -1481, 1024 },
    { -3777, 0, -2195, FORMATION_LAST | 0x0400 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA64 in DAT/ST0ET.BIN */
/* 0x800FCA64 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationSpot g_calincaTundraBFormation6Spots[7] = {
    {    0, 0, 3024, 2048 },
    {  256, 0, 2602, 2048 },
    { -256, 0, 2602, 2048 },
    {  428, 0, 2855, 2048 },
    { -428, 0, 2855, 2048 },
    {  568, 0, 2424, 2048 },
    { -568, 0, 2425, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA9C in DAT/ST0ET.BIN */
/* 0x800FCA9C in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
Formation g_calincaTundraBFormations[8] = {
    { g_calincaTundraBFormation0Spots, 2, 0x0F, 0 },
    { g_calincaTundraBFormation1Spots, 1, 0x14, 0 },
    { g_calincaTundraBFormation2Spots, 3, 0x0F, 0 },
    { g_calincaTundraBFormation3Spots, 1, 0x14, 0 },
    { g_calincaTundraBFormation4Spots, 4, 0x0F, 0 },
    { g_calincaTundraBFormation5Spots, 4, 0x14, 0 },
    { g_calincaTundraBFormation6Spots, 4, 0x0F, 0 },
    { g_calincaTundraBFormation7Spots, 4, 0x14, 0 },
};
/* clang-format on */

/* 0x800FCADC in DAT/ST0ET.BIN */
/* 0x800FCADC in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
FormationRange g_calincaTundraBFormationRanges[2] = { { 0, 1 }, { 1, 1 } };

/* 0x800FCAE0 in DAT/ST0ET.BIN */
/* 0x800FCAE0 in DAT/ST0E01T.BIN, DAT/ST0E02T.BIN and DAT/ST0ET.BIN */
StageEncounters g_calincaTundraBEncounters = { g_calincaTundraBEncounterEnemies, g_calincaTundraBEncounterList,
                                               g_calincaTundraBInitialEncounterPicks, g_calincaTundraBFormations,
                                               g_calincaTundraBFormationRanges };

/* 0x800FCE04 */
MapRenderSettings g_calincaTundraBAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      128,
      { 2560, 1280, 640 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      128,
      { 2560, 1280, 640 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      4,
      0,
      { 2560, 1280, 640 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

/* 0x800FCE70 - unused bytes */
uint32_t g_calincaTundraBAreaDrawSettingsPadding[2] = { 0, 0 };

/* clang-format off */
/* 0x800FC7B8 in DAT/ST0ET.BIN */
EntitySpawn g_calincaTundraBArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -8704, -1, -1280, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,     0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FC7F4 in DAT/ST0ET.BIN */
EntitySpawn g_calincaTundraBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -7680, -1153, 2816, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 1, 0, { 0, 0, 0, 0 },     0,     0,    0,    0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FC830 in DAT/ST0ET.BIN */
EntitySpawn g_calincaTundraBArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -7680, -1153, 2816, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 2, 0, { 0, 0, 0, 0 },     0,     0,    0,    0 },
    { LIST_END }
};
/* clang-format on */

/* 0x800FC86C in DAT/ST0E01T.BIN */
EntitySpawn *g_calincaTundraBAreaEntities[3] = { g_calincaTundraBArea0Entities, g_calincaTundraBArea1Entities,
                                                 g_calincaTundraBArea2Entities };

/* clang-format off */
/* 0x800FCB44 in DAT/ST0ET.BIN */
AreaDoor g_calincaTundraBArea0Doors[3] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x0D, 0, { -9472, -1376, -1280, 1024 }, { 13824, -1, -4864, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0E, 1, { 5376, -1424, 1792, 2048 },   { -16128, -1168, -3840, 2048 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FCB8C in DAT/ST0ET.BIN */
AreaDoor g_calincaTundraBArea1Doors[4] = {
    { 0x00, 0, 0x02, 0, MESSAGE_DOOR_LOCKED, 0x0D, 1, { -11008, -1152, 2816, 1024 },  { 3200, -1505, 5888, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0E, 0, { -16128, -1456, -5376, 0 }, { 5376, -1200, 256, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0E, 2, { 12544, -1920, 4352, 3072 },   { 2816, -1152, 768, 3072 } },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800FCBEC in DAT/ST0ET.BIN */
AreaDoor g_calincaTundraBArea2Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0E, 2, { 2816, -1920, 768, 3072 }, { -2304, -1152, 768, 3072 } },
    { LIST_END }
};

/* 0x800FCC1C in DAT/ST0E01T.BIN */
AreaDoor *g_calincaTundraBAreaDoors[3] = { g_calincaTundraBArea0Doors, g_calincaTundraBArea1Doors,
                                           g_calincaTundraBArea2Doors };

uint32_t g_calincaTundraBAreas0To2Sky[97] = {
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0,
    0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0x00B8B0B0, 0xFFFFFFFF
};

/* 0x800FC7AC in DAT/ST0E01T.BIN */
uint32_t *g_calincaTundraBBackdrops[3] = {
    g_calincaTundraBAreas0To2Sky,
    g_calincaTundraBAreas0To2Sky,
    g_calincaTundraBAreas0To2Sky,
};

/* clang-format on */

extern StageAreaUpdate g_calincaTundraAndIcefieldEmptyAreaUpdates[];
extern StageAreaUpdate g_calincaTundraBAreaScriptsStory15[];

/* 0x800FD078 */
StageAreaUpdate *g_calincaTundraBStageAreaEvents[] = {
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraBAreaScriptsStory15,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_calincaTundraAndIcefieldEmptyAreaUpdates,
    g_calincaTundraAndIcefieldEmptyAreaUpdates,
};

/* 0x800FC61C */
BackgroundLayerSettings **g_calincaTundraBBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800FCAF4 */
AreaSignal g_calincaTundraBAreaSignals[3] = {
    { 0x50020, 0, 0 },
    { 0x7B0020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x800FCC60 */
AreaCamera g_calincaTundraBAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FCC84 */
MapTileTextures g_calincaTundraBMapTileTextures = {
    { { 0x60, 0x00, 0x7F, 0x00 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x00, 0x40, 0x1F, 0x40 }, { 0x20, 0x40, 0x3F, 0x40 },
      { 0x40, 0x40, 0x5F, 0x40 }, { 0x40, 0x60, 0x5F, 0x60 }, { 0x00, 0x60, 0x1F, 0x60 }, { 0x20, 0x60, 0x3F, 0x60 },
      { 0xE0, 0x60, 0xFF, 0x60 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xC0, 0x80, 0xDF, 0x80 },
      { 0xA0, 0x60, 0xBF, 0x60 }, { 0x40, 0xC0, 0x5F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 }, { 0x80, 0xC0, 0x9F, 0xC0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0xA0, 0xE0, 0xBF, 0xE0 }, { 0xC0, 0xE0, 0xDF, 0xE0 },
      { 0xE0, 0xE0, 0xFF, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0xE0, 0xA0, 0xFF, 0xA0 }, { 0xE0, 0x80, 0xFF, 0x80 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x8A, 0x02, 0x82, 0x0A }, { 0x04, 0x05, 0x0C, 0x0D }, { 0x06, 0x07, 0x0C, 0x0D },
      { 0x04, 0x05, 0x0E, 0x0F }, { 0x00, 0x14, 0x1C, 0x1E }, { 0x15, 0x13, 0x1B, 0x09 }, { 0x15, 0x16, 0x0C, 0x1E },
      { 0x5F, 0x17, 0x1F, 0x17 }, { 0x21, 0x22, 0x29, 0x2A }, { 0x23, 0x24, 0x2B, 0x2C }, { 0x68, 0x60, 0x24, 0x68 },
      { 0x2B, 0x2B, 0x2B, 0x2B }, { 0x30, 0x31, 0x0C, 0x0D }, { 0x04, 0x05, 0x38, 0x39 }, { 0x25, 0x25, 0xA5, 0xA5 },
      { 0xAA, 0xA9, 0xA2, 0xA1 }, { 0x58, 0x08, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x11, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x11, 0x11, 0x11, 0x30 }, { 0x30, 0x31, 0x31, 0x32 }, { 0x32, 0x35, 0x35, 0x35 }, { 0x35, 0x38, 0x35, 0x35 },
      { 0x11, 0x11, 0x36, 0x11 }, { 0x37, 0x36, 0x38, 0x37 }, { 0x35, 0x35, 0x35, 0x35 }, { 0x27, 0x27, 0x27, 0x67 } }
};

/* 0x800FCD84 */
uint32_t g_calincaTundraBAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800FD97C */
int16_t g_glydeMissileTargets[4][4] = {
    { 768, -3392, -768, 0 },
    { 768, -3392, 768, 0 },
    { 0, -3392, -768, 0 },
    { 0, -3392, 768, 0 },
};

/* 0x800FD99C - unused bytes after the missile targets */
uint8_t g_unusedMissileTargetBytes[24] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

#if MML2_REGION_JP
/* 0x800FCE78 */
MainDiscSegment g_calincaTundraBVoiceClipsHigh[61] = {
    { 17, 0, 0, { { 0x80, 0, 960 } } },  { 17, 0, 960, { { 0x80, 0, 1600 } } },
    { 17, 0, 0, { { 0x81, 0, 1665 } } }, { 17, 0, 1664, { { 0x81, 0, 2561 } } },
    { 17, 0, 0, { { 0x82, 0, 1762 } } }, { 17, 0, 1760, { { 0x82, 0, 3746 } } },
    { 17, 0, 0, { { 0x83, 0, 867 } } },  { 17, 0, 864, { { 0x83, 0, 1763 } } },
    { 17, 0, 0, { { 0x84, 0, 1028 } } }, { 17, 0, 1024, { { 0x84, 0, 3876 } } },
    { 17, 0, 0, { { 0x85, 0, 325 } } },  { 17, 0, 320, { { 0x85, 0, 741 } } },
    { 17, 0, 0, { { 0x86, 0, 390 } } },  { 17, 0, 384, { { 0x86, 0, 1798 } } },
    { 17, 0, 0, { { 0x87, 0, 263 } } },  { 17, 0, 256, { { 0x87, 0, 2311 } } },
    { 17, 0, 0, { { 0x88, 0, 1544 } } }, { 17, 0, 1536, { { 0x88, 0, 2568 } } },
    { 17, 0, 0, { { 0x89, 0, 841 } } },  { 17, 0, 832, { { 0x89, 0, 1577 } } },
    { 17, 0, 0, { { 0x8A, 0, 1674 } } }, { 17, 0, 1664, { { 0x8A, 0, 4298 } } },
    { 17, 0, 0, { { 0x8B, 0, 587 } } },  { 17, 0, 576, { { 0x8B, 0, 2763 } } },
    { 17, 0, 0, { { 0x8C, 0, 684 } } },  { 17, 0, 672, { { 0x8C, 0, 1228 } } },
    { 17, 0, 0, { { 0x8D, 0, 525 } } },  { 17, 0, 512, { { 0x8D, 0, 941 } } },
    { 17, 0, 0, { { 0x8E, 0, 526 } } },  { 17, 0, 512, { { 0x8E, 0, 1422 } } },
    { 17, 0, 0, { { 0x8F, 0, 399 } } },  { 17, 0, 384, { { 0x8F, 0, 1039 } } },
    { 17, 0, 0, { { 0x90, 0, 560 } } },  { 17, 0, 544, { { 0x90, 0, 1584 } } },
    { 17, 0, 0, { { 0x91, 0, 369 } } },  { 17, 0, 352, { { 0x91, 0, 625 } } },
    { 17, 0, 0, { { 0x92, 0, 530 } } },  { 17, 0, 512, { { 0x92, 0, 1106 } } },
    { 17, 0, 0, { { 0x93, 0, 403 } } },  { 17, 0, 384, { { 0x93, 0, 947 } } },
    { 17, 0, 0, { { 0x94, 0, 404 } } },  { 17, 0, 384, { { 0x94, 0, 660 } } },
    { 17, 0, 0, { { 0x95, 0, 693 } } },  { 17, 0, 672, { { 0x95, 0, 949 } } },
    { 17, 0, 0, { { 0x96, 0, 150 } } },  { 17, 0, 128, { { 0x96, 0, 758 } } },
    { 17, 0, 0, { { 0x97, 0, 247 } } },  { 17, 0, 224, { { 0x97, 0, 695 } } },
    { 17, 0, 0, { { 0x98, 0, 216 } } },  { 17, 0, 192, { { 0x98, 0, 1368 } } },
    { 17, 0, 0, { { 0x99, 0, 409 } } },  { 17, 0, 384, { { 0x99, 0, 1337 } } },
    { 17, 0, 0, { { 0x9A, 0, 218 } } },  { 17, 0, 192, { { 0x9A, 0, 730 } } },
    { 17, 0, 0, { { 0x9B, 0, 571 } } },  { 17, 0, 544, { { 0x9B, 0, 3067 } } },
    { 17, 0, 0, { { 0x9C, 0, 316 } } },  { 17, 0, 288, { { 0x9C, 0, 924 } } },
    { 17, 0, 0, { { 0x9D, 0, 253 } } },  { 17, 0, 224, { { 0x9D, 0, 541 } } },
    { 17, 0, 0, { { 0x9E, 0, 286 } } },
};
#else
/* 0x800FCE78 */
MainDiscSegment g_calincaTundraBVoiceClipsHigh[61] = {
    { 17, 0, 0, { { 0x80, 0, 704 } } },  { 17, 0, 704, { { 0x80, 0, 1312 } } },
    { 17, 0, 0, { { 0x81, 0, 1217 } } }, { 17, 0, 1216, { { 0x81, 0, 1825 } } },
    { 17, 0, 0, { { 0x82, 0, 1730 } } }, { 17, 0, 1728, { { 0x82, 0, 3362 } } },
    { 17, 0, 0, { { 0x83, 0, 771 } } },  { 17, 0, 768, { { 0x83, 0, 1635 } } },
    { 17, 0, 0, { { 0x84, 0, 996 } } },  { 17, 0, 992, { { 0x84, 0, 3588 } } },
    { 17, 0, 0, { { 0x85, 0, 325 } } },  { 17, 0, 320, { { 0x85, 0, 645 } } },
    { 17, 0, 0, { { 0x86, 0, 358 } } },  { 17, 0, 352, { { 0x86, 0, 1766 } } },
    { 17, 0, 0, { { 0x87, 0, 263 } } },  { 17, 0, 256, { { 0x87, 0, 1799 } } },
    { 17, 0, 0, { { 0x88, 0, 1096 } } }, { 17, 0, 1088, { { 0x88, 0, 1896 } } },
    { 17, 0, 0, { { 0x89, 0, 649 } } },  { 17, 0, 640, { { 0x89, 0, 1321 } } },
    { 17, 0, 0, { { 0x8A, 0, 1450 } } }, { 17, 0, 1440, { { 0x8A, 0, 3658 } } },
    { 17, 0, 0, { { 0x8B, 0, 619 } } },  { 17, 0, 608, { { 0x8B, 0, 2283 } } },
    { 17, 0, 0, { { 0x8C, 0, 556 } } },  { 17, 0, 544, { { 0x8C, 0, 1068 } } },
    { 17, 0, 0, { { 0x8D, 0, 461 } } },  { 17, 0, 448, { { 0x8D, 0, 845 } } },
    { 17, 0, 0, { { 0x8E, 0, 526 } } },  { 17, 0, 512, { { 0x8E, 0, 1390 } } },
    { 17, 0, 0, { { 0x8F, 0, 399 } } },  { 17, 0, 384, { { 0x8F, 0, 911 } } },
    { 17, 0, 0, { { 0x90, 0, 464 } } },  { 17, 0, 448, { { 0x90, 0, 1360 } } },
    { 17, 0, 0, { { 0x91, 0, 369 } } },  { 17, 0, 352, { { 0x91, 0, 625 } } },
    { 17, 0, 0, { { 0x92, 0, 434 } } },  { 17, 0, 416, { { 0x92, 0, 914 } } },
    { 17, 0, 0, { { 0x93, 0, 275 } } },  { 17, 0, 256, { { 0x93, 0, 819 } } },
    { 17, 0, 0, { { 0x94, 0, 404 } } },  { 17, 0, 384, { { 0x94, 0, 660 } } },
    { 17, 0, 0, { { 0x95, 0, 693 } } },  { 17, 0, 672, { { 0x95, 0, 949 } } },
    { 17, 0, 0, { { 0x96, 0, 150 } } },  { 17, 0, 128, { { 0x96, 0, 758 } } },
    { 17, 0, 0, { { 0x97, 0, 247 } } },  { 17, 0, 224, { { 0x97, 0, 695 } } },
    { 17, 0, 0, { { 0x98, 0, 216 } } },  { 17, 0, 192, { { 0x98, 0, 1368 } } },
    { 17, 0, 0, { { 0x99, 0, 409 } } },  { 17, 0, 384, { { 0x99, 0, 1337 } } },
    { 17, 0, 0, { { 0x9A, 0, 218 } } },  { 17, 0, 192, { { 0x9A, 0, 730 } } },
    { 17, 0, 0, { { 0x9B, 0, 571 } } },  { 17, 0, 544, { { 0x9B, 0, 3067 } } },
    { 17, 0, 0, { { 0x9C, 0, 316 } } },  { 17, 0, 288, { { 0x9C, 0, 924 } } },
    { 17, 0, 0, { { 0x9D, 0, 253 } } },  { 17, 0, 224, { { 0x9D, 0, 541 } } },
    { 17, 0, 0, { { 0x9E, 0, 286 } } },
};
#endif

/* 0x800FD11C */
AutoNavMarker g_calincaTundraBAutoNavExits[46] = {
    { 0x861F0008, 0, 0 },          { 0x6C200009, 512, -256 },    { 0x6A200009, 512, 256 },
    { 0xA168000D, 0, 0 },          { 0x3622010B, 0, 0 },         { 0x6C1B0009, 0, 992 },
    { 0x6B250009, -388, 0 },       { 0x3822000B, 0, -640 },      { 0x8080002D, 0, 768 },
    { 0x86250008, 584, 0 },        { 0x63290047, 0, -352 },      { 0x80800104, -1504, 16 },
    { 0x80800108, 1952, 1536 },    { 0x80800009, 0, 3328 },      { 0x8080000D, 1536, -2864 },
    { 0x80800008, 0, -8448 },      { 0x8080000A, -1088, -6400 }, { 0x8080010A, -1088, -4864 },
    { 0x8080020A, -3840, -5696 },  { 0x8080030A, -2496, -6912 }, { 0x8080040A, -3136, -6912 },
    { 0x8080000B, 0, 2832 },       { 0x8080000C, 1088, -5888 },  { 0x8080010C, -3136, -768 },
    { 0x8080020C, 2624, 256 },     { 0x80800047, 2560, -3008 },  { 0x8080010D, 6144, -6912 },
    { 0x80800009, -576, -256 },    { 0x80800009, 512, 288 },     { 0x80800009, 0, -7424 },
    { 0x8080010B, 0, 1184 },       { 0x80800009, 448, 0 },       { 0x80800009, -448, 0 },
    { 0x80800008, -11008, -3840 }, { 0x8080000E, 14592, -4864 }, { 0x8080000F, 13056, -2304 },
    { 0x80800009, -1792, 5888 },   { 0x8080010E, 3840, 5888 },   { 0x8080000D, -9472, -1280 },
    { 0x8080010E, 10496, 9984 },   { 0x8080010D, -11008, 2816 }, { 0x8080000E, -30976, -8448 },
    { 0x80800009, 0, -468 },       { 0x80800147, -384, -128 },   { 0x80800247, -384, -128 },
    { 0x63260047, 0, -352 },
};

/* 0x800FD28C */
uint32_t g_calincaTundraBAutoNavTargets[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calinca_tundra_b_data[] = {
    {"DAT/ST0E01T.BIN", &g_calincaTundraBAreaSignals, sizeof(g_calincaTundraBAreaSignals)},
    {"DAT/ST0E01T.BIN", &g_calincaTundraBEncounters, sizeof(g_calincaTundraBEncounters)},
    {"DAT/ST0E02T.BIN", &g_calincaTundraBAreaSignals, sizeof(g_calincaTundraBAreaSignals)},
    {"DAT/ST0E02T.BIN", &g_calincaTundraBEncounters, sizeof(g_calincaTundraBEncounters)},
    {"DAT/ST0ET.BIN", &g_calincaTundraBAreaSignals, sizeof(g_calincaTundraBAreaSignals)},
    {"DAT/ST0ET.BIN", &g_calincaTundraBEncounters, sizeof(g_calincaTundraBEncounters)},
    {0},
};
