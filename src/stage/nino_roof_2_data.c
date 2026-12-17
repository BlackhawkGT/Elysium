#include "area_door.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "mutti_gun_collision_tables.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "stage_data.h"

void UpdateNinoRoofArea0_Story6(StageEventState *state);
void NinoRoof_DoNothing(StageEventState *state);
void UpdateNinoRoof_Hangar_Story6To8(StageEventState *state);
void NinoRoof_DoNothing2(StageEventState *state);
void UpdateNinoRoofArea0_Story7To8(StageEventState *state);
void UpdateNinoRoofArea0_Story9To10(StageEventState *state);
void UpdateNinoRoofArea1(StageEventState *state);
void UpdateNinoRoof_Hangar_Story9To10(StageEventState *state);

/* 0x800FF758 in DAT/ST1802T.BIN */
StageAreaUpdate g_ninoRoofAreaUpdatesStory6[] = {
    UpdateNinoRoofArea0_Story6, NinoRoof_DoNothing,  UpdateNinoRoof_Hangar_Story6To8,
    NinoRoof_DoNothing2,        NinoRoof_DoNothing2, NinoRoof_DoNothing2,
};

/* 0x800FF770 in DAT/ST1802T.BIN */
StageAreaUpdate g_ninoRoofAreaUpdatesStory7To8[] = {
    UpdateNinoRoofArea0_Story7To8, NinoRoof_DoNothing,  UpdateNinoRoof_Hangar_Story6To8,
    NinoRoof_DoNothing2,           NinoRoof_DoNothing2, NinoRoof_DoNothing2,
};

/* 0x800FF788 in DAT/ST1802T.BIN */
StageAreaUpdate g_ninoRoofAreaUpdatesStory9To10[] = {
    UpdateNinoRoofArea0_Story9To10,
    UpdateNinoRoofArea1,
    UpdateNinoRoof_Hangar_Story9To10,
    NinoRoof_DoNothing2,
    NinoRoof_DoNothing2,
    NinoRoof_DoNothing2,
};

/* 0x800FF7A0 in DAT/ST1802T.BIN */
StageAreaUpdate g_ninoRoofAreaUpdatesStory0To5And11To20[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800FF7B8 in DAT/ST1802T.BIN, DAT/ST1804T.BIN and DAT/ST18T.BIN */
StageAreaUpdate *g_ninoRoofAreaUpdates[21] = {
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory6,
    g_ninoRoofAreaUpdatesStory7To8,
    g_ninoRoofAreaUpdatesStory7To8,
    g_ninoRoofAreaUpdatesStory9To10,
    g_ninoRoofAreaUpdatesStory9To10,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
    g_ninoRoofAreaUpdatesStory0To5And11To20,
};

void Birdbot_SpinningFall(Actor *self);
void Birdbot_BackAwayZigzag(Actor *self);
void Birdbot_DashAtPlayer(Actor *self);
void Birdbot_TurnQuarter(Actor *self);
void Birdbot_Fall(Actor *self);
void Birdbot_HopAndFall(Actor *self);

/* 0x8010737C */
extern ActorFunc g_birdbotPilotSteps[6];

/* 0x80107394 in DAT/ST1802T.BIN - nothing reads these bytes */
extern uint8_t g_unusedBirdbotWanderTimes[16];

void Birdbot_InitVariant0(Actor *self);
void BirdbotPilot_RunStepUntilLifted(Actor *self);
void Birdbot_RunVariant0State(Actor *self);

/* 0x8010736C */
extern ActorFunc g_birdbotVariant0States[];

/* 0x80107378 in DAT/ST1802T.BIN */
extern uint8_t g_unusedBirdbotBytes[4];

void Birdbot_Carried(Actor *self);
void Birdbot_RollAndBounce(Actor *self);

/* 0x801073A4 */
extern ActorFunc g_birdbotCarrySteps[];

void Birdbot_NinoRoofScene_Variant0(Actor *self);
void Birdbot_NinoRoofScene_Variant2(Actor *self);
void Birdbot_NinoRoofScene_Variant3(Actor *self);
void Birdbot_NinoRoofScene_Variant4(Actor *self);
void Birdbot_NinoRoofScene_Variant5(Actor *self);
void DoNothingForOpaqueRecord(Actor *self);
void DoNothingForOpaqueRecord2(Actor *self);

/* 0x80107468 */
ActorFunc g_birdbotNinoRoofSceneVariant2RunVariants[] = {
    Birdbot_NinoRoofScene_Variant0, DoNothingForOpaqueRecord,       Birdbot_NinoRoofScene_Variant2,
    Birdbot_NinoRoofScene_Variant3, Birdbot_NinoRoofScene_Variant4, Birdbot_NinoRoofScene_Variant5,
    DoNothingForOpaqueRecord2,
};

void Birdbot_NinoRoofScene_Variant3_HopAndTurn(Actor *self);
void Birdbot_NinoRoofScene_Variant3_WalkTurnSlightlyThenSmoke(Actor *self);
void Birdbot_NinoRoofScene_Variant3_WalkTurnFartherThenSmoke(Actor *self);
void DoNothingForActor(Actor *self);

/* 0x80107518 */
ActorFunc g_stage1802BirdbotNinoRoofSceneVariant3RunVariants[] = {
    Birdbot_NinoRoofScene_Variant3_HopAndTurn,
    Birdbot_NinoRoofScene_Variant3_WalkTurnSlightlyThenSmoke,
    Birdbot_NinoRoofScene_Variant3_WalkTurnFartherThenSmoke,
    DoNothing,
};

/* 0x800FE9D0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ninoRoofEmptyModelSubtypes[1] = { 0 };

/* 0x800FEC0C */
uint32_t g_ninoRoofSky[97] = {
    0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878,   0xFFA878, 0xFFA878,
    0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878, 0xFFA878,   0xFFA878, 0xFFB080,
    0xFFB080, 0xFFB882, 0xFFB882, 0xFFC088, 0xFFC088, 0xFFC88E, 0xFFC88E, 0xFFD097, 0xFFD097,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0,   0xFFD8A0, 0xFFD8A0,
    0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFD8A0, 0xFFFFFFFF,
};

/* 0x800FEDA8 */
EntitySpawn g_ninoRoofArea0StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -2625, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -12288, 8192, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, -96, -2688, 576, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 512, -2688, 128, 0 },
    { LIST_END },
};

/* 0x800FEE0C */
EntitySpawn g_ninoRoofArea1StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -3456, 128, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 0, -12288, 8192, 0 },
    { LIST_END },
};

/* 0x800FEE48 */
EntitySpawn g_ninoRoofArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800FEE70 */
EntitySpawn g_ninoRoofArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800FEE98 */
EntitySpawn g_ninoRoofArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800FEEC0 */
EntitySpawn g_ninoRoofArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END },
};

/* 0x800FEF44 */
AreaDoor g_ninoRoofArea0Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 24, 2, { -512, -2688, 128, 0 }, { -672, 0, 128, 3072 } },
    { LIST_END },
};

/* 0x800FEF74 */
AreaDoor g_ninoRoofArea2Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 25, 0, { -512, 0, 880, 2048 }, { 768, -2048, 1664, 0 } },
    { 0, 0, 2, 0, MESSAGE_DOOR_LOCKED, 24, 0, { -800, 0, 128, 1024 }, { -512, -2688, 128, 3072 } },
    { LIST_END },
};

/* 0x800FEFBC */
AreaDoor g_ninoRoofNoDoors[1] = {
    { LIST_END },
};

/* 0x801074C4 */
extern uint16_t g_birdbotBlinkParts[10];

/* 0x801079E4 */
int16_t g_ninoRoofGlydeMissileTargets[4][4] = {
    { 768, -3392, -768, 0 },
    { 768, -3392, 768, 0 },
    { 0, -3392, -768, 0 },
    { 0, -3392, 768, 0 },
};

/* 0x80107B1C */
extern NinoProtectedStructureSetting g_ninoProtectedStructureSettings[4];

/* 0x80107E50 */
extern signed char g_quadrantDirections[5];

/* 0x80107E55 - unused bytes */
extern uint8_t g_quadrantDirectionsPadding;
extern uint16_t g_quadrantDirectionsPadding2;

/* 0x80108470 */
EntitySpawn g_ninoEvent3BSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x69, 0, 1, 0, { 0, 0, 0, 0 }, 0, -16, 192, 0 },
};

/* 0x80108484 */
EntitySpawn g_ninoEvent3BSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x54, 0, 1, 0, { 0, 0, 0, 0 }, 2048, -2560, 2048, 2048 },
};

/* 0x80108498 */
EntitySpawn g_ninoEvent3BSpawn3[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x5E, 1, 4, 0, { 0, 0, 0, 0 }, -128, -3424, 0, 3072 },
};

/* 0x801084AC */
EntitySpawn g_ninoEvent3BSpawn4[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x54, 0, 4, 0, { 0, 0, 0, 0 }, 4096, -1536, 4096, 1024 },
};

/* 0x801084C0 */
EntitySpawn g_ninoEvent3BSpawn5[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02, 0x69, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 64, 0 },
};

/* 0x801084D4 */
EntitySpawn g_ninoEvent3BSpawn6[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 5, SPAWN_ACTOR, 0x02, 0x2D, 3, 3, 0, { 0, 0, 0, 0 }, 0, -32, 128, 0 },
};

/* 0x801084E8 */
EntitySpawn g_ninoEvent3BSpawn7[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 0, 0, 0, 0 }, -192, -1, 192, 0 },
};

/* 0x801084FC */
EntitySpawn g_ninoEvent3BSpawn8[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 7, SPAWN_ACTOR, 0x02, 0x2D, 3, 0, 0, { 1, 0, 0, 0 }, 160, -1, 208, 0 },
};

/* 0x80108510 */
EntitySpawn g_ninoEvent3BSpawn9[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 8, SPAWN_ACTOR, 0x02, 0x2D, 3, 1, 0, { 0, 0, 0, 0 }, 240, -1, -64, 1024 },
};

/* 0x80108524 */
EntitySpawn g_ninoEvent3BSpawn10[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_ACTOR, 0x02, 0x2D, 3, 2, 0, { 0, 0, 0, 0 }, 320, -1, -32, 1024 },
};

/* 0x80108538 */
EntitySpawn g_ninoEvent3BSpawn11[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 10, SPAWN_ACTOR, 0x02, 0x54, 0, 2, 0, { 0, 0, 0, 0 }, 4096, -1536, 4096, 1024 },
};

/* 0x8010854C */
EntitySpawn g_ninoEvent3BSpawn12[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 11, SPAWN_ACTOR, 0x02, 0x5E, 1, 5, 0, { 0, 0, 0, 0 }, -128, -3424, 0, 3072 },
};

/* 0x80108560 */
EntitySpawn g_ninoEvent3BSpawn13[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 12, SPAWN_ACTOR, 0x02, 0x54, 0, 3, 0, { 0, 0, 0, 0 }, 9728, -4608, 3584, 128 },
};

/* 0x8010885C */
extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];

/* 0x801088C4 */
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];

/* 0x8010898C */
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];

/* 0x80108A14 */
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];

/* 0x80108A24 */
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];

/* 0x80108A4C */
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_nino_roof_2_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2RunVariants, sizeof(g_birdbotNinoRoofSceneVariant2RunVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn1, sizeof(g_ninoEvent3BSpawn1)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn10, sizeof(g_ninoEvent3BSpawn10)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn11, sizeof(g_ninoEvent3BSpawn11)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn12, sizeof(g_ninoEvent3BSpawn12)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn13, sizeof(g_ninoEvent3BSpawn13)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn2, sizeof(g_ninoEvent3BSpawn2)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn3, sizeof(g_ninoEvent3BSpawn3)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn4, sizeof(g_ninoEvent3BSpawn4)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn5, sizeof(g_ninoEvent3BSpawn5)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn6, sizeof(g_ninoEvent3BSpawn6)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn7, sizeof(g_ninoEvent3BSpawn7)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn8, sizeof(g_ninoEvent3BSpawn8)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoEvent3BSpawn9, sizeof(g_ninoEvent3BSpawn9)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea0Doors, sizeof(g_ninoRoofArea0Doors)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea0StartEntities, sizeof(g_ninoRoofArea0StartEntities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea1StartEntities, sizeof(g_ninoRoofArea1StartEntities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea2Doors, sizeof(g_ninoRoofArea2Doors)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea2Entities, sizeof(g_ninoRoofArea2Entities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea3Entities, sizeof(g_ninoRoofArea3Entities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea4Entities, sizeof(g_ninoRoofArea4Entities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofArea5Entities, sizeof(g_ninoRoofArea5Entities)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaUpdates, sizeof(g_ninoRoofAreaUpdates)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaUpdatesStory0To5And11To20, sizeof(g_ninoRoofAreaUpdatesStory0To5And11To20)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaUpdatesStory6, sizeof(g_ninoRoofAreaUpdatesStory6)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaUpdatesStory7To8, sizeof(g_ninoRoofAreaUpdatesStory7To8)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofAreaUpdatesStory9To10, sizeof(g_ninoRoofAreaUpdatesStory9To10)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofEmptyModelSubtypes, sizeof(g_ninoRoofEmptyModelSubtypes)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofGlydeMissileTargets, sizeof(g_ninoRoofGlydeMissileTargets)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofNoDoors, sizeof(g_ninoRoofNoDoors)},
    {"DAT/ST1802T.BIN", (void *)&g_ninoRoofSky, sizeof(g_ninoRoofSky)},
    {"DAT/ST1802T.BIN", (void *)&g_stage1802BirdbotNinoRoofSceneVariant3RunVariants, sizeof(g_stage1802BirdbotNinoRoofSceneVariant3RunVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2RunVariants, sizeof(g_birdbotNinoRoofSceneVariant2RunVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn1, sizeof(g_ninoEvent3BSpawn1)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn10, sizeof(g_ninoEvent3BSpawn10)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn11, sizeof(g_ninoEvent3BSpawn11)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn12, sizeof(g_ninoEvent3BSpawn12)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn13, sizeof(g_ninoEvent3BSpawn13)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn2, sizeof(g_ninoEvent3BSpawn2)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn3, sizeof(g_ninoEvent3BSpawn3)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn4, sizeof(g_ninoEvent3BSpawn4)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn5, sizeof(g_ninoEvent3BSpawn5)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn6, sizeof(g_ninoEvent3BSpawn6)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn7, sizeof(g_ninoEvent3BSpawn7)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn8, sizeof(g_ninoEvent3BSpawn8)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoEvent3BSpawn9, sizeof(g_ninoEvent3BSpawn9)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea0Doors, sizeof(g_ninoRoofArea0Doors)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea0StartEntities, sizeof(g_ninoRoofArea0StartEntities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea1StartEntities, sizeof(g_ninoRoofArea1StartEntities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea2Doors, sizeof(g_ninoRoofArea2Doors)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea2Entities, sizeof(g_ninoRoofArea2Entities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea3Entities, sizeof(g_ninoRoofArea3Entities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea4Entities, sizeof(g_ninoRoofArea4Entities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofArea5Entities, sizeof(g_ninoRoofArea5Entities)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaUpdates, sizeof(g_ninoRoofAreaUpdates)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaUpdatesStory0To5And11To20, sizeof(g_ninoRoofAreaUpdatesStory0To5And11To20)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaUpdatesStory6, sizeof(g_ninoRoofAreaUpdatesStory6)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaUpdatesStory7To8, sizeof(g_ninoRoofAreaUpdatesStory7To8)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofAreaUpdatesStory9To10, sizeof(g_ninoRoofAreaUpdatesStory9To10)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofEmptyModelSubtypes, sizeof(g_ninoRoofEmptyModelSubtypes)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofGlydeMissileTargets, sizeof(g_ninoRoofGlydeMissileTargets)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofNoDoors, sizeof(g_ninoRoofNoDoors)},
    {"DAT/ST1804T.BIN", (void *)&g_ninoRoofSky, sizeof(g_ninoRoofSky)},
    {"DAT/ST18T.BIN", (void *)&g_birdbotNinoRoofSceneVariant2RunVariants, sizeof(g_birdbotNinoRoofSceneVariant2RunVariants)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn1, sizeof(g_ninoEvent3BSpawn1)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn10, sizeof(g_ninoEvent3BSpawn10)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn11, sizeof(g_ninoEvent3BSpawn11)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn12, sizeof(g_ninoEvent3BSpawn12)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn13, sizeof(g_ninoEvent3BSpawn13)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn2, sizeof(g_ninoEvent3BSpawn2)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn3, sizeof(g_ninoEvent3BSpawn3)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn4, sizeof(g_ninoEvent3BSpawn4)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn5, sizeof(g_ninoEvent3BSpawn5)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn6, sizeof(g_ninoEvent3BSpawn6)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn7, sizeof(g_ninoEvent3BSpawn7)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn8, sizeof(g_ninoEvent3BSpawn8)},
    {"DAT/ST18T.BIN", (void *)&g_ninoEvent3BSpawn9, sizeof(g_ninoEvent3BSpawn9)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea0Doors, sizeof(g_ninoRoofArea0Doors)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea0StartEntities, sizeof(g_ninoRoofArea0StartEntities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea1StartEntities, sizeof(g_ninoRoofArea1StartEntities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea2Doors, sizeof(g_ninoRoofArea2Doors)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea2Entities, sizeof(g_ninoRoofArea2Entities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea3Entities, sizeof(g_ninoRoofArea3Entities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea4Entities, sizeof(g_ninoRoofArea4Entities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofArea5Entities, sizeof(g_ninoRoofArea5Entities)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaUpdates, sizeof(g_ninoRoofAreaUpdates)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaUpdatesStory0To5And11To20, sizeof(g_ninoRoofAreaUpdatesStory0To5And11To20)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaUpdatesStory6, sizeof(g_ninoRoofAreaUpdatesStory6)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaUpdatesStory7To8, sizeof(g_ninoRoofAreaUpdatesStory7To8)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofAreaUpdatesStory9To10, sizeof(g_ninoRoofAreaUpdatesStory9To10)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofEmptyModelSubtypes, sizeof(g_ninoRoofEmptyModelSubtypes)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofGlydeMissileTargets, sizeof(g_ninoRoofGlydeMissileTargets)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofNoDoors, sizeof(g_ninoRoofNoDoors)},
    {"DAT/ST18T.BIN", (void *)&g_ninoRoofSky, sizeof(g_ninoRoofSky)},
    {0},
};
