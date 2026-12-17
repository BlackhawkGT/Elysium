#include "background_layer_data.h"
#include "area_spawn_scripts.h"
#include "auto_nav.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "icefield_c_area_spawns.h"
#include "object_functions.h"
#include "saul_kada_desert_tables.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "scalar_types.h"
void UpdateYosyonkeCitySpawner(SmallEntity *self);
void UpdateKimotomaD_Area0(StageEventState *state);
void UpdateStage46Area0(StageEventState *state);
void DoNothingForStageArea(StageEventState *state);
void DoNothingForStageArea2(StageEventState *state);
void UpdateStage46Area3(StageEventState *state);
void UpdateStageAreaSpawn(StageEventState *state);
void UpdateStageAreaSpawn_YosyonkeD(StageEventState *state);
void UpdateStageAreaSpawn_SulphurBottomA(StageEventState *state);
void UpdateStageAreaSpawn_PoktePlains(StageEventState *state);
void UpdateStageAreaSpawn_IcefieldC(StageEventState *state);
void UpdateStageAreaSpawn_CalincaTundraA(StageEventState *state);
void UpdateYosyonkeA_JoesLab_Story1To20(StageEventState *state);
void UpdateYosyonkeC_Area1_Story0To1(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawns(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawns_SulphurBottomDock(StageEventState *state);
void UpdateAreaDefault(StageEventState *state);
void UpdateAreaDefault2(StageEventState *state);
void UpdateAreaDefault3(StageEventState *state);
void UpdateTownsperson(Actor *self);
void UpdateTownsperson_YosyonkeVariant1(Actor *self);
void UpdateTownsperson_YosyonkeCityVariant2(Actor *self);
void UpdateTownsperson_YosyonkeCityVariant3(Actor *self);
void UpdateExaminableObject(Model *self);
void UpdateYosyonkeCityProps(Model *self);
void UpdateKickableCan(Model *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCalbaniaPlainsASpawner(SmallEntity *self);
void UpdatePoktePlainsArea0_Story4To20(StageEventState *state);
void UpdatePoktePlains_PokteVillage(StageEventState *state);
void UpdatePoktePlains_DomedRuins_Story4(StageEventState *state);
void RunDoorScene0(EventScene *scene);
void RunDoorScene1(EventScene *scene);
void PlayEventScene4(EventScene *scene);
void RunEventScene13(EventScene *scene);
void UpdateYosyonkeCityArea0_Story0(StageEventState *state);
void UpdateYosyonkeCityArea0_Story1(StageEventState *state);
void UpdateYosyonkeCityArea0_Story2To14(StageEventState *state);
void UpdateYosyonkeCityArea0_Story15(StageEventState *state);
void UpdateYosyonkeCityArea0_Story16(StageEventState *state);
void UpdateYosyonkeA_LandingPad_Story0(StageEventState *state);
void UpdateYosyonkeA_JoesLab_Story0(StageEventState *state);
void UpdateYosyonkeA_LandingPad_Story1To20(StageEventState *state);
void UpdateKimotomaC_Area0(StageEventState *state);
void UpdateKimotomaC_Area1(StageEventState *state);
void UpdateKimotomaC_Area2_Story12(StageEventState *state);
void UpdateKimotomaC_Area3_Story12(StageEventState *state);
void UpdateIcefieldA_Area0_Story1(StageEventState *state);
void UpdateIcefieldA_Area1_Story1(StageEventState *state);
void UpdateIcefieldA_Area0_Story2To20(StageEventState *state);
void UpdateStageAreaFirstAndSecondSpawn(StageEventState *state);
void UpdateIcefieldA_Area1_Story2To20(StageEventState *state);
void UpdateSaulKadaDesert_Oasis(StageEventState *state);
void UpdateStageAreaActors(StageEventState *state);
void UpdateSaulKadaDesertArea1_Story13To20(StageEventState *state);
void UpdateYosyonkeD_JoesRoom_Story2To14(StageEventState *state);
void UpdateIcefieldC_Area1(StageEventState *state);
void UpdateIcefieldC_Area2_Story1(StageEventState *state);
void UpdateCalincaTundraB_Area2(StageEventState *state);
void UpdateKimotomaE_Area0(StageEventState *state);
void UpdateKimotomaE_Area1(StageEventState *state);
void UnlockAllDoors(StageEventState *state);
void UpdateKimotomaF_Area1_Story12(StageEventState *state);
void UpdateKimotomaF_RuinGate_Story12(StageEventState *state);
void KimotomaF_UnlockDoor1(StageEventState *state);
void UpdateKimotomaF_Area1_Story13To20(StageEventState *state);
void UpdateKimotomaF_RuinGate_Story13To20(StageEventState *state);
void UpdateKimotomaF_LandingPad(StageEventState *state);
void KimotomaF_UnlockDoor1_2(StageEventState *state);
void UpdateNinoShipDock_FlyingShipDock_Story6(StageEventState *state);
void UpdateNinoShipDock_FlyingShipDock_Story9(StageEventState *state);
void UpdateAbandonedMineArea0_Story0(StageEventState *state);
void UpdateAbandonedMineArea1(StageEventState *state);
void UpdateAbandonedMineArea8(StageEventState *state);
void UpdateAbandonedMineArea10(StageEventState *state);
void UpdateAbandonedMineArea11_Story0(StageEventState *state);
void UpdateAbandonedMineArea12(StageEventState *state);
void UpdateAbandonedMineArea0_Story1To20(StageEventState *state);
void UpdateAbandonedMineArea11_Story1To20(StageEventState *state);
void MandaRuinsC_UnlockAllDoors6(StageEventState *state);
void MandaRuinsC_UnlockAllDoors7(StageEventState *state);
void UpdateMandaRuinsC_Area2(StageEventState *state);
void UpdateMandaRuinsC_Area3(StageEventState *state);
void UpdateMandaRuinsC_Area4(StageEventState *state);

/* 0x800EA40C */
StageAreaUpdate g_kimotomaDAreaUpdatesStory12[] = {
    UpdateKimotomaD_Area0,
};

/* 0x800EA8C0 */
StageAreaUpdate g_stage46AreaUpdatesStory5To9[] = {
    UpdateStage46Area0,
    DoNothingForStageArea,
    DoNothingForStageArea2,
    UpdateStage46Area3,
};

void UpdateYosyonkeC_Area2_Story0To1(StageEventState *state);

/* 0x800EABA8 */
StageAreaUpdate g_yosyonkeCAreaUpdatesStory0To1[] = {
    UpdateStageAreaSpawn,
    UpdateYosyonkeC_Area1_Story0To1,
    UpdateYosyonkeC_Area2_Story0To1,
};

/* 0x800EB3B8 in DAT/ST23T.BIN */
StageAreaUpdate g_emptySingleAreaUpdates[] = {
    DoNothing,
};

/* 0x800EB3C4 */
StageAreaUpdate g_calbaniaPlainsCAreaScriptsStory17To20[] = {
    UpdateAreaDefault,
};

/* 0x800ECA80 */
StageAreaUpdate g_yosyonkeDAreaUpdatesStory0[] = {
    UpdateStageAreaFirstAndSecondSpawns,
    UpdateAreaDefault2,
    UpdateAreaDefault3,
};

/* 0x800F0590 */
StageAreaUpdate g_calincaTundraAAreaScriptsStory0To14[] = {
    UpdateStageAreaSpawn_CalincaTundraA,
    DoNothingForStageArea,
};

/* 0x800F1A48 */
ActorFunc g_yosyonkeCityTownspersonSubtypes[] = {
    UpdateTownsperson,
    UpdateTownsperson_YosyonkeVariant1,
    UpdateTownsperson_YosyonkeCityVariant2,
    UpdateTownsperson_YosyonkeCityVariant3,
};

/* 0x800F1A5C */
ModelFunc g_yosyonkeCityExaminableObjectSubtypes[] = {
    UpdateExaminableObject,
};

/* 0x800F1A68 */
ModelFunc g_yosyonkeCityModelType4ASubtypes[] = {
    UpdateKickableCan,
};

/* 0x800F1A6C */
ModelFunc g_yosyonkeCityModelType4BSubtypes[] = {
    UpdateToyDuck,
};

/* 0x800F1BBC */
SmallEntityFunc g_yosyonkeCitySmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, UpdateSightCheck, 0, 0, UpdateYosyonkeCitySpawner,
};

/* 0x800F2060 */
StageAreaUpdate g_poktePlainsAreaUpdatesStory4[] = {
    UpdatePoktePlainsArea0_Story4To20,
    UpdatePoktePlains_PokteVillage,
    UpdatePoktePlains_DomedRuins_Story4,
};

/* 0x800F206C */
StageAreaUpdate g_poktePlainsAreaUpdatesStory5To20[] = {
    UpdatePoktePlainsArea0_Story4To20,
    DoNothingForStageArea,
    UpdateStageAreaSpawn_PoktePlains,
};

/* 0x800F20E4 */
EventSceneStepFunc g_yosyonkeCityEventScenes[] = {
    RunDoorScene0, RunDoorScene1, 0, 0, PlayEventScene4, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13,
};

/* 0x800F22CC */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory0[] = {
    UpdateYosyonkeCityArea0_Story0,
};

/* 0x800F22D0 */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory1[] = {
    UpdateYosyonkeCityArea0_Story1,
};

/* 0x800F22D4 in DAT/ST09T.BIN */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory2To14[] = {
    UpdateYosyonkeCityArea0_Story2To14,
};

/* 0x800F22DC */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory16[] = {
    UpdateYosyonkeCityArea0_Story16,
};

/* 0x800F2484 */
StageAreaUpdate g_yosyonkeAAreaUpdatesStory0[] = {
    UpdateYosyonkeA_LandingPad_Story0,
    UpdateYosyonkeA_JoesLab_Story0,
};

/* 0x800F248C */
StageAreaUpdate g_yosyonkeAAreaUpdatesStory1To20[] = {
    UpdateYosyonkeA_LandingPad_Story1To20,
    UpdateYosyonkeA_JoesLab_Story1To20,
    DoNothing,
    DoNothing,
};

/* 0x800F3840 */
StageAreaUpdate g_kimotomaCAreaUpdatesStory12[] = {
    UpdateKimotomaC_Area0,
    UpdateKimotomaC_Area1,
    UpdateKimotomaC_Area2_Story12,
    UpdateKimotomaC_Area3_Story12,
};

/* 0x800F8DB0 in DAT/ST48T.BIN */
/* 0x800F7B28 in DAT/ST1001T.BIN */
StageAreaUpdate g_emptyTwoAreaUpdates[] = {
    DoNothing,
    DoNothing,
};

/* 0x800F7B30 in DAT/ST1001T.BIN */
StageAreaUpdate g_icefieldAAreaUpdatesStory1[] = {
    UpdateIcefieldA_Area0_Story1,
    UpdateIcefieldA_Area1_Story1,
};

/* 0x800F7B38 in DAT/ST1001T.BIN */
StageAreaUpdate g_icefieldAAreaUpdatesStory2To20[] = {
    UpdateIcefieldA_Area0_Story2To20,
    UpdateIcefieldA_Area1_Story2To20,
};

/* 0x800F8DB8 */
StageAreaUpdate g_saulKadaDesertAreaUpdatesStory12[] = {
    UpdateSaulKadaDesert_Oasis,
    UpdateSaulKadaDesertArea1_Story12,
};

/* 0x800F8DC0 */
StageAreaUpdate g_saulKadaDesertAreaUpdatesStory13To20[] = {
    UpdateAreaDefault,
    UpdateSaulKadaDesertArea1_Story13To20,
};

/* 0x800FC310 in DAT/ST1D01T.BIN */
StageAreaUpdate g_icefieldCAreaUpdatesStory1[] = {
    UpdateIcefieldC_Area0,
    UpdateIcefieldC_Area1,
    UpdateIcefieldC_Area2_Story1,
};

/* 0x800FC31C in DAT/ST1D01T.BIN */
StageAreaUpdate g_icefieldCAreaUpdatesStory2To18[] = {
    DoNothingForStageArea,
    DoNothingForStageArea2,
    UpdateStageAreaSpawn_IcefieldC,
};

/* 0x800FD06C in DAT/ST0E01T.BIN */
StageAreaUpdate g_calincaTundraBAreaScriptsStory15[] = {
    DoNothingForStageArea,
    DoNothingForStageArea2,
    UpdateCalincaTundraB_Area2,
};

/* 0x800FDA2C */
StageAreaUpdate g_kimotomaEAreaUpdatesStory12[] = {
    UpdateKimotomaE_Area0,
    UpdateKimotomaE_Area1,
};

/* 0x800FE3A8 in DAT/ST3C01T.BIN */
StageAreaUpdate g_kimotomaFAreaUpdatesStory12[] = {
    UnlockAllDoors,     UpdateKimotomaF_Area1_Story12, UpdateKimotomaF_RuinGate_Story12, UpdateAreaDefault2,
    UpdateAreaDefault3,
};

/* 0x800FE3BC in DAT/ST3C01T.BIN */
StageAreaUpdate g_kimotomaFAreaUpdatesStory13To20[] = {
    KimotomaF_UnlockDoor1,      UpdateKimotomaF_Area1_Story13To20, UpdateKimotomaF_RuinGate_Story13To20,
    UpdateKimotomaF_LandingPad, KimotomaF_UnlockDoor1_2,
};

/* 0x800FEB9C in DAT/ST1703T.BIN */
StageAreaUpdate g_ninoShipDockAreaUpdatesStory6[] = {
    UpdateNinoShipDock_FlyingShipDock_Story6,
    DoNothingForStageArea,
    DoNothingForStageArea,
};

/* 0x800FEBA8 in DAT/ST1703T.BIN */
StageAreaUpdate g_ninoShipDockAreaUpdatesStory7To8[] = {
    UpdateNinoShipDock_FlyingShipDock_Story7To8,
    DoNothingForStageArea,
    DoNothingForStageArea,
};

/* 0x800FEBB4 in DAT/ST1703T.BIN */
StageAreaUpdate g_ninoShipDockAreaUpdatesStory9[] = {
    UpdateNinoShipDock_FlyingShipDock_Story9,
    DoNothingForStageArea,
    DoNothingForStageArea,
};

/* 0x8010088C */
StageAreaUpdate g_abandonedMineAreaScriptsStory0[] = {
    UpdateAbandonedMineArea0_Story0,
    UpdateAbandonedMineArea1,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    UpdateAbandonedMineArea8,
    DoNothing,
    UpdateAbandonedMineArea10,
    UpdateAbandonedMineArea11_Story0,
    UpdateAbandonedMineArea12,
};

/* 0x801008C0 */
StageAreaUpdate g_abandonedMineAreaScriptsStory1To20[] = {
    UpdateAbandonedMineArea0_Story1To20,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    DoNothing,
    UpdateAbandonedMineArea8,
    DoNothing,
    UpdateAbandonedMineArea10,
    UpdateAbandonedMineArea11_Story1To20,
    DoNothing,
};

/* 0x80105E64 */
StageAreaUpdate g_mandaRuinsCAreaUpdatesStory4[] = {
    MandaRuinsC_UnlockAllDoors6, MandaRuinsC_UnlockAllDoors7, UpdateMandaRuinsC_Area2,
    UpdateMandaRuinsC_Area3,     UpdateMandaRuinsC_Area4,
};

/* 0x800FE3D0 in DAT/ST3CT.BIN */
/* 0x80105E8C in DAT/ST14T.BIN */
StageAreaUpdate g_emptyFiveAreaUpdates[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

void UpdateWeatherParticles(Model *self);
void UpdateCalincaTrain_YosyonkeCity(Model *self);
void SpawnRollInYosyonkeCity(SmallEntity *spawner);

/* 0x800F1A64 */
ModelFunc g_yosyonkeCityWeatherParticlesSubtypes[] = {
    UpdateWeatherParticles,
};

/* 0x800F1A70 */
ModelFunc g_yosyonkeCityModelType4ESubtypes[] = {
    UpdateCalincaTrain_YosyonkeCity,
};

/* 0x800F22D8 */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory15[] = {
    UpdateYosyonkeCityArea0_Story15,
};

void SpawnRollInYosyonkeCity(SmallEntity *spawner);
void DoNothingForSmallEntity(SmallEntity *self);

/* 0x800F2CFC */
SmallEntityFunc g_yosyonkeCitySpawnerStates[] = {
    SpawnRollInYosyonkeCity,
    DoNothingForSmallEntity,
};

/* 0x800FC304 in DAT/ST1DT.BIN */
/* 0x800FD060 in DAT/ST0E01T.BIN */
StageAreaUpdate g_calincaTundraAndIcefieldEmptyAreaUpdates[] = {
    DoNothing,
    DoNothing,
    DoNothing,
};

extern ModelFunc g_yosyonkeCityPropsSubtypes[];

/* 0x800F1A58 */
ActorFunc *g_yosyonkeCityActorTypes[1] = {
    g_yosyonkeCityTownspersonSubtypes /* 0x00 */
};

/* 0x800F1A74 */
ModelFunc *g_yosyonkeCityModelTypes[80] = {
    g_yosyonkeCityExaminableObjectSubtypes, /* 0x00 */
    g_yosyonkeCityPropsSubtypes,            /* 0x01 */
    g_yosyonkeCityWeatherParticlesSubtypes, /* 0x02 */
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
    0,                                 /* 0x03..0x49 */
    g_yosyonkeCityModelType4ASubtypes, /* 0x4A */
    g_yosyonkeCityModelType4BSubtypes, /* 0x4B */
    0,
    0,                                 /* 0x4C..0x4D */
    g_yosyonkeCityModelType4ESubtypes, /* 0x4E */
    0                                  /* 0x4F */
};

/* 0x800F1BEC */
uint32_t g_yosyonkeCityArea0Sky[97] = {
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8,
    0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0x00B0A8A8, 0xFFFFFFFF
};

/* 0x800F1D70 in DAT/ST09T.BIN */
uint32_t *g_yosyonkeCityBackdrops[1] = { g_yosyonkeCityArea0Sky };

/* clang-format off */
/* 0x800F1F08 */
GroupSpawn g_yosyonkeCitySpawnGroup0[1] = {
    { LIST_END },
};
/* clang-format on */

/* 0x800F1F20 */
GroupSpawn *g_yosyonkeCitySpawnGroups[1] = { g_yosyonkeCitySpawnGroup0 };

/* 0x800F1F24 */
SpawnTrigger g_yosyonkeCityArea0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* clang-format off */
/* 0x800F1F38 */
WalkRoutePoint g_yosyonkeCityWalkRoute0[4] = {
    { {  1,  3, -1, -1 },  -736, -784 },
    { {  0,  2, -1, -1 }, -1152,  624 },
    { {  1,  3, -1, -1 },   688,  720 },
    { {  0,  3, -1, -1 },  1024, -960 },
};
/* clang-format on */

/* clang-format off */
/* 0x800F1F58 */
WalkRoutePoint g_yosyonkeCityWalkRoute1[9] = {
    { {  1, -1, -1, -1 },   544, -6896 },
    { {  2, -1, -1, -1 },  -256, -6896 },
    { {  3, -1, -1, -1 },  -256, -3792 },
    { {  4, -1, -1, -1 }, -3072, -3728 },
    { {  5, -1, -1, -1 }, -4864, -4864 },
    { {  6, -1, -1, -1 }, -4864, -7424 },
    { {  7, -1, -1, -1 },  2304, -7424 },
    { {  8, -1, -1, -1 },  2368, -4864 },
    { {  0, -1, -1, -1 },   368, -4736 },
};
/* clang-format on */

/* 0x800F1FA0 */
WalkRoutePoint *g_yosyonkeCityWalkRoutes[2] = { g_yosyonkeCityWalkRoute0, g_yosyonkeCityWalkRoute1 };

/* clang-format off */
/* 0x800F1FA8 */
AreaDoor g_yosyonkeCityArea0Doors[13] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0B, 0, { 0, -624, 2832, 2048 },      { 0, -576, -6400, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x08, 0, { 0, -512, -8448, 0 },     { 0, -1, 2560, 0 } },
    { 0x00, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0A, 0, { -1096, -256, -6400, 1024 }, { 384, -1, -256, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0A, 3, { -2488, -256, -6912, 3072 }, { -448, -1, -256, 3072 } },
    { 0x00, 4, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0A, 1, { -1096, -256, -4864, 1024 }, { 384, -1, 256, 1024 } },
    { 0x00, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0A, 2, { -3840, -256, -5704, 0 }, { 0, -1, 864, 0 } },
    { 0x01, 6, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0A, 4, { -3144, -256, -6912, 1024 }, { 384, -1, 288, 1024 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0C, 0, { 1096, -256, -5888, 3072 },  { -256, -1, 0, 3072 } },
    { 0x00, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0C, 1, { -3144, -256, -768, 1024 },  { 336, -1, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0C, 2, { 2632, -256, 256, 3072 },    { -320, -1, 0, 3072 } },
    { 0x00, 0, 0x01, 0, MESSAGE_DOOR_LOCKED, 0x47, 0, { 2560, -256, -3000, 2048 },  { 0, -1, -256, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x0D, 1, { 6144, -256, -6912, 3072 },  { -1024, -1376, 5888, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800F20E0 in DAT/ST09T.BIN */
AreaDoor *g_yosyonkeCityAreaDoors[1] = { g_yosyonkeCityArea0Doors };

void UpdateYosyonkeD_Area0_Story2To14(StageEventState *state);
void UpdateYosyonkeCityArea0_Story17To20(StageEventState *state);
void UpdateNinoShipDock_FlyingShipDock_Story10To20(StageEventState *state);

/* 0x800ECA98 */
StageAreaUpdate g_yosyonkeDAreaUpdatesStory2To14[] = {
    UpdateYosyonkeD_Area0_Story2To14,
    UpdateStageAreaSpawn_YosyonkeD,
    UpdateYosyonkeD_JoesRoom_Story2To14,
};

/* 0x800F1A60 */
ModelFunc g_yosyonkeCityPropsSubtypes[] = {
    UpdateYosyonkeCityProps,
};

/* 0x800F22E0 in DAT/ST09T.BIN */
StageAreaUpdate g_yosyonkeCityAreaUpdatesStory17To20[] = {
    UpdateYosyonkeCityArea0_Story17To20,
    DoNothing,
};

/* 0x800FEBC0 in DAT/ST1703T.BIN */
StageAreaUpdate g_ninoShipDockAreaUpdatesStory10To20[] = {
    UpdateNinoShipDock_FlyingShipDock_Story10To20,
    DoNothingForStageArea,
    DoNothingForStageArea,
};

/* 0x800F1F34 */
SpawnTrigger *g_yosyonkeCitySpawnTriggers[1] = {
    g_yosyonkeCityArea0SpawnTriggers,
};

void UpdateStageAreaSpawnPair(StageEventState *state);
void UpdateSulphurBottomDock_FlyingShipDock(StageEventState *state);
void UpdateSulphurBottomA_Area1_Story14To16(StageEventState *state);

/* 0x800EB3C0 in DAT/ST23T.BIN */
StageAreaUpdate g_calbaniaPlainsCAreaScriptsStory9To16[] = {
    UpdateStageAreaSpawnPair,
};

void UpdateYosyonkeD_Area1_Story15To20(StageEventState *state);
void UpdateYosyonkeD_Area0_Story15To20(StageEventState *state);
void CalincaTundraA_DoNothing(StageEventState *state);
void UpdateYosyonkeD_JoesRoom_Story15To20(StageEventState *state);

/* 0x800ECAA4 */
StageAreaUpdate g_yosyonkeDAreaUpdatesStory15To20[] = {
    UpdateYosyonkeD_Area0_Story15To20,
    UpdateYosyonkeD_Area1_Story15To20,
    UpdateYosyonkeD_JoesRoom_Story15To20,
    DoNothing,
    DoNothing,
    DoNothing,
};

void UpdateCalincaTundraA_Area0_Story16(StageEventState *state);
void UpdateCalincaTundraA_Area0_Story17To20(StageEventState *state);

/* 0x800F05A0 */
StageAreaUpdate g_calincaTundraAAreaScriptsStory16[] = {
    UpdateCalincaTundraA_Area0_Story16,
    CalincaTundraA_DoNothing,
};

/* 0x800F05A8 */
StageAreaUpdate g_calincaTundraAAreaScriptsStory17To20[] = {
    UpdateCalincaTundraA_Area0_Story17To20,
    DoNothingForStageArea2,
    DoNothing,
    DoNothing,
};

/* 0x800FEBCC in DAT/ST1703T.BIN */
StageAreaUpdate g_ninoShipDockAndPoktePlainsEarlyAreaUpdates[] = {
    DoNothing,
    DoNothing,
    DoNothing,
};

/* 0x800F22E8 in DAT/ST09T.BIN */
StageAreaUpdate *g_yosyonkeCityStageAreaEvents[21] = {
    g_yosyonkeCityAreaUpdatesStory0,      g_yosyonkeCityAreaUpdatesStory1,      g_yosyonkeCityAreaUpdatesStory2To14,
    g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,
    g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,
    g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,
    g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,  g_yosyonkeCityAreaUpdatesStory2To14,
    g_yosyonkeCityAreaUpdatesStory15,     g_yosyonkeCityAreaUpdatesStory16,     g_yosyonkeCityAreaUpdatesStory17To20,
    g_yosyonkeCityAreaUpdatesStory17To20, g_yosyonkeCityAreaUpdatesStory17To20, g_yosyonkeCityAreaUpdatesStory17To20,
};

/* clang-format off */
/* 0x800F1D74 */
EntitySpawn g_yosyonkeCityArea0Entities[20] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },        0,  -1, -7680, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0, 0, 0, { 0, 0, 0, 0 },    -2688,   0, -1152, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0, 2, 0, { 0, 0, 0, 0 },        0, -96,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0, 3, 0, { 0, 0, 0, 0 },        0, -96,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0, 4, 0, { 0, 0, 0, 0 },        0, -96,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x01, 0, 5, 0, { 0, 0, 0, 0 },     -384,   0, -6400,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x00, 0, 0, 0, { 15, 0, 132, 0 }, -2048,   0, -4048, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x00, 0, 0, 0, { 17, 0, 133, 0 },  4144,   0,   256, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 6, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 7, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 9, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x00, 0x02, 0, 1, 0, { 8, 8, 0, 32 },       0,  -1,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x4A, 0, 0, 0, { 0, 0, 0, 0 },    -2816,   0, -3328,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x4A, 0, 1, 0, { 0, 0, 0, 0 },     5120,   0,  -256,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_MODEL,  0x02, 0x4B, 0, 0, 0, { 0, 0, 0, 0 },     4608,   0, -2304,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },        0,   0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800F1F04 */
EntitySpawn *g_yosyonkeCityAreaEntities[1] = {
    g_yosyonkeCityArea0Entities,
};

/* 0x800F1BB4 */
SceneObjectFunc g_yosyonkeCityObjectTypes[1] = { 0 };

/* 0x800F1BB8 */
UnitFunc g_yosyonkeCityUnitTypes[1] = { 0 };

/* 0x800F1BE8 */
BackgroundLayerSettings **g_yosyonkeCityBackgroundLayers[] = {
    0,
};

/* 0x800F211C */
AreaCamera g_yosyonkeCityAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F2128 */
MapTileTextures g_yosyonkeCityMapTileTextures = {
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

/* 0x800F2228 */
uint32_t g_yosyonkeCityFogLevels[32] = {
    0, 0, 1, 1, 2, 2, 3, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800F22A8 */
MapRenderSettings g_yosyonkeCityAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 1536, 768, 384 }, 48, { 1536, 768, 384 }, 0, 1, 0, 0, 512, 512, 1536, 256 },
};
/* clang-format on */

/* 0x800F238C */
AutoNavMarker g_yosyonkeCityAutoNavExits[46] = {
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

/* 0x800F24FC */
uint32_t g_yosyonkeCityAutoNavAreas[24] = {
    0x1000104, 0x101000A, 0x102010A, 0x103000F, 0x104002D, 0x105020A, 0x106000C, 0x207010B,
    0x1090108, 0x10A0247, 0x40B1008, 0xC0F1009, 0x11B130A, 0x11C140A, 0x21D100B, 0x11F110C,
    0x120120C, 0x321100D, 0x224110D, 0x226100E, 0x228110E, 0x32A1047, 0x12D1147, 0x780FFFF,
};

/* 0x800F2D7C */
extern signed char g_quadrantDirections[5];

/* 0x800F2D81 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_yosyonke_city_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_yosyonkeAAreaUpdatesStory0, sizeof(g_yosyonkeAAreaUpdatesStory0)},
    {"DAT/ST08T.BIN", (void *)&g_yosyonkeAAreaUpdatesStory1To20, sizeof(g_yosyonkeAAreaUpdatesStory1To20)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityActorTypes, sizeof(g_yosyonkeCityActorTypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityArea0Doors, sizeof(g_yosyonkeCityArea0Doors)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityArea0Entities, sizeof(g_yosyonkeCityArea0Entities)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityArea0Sky, sizeof(g_yosyonkeCityArea0Sky)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityArea0SpawnTriggers, sizeof(g_yosyonkeCityArea0SpawnTriggers)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaCameras, sizeof(g_yosyonkeCityAreaCameras)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaDoors, sizeof(g_yosyonkeCityAreaDoors)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaDrawSettings, sizeof(g_yosyonkeCityAreaDrawSettings)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaEntities, sizeof(g_yosyonkeCityAreaEntities)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory0, sizeof(g_yosyonkeCityAreaUpdatesStory0)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory1, sizeof(g_yosyonkeCityAreaUpdatesStory1)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory15, sizeof(g_yosyonkeCityAreaUpdatesStory15)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory16, sizeof(g_yosyonkeCityAreaUpdatesStory16)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory17To20, sizeof(g_yosyonkeCityAreaUpdatesStory17To20)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAreaUpdatesStory2To14, sizeof(g_yosyonkeCityAreaUpdatesStory2To14)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAutoNavAreas, sizeof(g_yosyonkeCityAutoNavAreas)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityAutoNavExits, sizeof(g_yosyonkeCityAutoNavExits)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityBackdrops, sizeof(g_yosyonkeCityBackdrops)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityBackgroundLayers, sizeof(g_yosyonkeCityBackgroundLayers)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityEventScenes, sizeof(g_yosyonkeCityEventScenes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityExaminableObjectSubtypes, sizeof(g_yosyonkeCityExaminableObjectSubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityFogLevels, sizeof(g_yosyonkeCityFogLevels)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityMapTileTextures, sizeof(g_yosyonkeCityMapTileTextures)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityModelType4ASubtypes, sizeof(g_yosyonkeCityModelType4ASubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityModelType4BSubtypes, sizeof(g_yosyonkeCityModelType4BSubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityModelType4ESubtypes, sizeof(g_yosyonkeCityModelType4ESubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityModelTypes, sizeof(g_yosyonkeCityModelTypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityObjectTypes, sizeof(g_yosyonkeCityObjectTypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityPropsSubtypes, sizeof(g_yosyonkeCityPropsSubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCitySmallTypes, sizeof(g_yosyonkeCitySmallTypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCitySpawnGroup0, sizeof(g_yosyonkeCitySpawnGroup0)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCitySpawnGroups, sizeof(g_yosyonkeCitySpawnGroups)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCitySpawnTriggers, sizeof(g_yosyonkeCitySpawnTriggers)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCitySpawnerStates, sizeof(g_yosyonkeCitySpawnerStates)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityStageAreaEvents, sizeof(g_yosyonkeCityStageAreaEvents)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityTownspersonSubtypes, sizeof(g_yosyonkeCityTownspersonSubtypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityUnitTypes, sizeof(g_yosyonkeCityUnitTypes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityWalkRoute0, sizeof(g_yosyonkeCityWalkRoute0)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityWalkRoute1, sizeof(g_yosyonkeCityWalkRoute1)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityWalkRoutes, sizeof(g_yosyonkeCityWalkRoutes)},
    {"DAT/ST09T.BIN", (void *)&g_yosyonkeCityWeatherParticlesSubtypes, sizeof(g_yosyonkeCityWeatherParticlesSubtypes)},
    {"DAT/ST0CT.BIN", (void *)&g_yosyonkeCAreaUpdatesStory0To1, sizeof(g_yosyonkeCAreaUpdatesStory0To1)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaTundraAAreaScriptsStory0To14, sizeof(g_calincaTundraAAreaScriptsStory0To14)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaTundraAAreaScriptsStory16, sizeof(g_calincaTundraAAreaScriptsStory16)},
    {"DAT/ST0DT.BIN", (void *)&g_calincaTundraAAreaScriptsStory17To20, sizeof(g_calincaTundraAAreaScriptsStory17To20)},
    {"DAT/ST0E01T.BIN", (void *)&g_calincaTundraAndIcefieldEmptyAreaUpdates, sizeof(g_calincaTundraAndIcefieldEmptyAreaUpdates)},
    {"DAT/ST0E01T.BIN", (void *)&g_calincaTundraBAreaScriptsStory15, sizeof(g_calincaTundraBAreaScriptsStory15)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaTundraAndIcefieldEmptyAreaUpdates, sizeof(g_calincaTundraAndIcefieldEmptyAreaUpdates)},
    {"DAT/ST0E02T.BIN", (void *)&g_calincaTundraBAreaScriptsStory15, sizeof(g_calincaTundraBAreaScriptsStory15)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaTundraAndIcefieldEmptyAreaUpdates, sizeof(g_calincaTundraAndIcefieldEmptyAreaUpdates)},
    {"DAT/ST0ET.BIN", (void *)&g_calincaTundraBAreaScriptsStory15, sizeof(g_calincaTundraBAreaScriptsStory15)},
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineAreaScriptsStory0, sizeof(g_abandonedMineAreaScriptsStory0)},
    {"DAT/ST0FT.BIN", (void *)&g_abandonedMineAreaScriptsStory1To20, sizeof(g_abandonedMineAreaScriptsStory1To20)},
    {"DAT/ST1001T.BIN", (void *)&g_emptyTwoAreaUpdates, sizeof(g_emptyTwoAreaUpdates)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaUpdatesStory1, sizeof(g_icefieldAAreaUpdatesStory1)},
    {"DAT/ST1001T.BIN", (void *)&g_icefieldAAreaUpdatesStory2To20, sizeof(g_icefieldAAreaUpdatesStory2To20)},
    {"DAT/ST10T.BIN", (void *)&g_emptyTwoAreaUpdates, sizeof(g_emptyTwoAreaUpdates)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaUpdatesStory1, sizeof(g_icefieldAAreaUpdatesStory1)},
    {"DAT/ST10T.BIN", (void *)&g_icefieldAAreaUpdatesStory2To20, sizeof(g_icefieldAAreaUpdatesStory2To20)},
    {"DAT/ST14T.BIN", (void *)&g_emptyFiveAreaUpdates, sizeof(g_emptyFiveAreaUpdates)},
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsCAreaUpdatesStory4, sizeof(g_mandaRuinsCAreaUpdatesStory4)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAndPoktePlainsEarlyAreaUpdates, sizeof(g_ninoShipDockAndPoktePlainsEarlyAreaUpdates)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory10To20, sizeof(g_ninoShipDockAreaUpdatesStory10To20)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory6, sizeof(g_ninoShipDockAreaUpdatesStory6)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory7To8, sizeof(g_ninoShipDockAreaUpdatesStory7To8)},
    {"DAT/ST1703T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory9, sizeof(g_ninoShipDockAreaUpdatesStory9)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAndPoktePlainsEarlyAreaUpdates, sizeof(g_ninoShipDockAndPoktePlainsEarlyAreaUpdates)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory10To20, sizeof(g_ninoShipDockAreaUpdatesStory10To20)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory6, sizeof(g_ninoShipDockAreaUpdatesStory6)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory7To8, sizeof(g_ninoShipDockAreaUpdatesStory7To8)},
    {"DAT/ST1704T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory9, sizeof(g_ninoShipDockAreaUpdatesStory9)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAndPoktePlainsEarlyAreaUpdates, sizeof(g_ninoShipDockAndPoktePlainsEarlyAreaUpdates)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory10To20, sizeof(g_ninoShipDockAreaUpdatesStory10To20)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory6, sizeof(g_ninoShipDockAreaUpdatesStory6)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory7To8, sizeof(g_ninoShipDockAreaUpdatesStory7To8)},
    {"DAT/ST1706T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory9, sizeof(g_ninoShipDockAreaUpdatesStory9)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAndPoktePlainsEarlyAreaUpdates, sizeof(g_ninoShipDockAndPoktePlainsEarlyAreaUpdates)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory10To20, sizeof(g_ninoShipDockAreaUpdatesStory10To20)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory6, sizeof(g_ninoShipDockAreaUpdatesStory6)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory7To8, sizeof(g_ninoShipDockAreaUpdatesStory7To8)},
    {"DAT/ST17T.BIN", (void *)&g_ninoShipDockAreaUpdatesStory9, sizeof(g_ninoShipDockAreaUpdatesStory9)},
    {"DAT/ST1D01T.BIN", (void *)&g_calincaTundraAndIcefieldEmptyAreaUpdates, sizeof(g_calincaTundraAndIcefieldEmptyAreaUpdates)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaUpdatesStory1, sizeof(g_icefieldCAreaUpdatesStory1)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaUpdatesStory2To18, sizeof(g_icefieldCAreaUpdatesStory2To18)},
    {"DAT/ST1DT.BIN", (void *)&g_calincaTundraAndIcefieldEmptyAreaUpdates, sizeof(g_calincaTundraAndIcefieldEmptyAreaUpdates)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaUpdatesStory1, sizeof(g_icefieldCAreaUpdatesStory1)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaUpdatesStory2To18, sizeof(g_icefieldCAreaUpdatesStory2To18)},
    {"DAT/ST23T.BIN", (void *)&g_calbaniaPlainsCAreaScriptsStory17To20, sizeof(g_calbaniaPlainsCAreaScriptsStory17To20)},
    {"DAT/ST23T.BIN", (void *)&g_calbaniaPlainsCAreaScriptsStory9To16, sizeof(g_calbaniaPlainsCAreaScriptsStory9To16)},
    {"DAT/ST23T.BIN", (void *)&g_emptySingleAreaUpdates, sizeof(g_emptySingleAreaUpdates)},
    {"DAT/ST24T.BIN", (void *)&g_ninoShipDockAndPoktePlainsEarlyAreaUpdates, sizeof(g_ninoShipDockAndPoktePlainsEarlyAreaUpdates)},
    {"DAT/ST24T.BIN", (void *)&g_poktePlainsAreaUpdatesStory4, sizeof(g_poktePlainsAreaUpdatesStory4)},
    {"DAT/ST24T.BIN", (void *)&g_poktePlainsAreaUpdatesStory5To20, sizeof(g_poktePlainsAreaUpdatesStory5To20)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaCAreaUpdatesStory12, sizeof(g_kimotomaCAreaUpdatesStory12)},
    {"DAT/ST2CT.BIN", (void *)&g_emptySingleAreaUpdates, sizeof(g_emptySingleAreaUpdates)},
    {"DAT/ST2CT.BIN", (void *)&g_kimotomaDAreaUpdatesStory12, sizeof(g_kimotomaDAreaUpdatesStory12)},
    {"DAT/ST3BT.BIN", (void *)&g_emptyTwoAreaUpdates, sizeof(g_emptyTwoAreaUpdates)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaEAreaUpdatesStory12, sizeof(g_kimotomaEAreaUpdatesStory12)},
    {"DAT/ST3C01T.BIN", (void *)&g_emptyFiveAreaUpdates, sizeof(g_emptyFiveAreaUpdates)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaUpdatesStory12, sizeof(g_kimotomaFAreaUpdatesStory12)},
    {"DAT/ST3C01T.BIN", (void *)&g_kimotomaFAreaUpdatesStory13To20, sizeof(g_kimotomaFAreaUpdatesStory13To20)},
    {"DAT/ST3CT.BIN", (void *)&g_emptyFiveAreaUpdates, sizeof(g_emptyFiveAreaUpdates)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaUpdatesStory12, sizeof(g_kimotomaFAreaUpdatesStory12)},
    {"DAT/ST3CT.BIN", (void *)&g_kimotomaFAreaUpdatesStory13To20, sizeof(g_kimotomaFAreaUpdatesStory13To20)},
    {"DAT/ST46T.BIN", (void *)&g_stage46AreaUpdatesStory5To9, sizeof(g_stage46AreaUpdatesStory5To9)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDAreaUpdatesStory0, sizeof(g_yosyonkeDAreaUpdatesStory0)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDAreaUpdatesStory15To20, sizeof(g_yosyonkeDAreaUpdatesStory15To20)},
    {"DAT/ST47T.BIN", (void *)&g_yosyonkeDAreaUpdatesStory2To14, sizeof(g_yosyonkeDAreaUpdatesStory2To14)},
    {"DAT/ST48T.BIN", (void *)&g_emptyTwoAreaUpdates, sizeof(g_emptyTwoAreaUpdates)},
    {"DAT/ST48T.BIN", (void *)&g_saulKadaDesertAreaUpdatesStory12, sizeof(g_saulKadaDesertAreaUpdatesStory12)},
    {"DAT/ST48T.BIN", (void *)&g_saulKadaDesertAreaUpdatesStory13To20, sizeof(g_saulKadaDesertAreaUpdatesStory13To20)},
    {0},
};
