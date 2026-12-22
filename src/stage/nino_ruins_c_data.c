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
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "nino_ruins_currents.h"
#include "nino_ruins_stage.h"
#include "player.h"
#include "player_underwater_bubbles.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_data.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateHomingEnergyBall(SceneObject *self);
void UpdateHomingTorpedo(SceneObject *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateKuruguru(Actor *self);
void UpdateMidosu(Actor *self);
void UpdateMidosu_Variant1(Actor *self);
void UpdateMidosu_Variant2(Actor *self);
void UpdateNorieibi(Actor *self);
void UpdateNorieibi_Variant1(Actor *self);
void UpdateNinoRuinsWeightSwitch(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateCrate(Model *self);
void UpdateJuunid(Model *self);
void UpdateUnderwaterBubbles(Model *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateCrumbleDust(SmallEntity *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void NinoRuinsC_UpdateAreaDefault(StageEventState *state);
void UpdateNinoRuinsArea1(StageEventState *state);
void UpdateNinoRuinsC_Area2_Story10(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault2(StageEventState *state);
void UpdateNinoRuinsC_Area4_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area5_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area6(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault3(StageEventState *state);
void UpdateNinoRuinsC_Area8_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area9_Story10(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault4(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault5(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault6(StageEventState *state);
void UpdateNinoRuinsC_Area13_Story10(StageEventState *state);
void UpdateNinoRuinsC_Area14_Story10(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault7(StageEventState *state);

/* 0x800FA128 */
ActorFunc g_ninoRuinsCTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800FA12C */
ActorFunc g_ninoRuinsCKuruguruSubtypes[] = {
    UpdateKuruguru,
};

/* 0x800FA130 */
ActorFunc g_ninoRuinsCMidosuSubtypes[] = {
    UpdateMidosu,
    UpdateMidosu_Variant1,
    UpdateMidosu_Variant2,
};

/* 0x800FA13C */
ActorFunc g_ninoRuinsCNorieibiSubtypes[] = {
    UpdateNorieibi,
    UpdateNorieibi_Variant1,
};

/* 0x800FA348 */
ModelFunc g_ninoRuinsCNinoRuinsWeightSwitchSubtypes[] = {
    UpdateNinoRuinsWeightSwitch,
};

/* 0x800FA34C */
ModelFunc g_ninoRuinsCRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FA350 */
ModelFunc g_ninoRuinsCCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800FA358 */
ModelFunc g_ninoRuinsCModelType45Subtypes[] = {
    UpdateJuunid,
};

/* 0x800FA35C */
ModelFunc g_ninoRuinsCModelType48Subtypes[] = {
    UpdateUnderwaterBubbles,
};

/* 0x800FA4A0 */
SceneObjectFunc g_ninoRuinsCObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateHomingTorpedo,
    0,
    0,
    0,
    0,
    UpdateHomingEnergyBall,
    0,
    0,
    0,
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

/* 0x800FA560 */
UnitFunc g_ninoRuinsCUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, UpdateEnergyBallBurst, 0, UpdateScreenWave, 0, 0, 0, 0, 0,
};

void UpdateNinoRuinsCEnvironment(SmallEntity *self);

/* 0x800FA5A0 */
SmallEntityFunc g_ninoRuinsCSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateCrumbleDust,
    UpdateNinoRuinsCEnvironment,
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

/* 0x800FB660 */
EventSceneStepFunc g_ninoRuinsCEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14, 0,
};

/* 0x800FBD68 */
StageAreaUpdate g_ninoRuinsCAreaUpdatesStory10[] = {
    NinoRuinsC_UpdateAreaDefault,    UpdateNinoRuinsArea1,
    UpdateNinoRuinsC_Area2_Story10,  NinoRuinsC_UpdateAreaDefault2,
    UpdateNinoRuinsC_Area4_Story10,  UpdateNinoRuinsC_Area5_Story10,
    UpdateNinoRuinsC_Area6,          NinoRuinsC_UpdateAreaDefault3,
    UpdateNinoRuinsC_Area8_Story10,  UpdateNinoRuinsC_Area9_Story10,
    NinoRuinsC_UpdateAreaDefault4,   NinoRuinsC_UpdateAreaDefault5,
    NinoRuinsC_UpdateAreaDefault6,   UpdateNinoRuinsC_Area13_Story10,
    UpdateNinoRuinsC_Area14_Story10, NinoRuinsC_UpdateAreaDefault7,
};

/* 0x800FBDE8 */
StageAreaUpdate g_ninoRuinsCAreaUpdatesStory0To9[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

/* 0x800FA124 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_ninoRuinsCEmptyActorSubtypes[1] = { 0 };

/* 0x800FA144 */
ActorFunc *g_ninoRuinsCActorTypes[128] = {
    /* 0x00 */ g_ninoRuinsCEmptyActorSubtypes,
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
    g_ninoRuinsCTreasureChestSubtypes,
    0,
    0,
    /* 0x18 */ 0,
    g_ninoRuinsCKuruguruSubtypes,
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
    0,
    /* 0x68 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsCMidosuSubtypes,
    g_ninoRuinsCNorieibiSubtypes,
    /* 0x78 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FB128 */
SpawnTrigger g_ninoRuinsCArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FB130 */
SpawnTrigger *g_ninoRuinsCSpawnTriggers[16] = { g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers,
                                                g_ninoRuinsCArea0SpawnTriggers, g_ninoRuinsCArea0SpawnTriggers };

extern StageAreaUpdate g_ninoRuinsCAreaUpdatesStory11To20[];
extern ModelFunc g_ninoRuinsCKeyPickupSubtypes[];

/* 0x800FA344 */
ModelFunc g_ninoRuinsCEmptyModelSubtypes[1] = {
    0,
};

/* 0x800FA360 */
ModelFunc *g_ninoRuinsCModelTypes[80] = {
    g_ninoRuinsCEmptyModelSubtypes,
    g_ninoRuinsCNinoRuinsWeightSwitchSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsCRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsCCrateSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsCKeyPickupSubtypes,
    0,
    0,
    0,
    0,
    g_ninoRuinsCModelType45Subtypes,
    0,
    0,
    g_ninoRuinsCModelType48Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

/* 0x800FBE28 */
StageAreaUpdate *g_ninoRuinsCAreaUpdates[21] = {
    g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,
    g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,
    g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory0To9,
    g_ninoRuinsCAreaUpdatesStory0To9,   g_ninoRuinsCAreaUpdatesStory10,     g_ninoRuinsCAreaUpdatesStory11To20,
    g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20,
    g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20,
    g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20, g_ninoRuinsCAreaUpdatesStory11To20,
};

/* clang-format off */
/* 0x800FB170 */
AreaDoor g_ninoRuinsCArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 1, { 0, 0, 464, 2048 },   { 0, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x36, 9, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800FB1B8 */
AreaDoor g_ninoRuinsCArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 0, { 0, 0, -2000, 0 }, { 0, 0, 464, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 2, { 0, 0, 2000, 2048 },  { 512, 0, -3536, 2048 } },
    { LIST_END },
};

/* 0x800FB200 */
AreaDoor g_ninoRuinsCArea2Doors[5] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  1, { 512, 0, -3536, 0 },   { 0, 0, 2000, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  3, { 3024, 0, 0, 3072 },      { -464, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  4, { 512, 0, 3536, 2048 },    { 0, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 14, { -3584, 0, -1488, 0 }, { 2048, 0, -560, 0 } },
    { LIST_END },
};

/* 0x800FB278 */
AreaDoor g_ninoRuinsCArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  2, { -464, 0, 0, 1024 }, { 3024, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x36, 13, { 1024, 0, 0, 1024 }, { 512, 0, 0, 1024 } },
    { LIST_END },
};

/* 0x800FB2C0 */
AreaDoor g_ninoRuinsCArea4Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 2, { 0, 0, -2000, 0 }, { 512, 0, 3536, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 5, { 0, 0, 2000, 2048 },  { 1536, 0, -2000, 2048 } },
    { LIST_END },
};

/* 0x800FB308 */
AreaDoor g_ninoRuinsCArea5Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  4, { 1536, 0, -2000, 0 }, { 0, 0, 2000, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  6, { 3024, 0, 512, 3072 },   { -2512, 0, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 12, { -3024, 0, 2560, 1024 }, { -48, 0, 4096, 1024 } },
    { LIST_END },
};

/* 0x800FB368 */
AreaDoor g_ninoRuinsCArea6Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 5, { -2512, 0, 0, 1024 }, { 3024, 0, 512, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 7, { 2512, 0, 0, 3072 },  { -976, 0, 1024, 3072 } },
    { LIST_END },
};

/* 0x800FB3B0 */
AreaDoor g_ninoRuinsCArea7Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 6, { -976, 0, 1024, 1024 }, { 2512, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 8, { 1536, 0, -464, 0 }, { 0, 0, 2000, 0 } },
    { LIST_END },
};

/* 0x800FB3F8 */
AreaDoor g_ninoRuinsCArea8Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 7, { 0, 0, 2000, 2048 },  { 1536, 0, -464, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 9, { 0, 0, -2000, 0 }, { 2560, 0, 2000, 0 } },
    { LIST_END },
};

/* 0x800FB440 */
AreaDoor g_ninoRuinsCArea9Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  8, { 2560, 0, 2000, 2048 },  { 0, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 10, { 2560, 0, -2000, 0 }, { 0, 0, 464, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 11, { -2560, 0, 2000, 2048 }, { 0, 0, -464, 2048 } },
    { LIST_END },
};

/* 0x800FB4A0 */
AreaDoor g_ninoRuinsCArea10Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 9, { 0, 0, 464, 2048 },   { 2560, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 0, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800FB4E8 */
AreaDoor g_ninoRuinsCArea11Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 9, { 0, 0, -464, 0 }, { -2560, 0, 2000, 0 } },
    { LIST_END },
};

/* 0x800FB518 */
AreaDoor g_ninoRuinsCArea12Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  5, { -48, 0, 4096, 3072 },   { -3024, 0, 2560, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 13, { 1536, 0, -3536, 0 }, { 2048, 0, 2000, 0 } },
    { LIST_END },
};

/* 0x800FB560 */
AreaDoor g_ninoRuinsCArea13Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 12, { 2048, 0, 2000, 2048 },   { 1536, 0, -3536, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 14, { -1024, 0, -2000, 0 }, { -1024, 0, 2512, 0 } },
    { LIST_END },
};

/* 0x800FB5A8 */
AreaDoor g_ninoRuinsCArea14Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37,  2, { 2048, 0, -560, 2048 },  { -3584, 0, -1488, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 13, { -1024, 0, 2512, 2048 }, { -1024, 0, -2000, 2048 } },
    { LIST_END },
};

/* 0x800FB5F0 */
AreaDoor g_ninoRuinsCArea15Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 4, { 0, 0, -512, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FB620 */
AreaDoor *g_ninoRuinsCAreaDoors[16] = { g_ninoRuinsCArea0Doors,  g_ninoRuinsCArea1Doors,  g_ninoRuinsCArea2Doors,
                                        g_ninoRuinsCArea3Doors,  g_ninoRuinsCArea4Doors,  g_ninoRuinsCArea5Doors,
                                        g_ninoRuinsCArea6Doors,  g_ninoRuinsCArea7Doors,  g_ninoRuinsCArea8Doors,
                                        g_ninoRuinsCArea9Doors,  g_ninoRuinsCArea10Doors, g_ninoRuinsCArea11Doors,
                                        g_ninoRuinsCArea12Doors, g_ninoRuinsCArea13Doors, g_ninoRuinsCArea14Doors,
                                        g_ninoRuinsCArea15Doors };

/* 0x800FBB20 */
PaletteFadeKey g_ninoRuinsCPaletteFade0Steps[3] = {
    { 0xA0, 0x00, 1, 0 },
    { 0xA1, 0x00, 30, 0 },
    { 0xA2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FBB2C */
PaletteFadeKey g_ninoRuinsCPaletteFade1Steps[3] = {
    { 0xB0, 0x00, 1, 0 },
    { 0xB1, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FBB38 */
StagePaletteFade g_ninoRuinsCPaletteFades[2] = { { g_ninoRuinsCPaletteFade0Steps, 0 },
                                                 { g_ninoRuinsCPaletteFade1Steps, 0 } };

void UpdateNinoRuinsCKeyPickup(Model *self);

/* 0x800FA354 */
ModelFunc g_ninoRuinsCKeyPickupSubtypes[] = {
    UpdateNinoRuinsCKeyPickup,
};

/* clang-format off */
/* 0x800FA6A4 */
EntitySpawn g_ninoRuinsCArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0, -1024, 2048 },
    { LIST_END }
};

/* 0x800FA6E0 */
EntitySpawn g_ninoRuinsCArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END }
};

/* 0x800FA71C */
EntitySpawn g_ninoRuinsCArea2Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -1,  0,     0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,  0,     0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 7, 0, { MESSAGE_NINO_RUINS_C_CANNOT_BREAK_WALL, 0, 10, 0 }, 160, -1, -1, 0x5A1 },
    { LIST_END }
};

/* 0x800FA76C */
EntitySpawn g_ninoRuinsCArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0, -1, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, 1024,  0, 0, 1024 },
    { LIST_END }
};

/* 0x800FA7A8 */
EntitySpawn g_ninoRuinsCArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END }
};

/* 0x800FA7E4 */
EntitySpawn g_ninoRuinsCArea5Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },      0, -1, 512,     0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },      0,  0,   0,     0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 15, 0, { MESSAGE_NINO_RUINS_C_THREE_BIG_REAVERBOTS, 0, 10, 2 }, 1536,  0, 512, 0x59B },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  7, 0, { MESSAGE_NINO_RUINS_C_CANNOT_BREAK_WALL, 0, 10, 0 },  160, -1,  -1, 0x5A1 },
    { LIST_END }
};

/* 0x800FA848 */
EntitySpawn g_ninoRuinsCArea6Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END }
};

/* 0x800FA884 */
EntitySpawn g_ninoRuinsCArea7Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 },
    { LIST_END }
};

/* 0x800FA8C0 */
EntitySpawn g_ninoRuinsCArea8Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END }
};

/* 0x800FA8FC */
EntitySpawn g_ninoRuinsCArea9Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     0, -1, 512,     0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,   0,     0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 7, 0, { MESSAGE_NINO_RUINS_C_CANNOT_BREAK_WALL, 0, 10, 0 }, 160, -1,  -1, 0x5A1 },
    { LIST_END }
};

/* 0x800FA94C */
EntitySpawn g_ninoRuinsCArea10Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 9, 1, 0, 0 }, 0,  0, -1024, 2048 },
    { LIST_END }
};

/* 0x800FA988 */
EntitySpawn g_ninoRuinsCArea11Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, 0, -1,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 42, 0, { 0, 0, 0, 0 }, 0,  0, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 }, 0,  0,    0, 0 },
    { LIST_END }
};

/* 0x800FA9D8 */
EntitySpawn g_ninoRuinsCArea12Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0,   -1,     0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, 2560, -256, -2048, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, -512, -256,  2048,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,    0,     0,    0 },
    { LIST_END }
};

/* 0x800FAA3C */
EntitySpawn g_ninoRuinsCArea13Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     0, -1, 512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 43, 0, { 0, 0, 0, 0 }, -2304,  0, 512, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },     0,  0,   0,    0 },
    { LIST_END }
};

/* 0x800FAA8C */
EntitySpawn g_ninoRuinsCArea14Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0,     0, 0 },
    { LIST_END }
};

/* 0x800FAAC8 */
EntitySpawn g_ninoRuinsCArea15Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 9, 1, 0, 0 }, 0,  0, -512, 2048 },
    { LIST_END }
};
/* clang-format on */

/* 0x800FAB04 */
EntitySpawn *g_ninoRuinsCAreaEntities[] = {
    g_ninoRuinsCArea0Entities,  g_ninoRuinsCArea1Entities,  g_ninoRuinsCArea2Entities,  g_ninoRuinsCArea3Entities,
    g_ninoRuinsCArea4Entities,  g_ninoRuinsCArea5Entities,  g_ninoRuinsCArea6Entities,  g_ninoRuinsCArea7Entities,
    g_ninoRuinsCArea8Entities,  g_ninoRuinsCArea9Entities,  g_ninoRuinsCArea10Entities, g_ninoRuinsCArea11Entities,
    g_ninoRuinsCArea12Entities, g_ninoRuinsCArea13Entities, g_ninoRuinsCArea14Entities, g_ninoRuinsCArea15Entities,
};

/* clang-format off */
/* 0x800FAB44 */
GroupSpawn g_ninoRuinsCSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 1024, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, -512, 0, 2 },
    { LIST_END }
};

/* 0x800FAB8C */
GroupSpawn g_ninoRuinsCSpawnGroup1[11] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   448, -128,  1024, 0,  3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   272, -128, -2688, 0,  4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   480, -144,   -32, 0,  5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },     0, -160, -2032, 0,  6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -384, -176, -1696, 0,  7 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -512, -192, -1168, 0,  8 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -656, -208,  -656, 0,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1008, -376,   -64, 0, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   128, -120,    32, 0, 11 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1408, -128,  -128, 0, 12 },
    { LIST_END }
};

/* 0x800FAC94 */
GroupSpawn g_ninoRuinsCSpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 3, 0, 0, 0 }, -880, -512,  768,    0, 13 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 3, 0, 0, 0 },  256, -384,  256, 1024, 14 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 3, 0, 0, 0 }, -256, -256, -256, 2048, 15 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 3, 0, 0, 0 },  512, -128, -816, 3072, 16 },
    { LIST_END }
};

/* 0x800FAD0C */
GroupSpawn g_ninoRuinsCSpawnGroup3[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 1536, 0, 1792,    0, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  256, 0,  512, 3072, 18 },
    { LIST_END }
};

/* 0x800FAD54 */
GroupSpawn g_ninoRuinsCSpawnGroup4[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 1, 0, { 2, 1, 0, 0 },   768, -256, -1024, 1024, STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_1_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 1, 0, { 2, 2, 0, 6 },   560, -256,   720, 1024, STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_2_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x76, 0, 1, 0, { 2, 3, 0, 10 }, -512, -256,     0, 1024, STAGE_FLAG_NINO_RUINS_C_AREA6_MIDOSU_3_DEFEATED },
    { LIST_END }
};

/* 0x800FADB4 */
GroupSpawn g_ninoRuinsCSpawnGroup5[] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 1, 0, 0, 0 },    0, -384,     0,    0, 22 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 1, 0, 0, 0 }, -576, -256,   832, 1024, 23 },
    { LIST_END },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -512, -128,   512,    0, 22 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -256, -128,   768,  256, 23 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },    0, -256,  1024,  512, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  512, -256,  1280,  768, 25 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  768, -192,  1536, 1024, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  640,  -64,     0, 1280, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  208,  -64,  1280, 2064, 28 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -432, -512,   640, 2144, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -608, -512, -1536, 3520, 30 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  352, -128, -1248,   64, 31 },
    { LIST_END }
#endif
};

/* 0x800FADFC */
GroupSpawn g_ninoRuinsCSpawnGroup6[3] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  -512, 0, 1536,    0, 24 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  -512, 0, 1536,    0, 32 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0, -512, 2048, 25 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1536, 0, -512, 2048, 33 },
#endif
    { LIST_END }
};

/* 0x800FAE44 */
GroupSpawn g_ninoRuinsCSpawnGroup7[11] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -944, -128,  976, 0, 26 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -944, -128,  976, 0, 34 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -160, -128,  496, 0, 27 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -160, -128,  496, 0, 35 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   496, -144,  576, 0, 28 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },   496, -144,  576, 0, 36 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1264, -160,   64, 0, 29 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1264, -160,   64, 0, 37 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1888, -176,  784, 0, 30 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1888, -176,  784, 0, 38 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -992, -192, -256, 0, 31 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -992, -192, -256, 0, 39 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -896, -208, -688, 0, 32 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -896, -208, -688, 0, 40 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1456, -376,  432, 0, 33 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1456, -376,  432, 0, 41 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1648, -120,  672, 0, 34 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1648, -120,  672, 0, 42 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -2096, -128,  512, 0, 35 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -2096, -128,  512, 0, 43 },
#endif
    { LIST_END }
};

/* 0x800FAF4C */
GroupSpawn g_ninoRuinsCSpawnGroup8[6] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  2048, 0, -2048, 2048, 36 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },  2048, 0, -2048, 2048, 44 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0, 0, -1024, 2048, 37 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 },     0, 0, -1024, 2048, 45 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -2048, 0, -1024, 3072, 38 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -2048, 0, -1024, 3072, 46 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -2048, 0, -3072, 3072, 39 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -2048, 0, -3072, 3072, 47 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0,   128,    0, 40 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -1024, 0,   128,    0, 48 },
#endif
    { LIST_END }
};

/* 0x800FAFDC */
GroupSpawn g_ninoRuinsCSpawnGroup9[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  448, -128,  1024, 0,  3 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  480, -144,   -32, 0,  5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -384, -176, -1696, 0,  7 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -656, -208,  -656, 0,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  128, -120,    32, 0, 11 },
    { LIST_END }
};

/* 0x800FB06C */
GroupSpawn g_ninoRuinsCSpawnGroup10[6] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -160, -128,  496, 0, 27 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -160, -128,  496, 0, 35 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1264, -160,   64, 0, 29 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  1264, -160,   64, 0, 37 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -992, -192, -256, 0, 31 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  -992, -192, -256, 0, 39 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1456, -376,  432, 0, 33 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -1456, -376,  432, 0, 41 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -2096, -128,  512, 0, 35 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -2096, -128,  512, 0, 43 },
#endif
    { LIST_END }
};
/* clang-format on */

#if MML2_REGION_US
/* clang-format off */
/* 0x800FB1E4 in the US version, which adds this group */
GroupSpawn g_ninoRuinsCSpawnGroup11[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -512, -128,   512,    0, 22 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },    0, -256,  1024,  512, 24 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  640,  -64,     0, 1280, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -432, -512,   640, 2144, 29 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -608, -512, -1536, 3520, 30 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  352, -128, -1248,   64, 31 },
    { LIST_END }
};
/* clang-format on */
#endif

/* 0x800FB0FC */
GroupSpawn *g_ninoRuinsCSpawnGroups[] = {
    g_ninoRuinsCSpawnGroup0,  g_ninoRuinsCSpawnGroup1, g_ninoRuinsCSpawnGroup2,  g_ninoRuinsCSpawnGroup3,
    g_ninoRuinsCSpawnGroup4,  g_ninoRuinsCSpawnGroup5, g_ninoRuinsCSpawnGroup6,  g_ninoRuinsCSpawnGroup7,
    g_ninoRuinsCSpawnGroup8,  g_ninoRuinsCSpawnGroup9, g_ninoRuinsCSpawnGroup10,
#if MML2_REGION_US
    g_ninoRuinsCSpawnGroup11,
#endif
};

void NinoRuinsC_UpdateAreaDefault10(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault11(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault12(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault13(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault14(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault15(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault8(StageEventState *state);
void NinoRuinsC_UpdateAreaDefault9(StageEventState *state);
void UpdateNinoRuinsC_Area2_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area5_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area9_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area13_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area1_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area4_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area8_Story11To20(StageEventState *state);
void UpdateNinoRuinsC_Area14_Story11To20(StageEventState *state);

/* 0x800FBDA8 */
StageAreaUpdate g_ninoRuinsCAreaUpdatesStory11To20[] = {
    NinoRuinsC_UpdateAreaDefault8,      UpdateNinoRuinsC_Area1_Story11To20,  UpdateNinoRuinsC_Area2_Story11To20,
    NinoRuinsC_UpdateAreaDefault9,      UpdateNinoRuinsC_Area4_Story11To20,  UpdateNinoRuinsC_Area5_Story11To20,
    NinoRuinsC_UpdateAreaDefault10,     NinoRuinsC_UpdateAreaDefault11,      UpdateNinoRuinsC_Area8_Story11To20,
    UpdateNinoRuinsC_Area9_Story11To20, NinoRuinsC_UpdateAreaDefault12,      NinoRuinsC_UpdateAreaDefault13,
    NinoRuinsC_UpdateAreaDefault14,     UpdateNinoRuinsC_Area13_Story11To20, UpdateNinoRuinsC_Area14_Story11To20,
    NinoRuinsC_UpdateAreaDefault15,
};

/* 0x800FC110 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800FC370 */
extern const TreasureChestContents *g_treasureChestContents[1];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800FC8A4 */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800FA624 */
BackgroundLayerSettings **g_ninoRuinsCBackgroundLayers[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FA664 */
uint32_t *g_ninoRuinsCBackdrops[16] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FB6A0 */
AreaCamera g_ninoRuinsCAreaCameras[16] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FB760 */
MapTileTextures g_ninoRuinsCMapTileTextures = {
    { { 0, 0, 0x1F, 0 },          { 0x20, 0, 0x3F, 0 }, { 0x40, 0, 0x5F, 0 },    { 0x60, 0, 0x7F, 0 },
      { 0x80, 0, 0x9F, 0 },       { 0xA0, 0, 0xBF, 0 }, { 0, 0x20, 0x1F, 0x20 }, { 0x20, 0x20, 0x3F, 0x20 },
      { 0x40, 0x20, 0x5F, 0x20 }, { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 },          { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 },          { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 },          { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 },          { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 },          { 0, 0, 0x1F, 0 },    { 0, 0, 0x1F, 0 },       { 0, 0, 0x1F, 0 } },
    { { 0x20, 0x21, 0x28, 0x29 },
      { 0x10, 0x11, 0x18, 0x19 },
      { 0x22, 0x23, 0x2A, 0x2B },
      { 0x24, 0x25, 0x2C, 0x2D },
      { 0x30, 0x31, 0x38, 0x39 },
      { 0x14, 0x15, 0x1C, 0x1D },
      { 0x12, 0x13, 0x1A, 0x1B },
      { 0x32, 0x33, 0x3A, 0x3B },
      { 0x34, 0x35, 0x3C, 0x3D },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },
      { 0, 0, 0, 0 } }
};

/* 0x800FB860 */
uint32_t g_ninoRuinsCFogLevels[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800FB8E0 */
MapRenderSettings g_ninoRuinsCAreaDrawSettings[16] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};

#if MML2_REGION_JP
/* 0x800FBB48 */
MainDiscSegment g_ninoRuinsCVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },         { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },     { 5, 0, 0, { { 0x01, 0, 4329 } } },
    { 5, 0, 4328, { { 0x01, 0, 6617 } } },   { 5, 0, 6616, { { 0x01, 0, 9441 } } },
    { 5, 0, 0, { { 0x02, 0, 3394 } } },      { 5, 0, 3392, { { 0x02, 0, 5762 } } },
    { 5, 0, 5760, { { 0x02, 0, 10498 } } },  { 5, 0, 0, { { 0x03, 0, 4619 } } },
    { 5, 0, 4616, { { 0x03, 0, 5523 } } },   { 5, 0, 0, { { 0x04, 0, 6092 } } },
    { 5, 0, 0, { { 0x05, 0, 11317 } } },     { 5, 0, 0, { { 0x06, 0, 4662 } } },
    { 5, 0, 4656, { { 0x06, 0, 12254 } } },  { 5, 0, 0, { { 0x07, 0, 6503 } } },
    { 5, 0, 6496, { { 0x07, 0, 10303 } } },  { 5, 0, 10296, { { 0x07, 0, 11287 } } },
    { 5, 0, 11280, { { 0x07, 0, 13943 } } },
};
#else
/* 0x800FBCDC */
MainDiscSegment g_ninoRuinsCVoiceClips[19] = {
    { 5, 0, 0, { { 0, 0, 4128 } } },         { 5, 0, 4128, { { 0, 0, 5520 } } },
    { 5, 0, 5520, { { 0, 0, 11280 } } },     { 5, 0, 0, { { 0x01, 0, 4329 } } },
    { 5, 0, 4328, { { 0x01, 0, 6617 } } },   { 5, 0, 6616, { { 0x01, 0, 9441 } } },
    { 5, 0, 0, { { 0x02, 0, 3394 } } },      { 5, 0, 3392, { { 0x02, 0, 5762 } } },
    { 5, 0, 5760, { { 0x02, 0, 10498 } } },  { 5, 0, 0, { { 0x03, 0, 4619 } } },
    { 5, 0, 4616, { { 0x03, 0, 5563 } } },   { 5, 0, 0, { { 0x04, 0, 6092 } } },
    { 5, 0, 0, { { 0x05, 0, 11317 } } },     { 5, 0, 0, { { 0x06, 0, 4662 } } },
    { 5, 0, 4656, { { 0x06, 0, 12254 } } },  { 5, 0, 0, { { 0x07, 0, 6503 } } },
    { 5, 0, 6496, { { 0x07, 0, 10383 } } },  { 5, 0, 10376, { { 0x07, 0, 11367 } } },
    { 5, 0, 11360, { { 0x07, 0, 14023 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800FBBE0 */
MainDiscSegment g_ninoRuinsCVoiceClipsHigh[49] = {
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
/* 0x800FBD74 */
MainDiscSegment g_ninoRuinsCVoiceClipsHigh[49] = {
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

/* 0x800FBE7C */
EntitySpawn g_ninoRuinsCUnderwaterEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 1, 0, { 96, 96, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, SPAWN_LATE_UPDATE, 0x20, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x800FC784 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FC7A4 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FC7CC */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FC7F4 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FC81C */
extern SceneWord g_eventScene14CameraScript3[10];

/* clang-format off */
/* 0x800FCAC8 */
EntitySpawn g_ninoRuinsCArea2WeightSwitch[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, 0, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, -1536, 0, 128, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCAF0 */
EntitySpawn g_ninoRuinsCArea8Crates[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, 822, 0, 463, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x25, 0, 4, 0, { 0, 0, 0, 0 }, -676, 0, 1280, 0 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCB18 */
EntitySpawn g_ninoRuinsCArea13WeightSwitch[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x01, 0, 0, 0, { 0, 0, 0, 1 }, -512, 0, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,
      2,
      SPAWN_MODEL,
      SPAWN_STAGE_TYPE,
      0x25,
      0,
      4,
      0,
      { 0, 0, 0, 0 },
      -1024,
      0,
      1536,
      0 },
};
/* clang-format on */

/* 0x800FC8BC */
BubblePlacement g_ninoRuinsCArea1BubblePlacements[3] = {
    { 0, 0, 0, 0, 0, 15, 7 },
    { 0, 0, 0, 0, 0, 7, 4 },
    { -384, -112, 1152, 16, 56, 15, 16 },
};

/* 0x800FC8DC */
BubblePlacement g_ninoRuinsCArea2BubblePlacements[8] = {
    { 128, -288, 1536, 16, 112, 31, 7 }, { 128, -384, 1440, 20, 112, 31, 7 }, { 128, -384, 1632, 12, 112, 31, 7 },
    { 128, -480, 1536, 16, 112, 31, 7 }, { 864, -288, 1536, 48, 112, 31, 7 }, { 864, -384, 1440, 44, 112, 31, 7 },
    { 864, -384, 1632, 52, 112, 31, 7 }, { 864, -480, 1536, 48, 112, 31, 7 },
};

/* 0x800FC92C */
BubblePlacement g_ninoRuinsCArea5BubblePlacements[3] = {
    { -128, -16, 128, 0, 64, 15, 15 },
    { -128, -16, 128, 0, 64, 7, 7 },
    { -128, -16, 128, 0, 64, 7, 7 },
};

/* 0x800FC94C */
BubblePlacement g_ninoRuinsCArea7BubblePlacements[3] = {
    { 128, -192, 640, 0, 64, 15, 15 },
    { 128, -192, 640, 0, 64, 15, 7 },
    { -128, -16, 128, 0, 64, 7, 7 },
};

/* 0x800FC96C */
BubblePlacement g_ninoRuinsCArea8BubblePlacements[3] = {
    { -1408, -112, 352, 0, 64, 15, 7 },
    { -1408, -112, 352, 0, 64, 15, 3 },
    { -1408, -112, 352, 0, 64, 7, 3 },
};

/* 0x800FC98C */
BubblePlacement g_ninoRuinsCArea9BubblePlacements[3] = {
    { 128, -16, 128, 0, 64, 15, 7 },
    { 2944, -96, 128, 48, 64, 15, 3 },
    { 2944, -96, 128, 48, 64, 7, 7 },
};

/* 0x800FC9AC */
BubblePlacement g_ninoRuinsCArea12BubblePlacements[2] = {
    { 128, -16, -384, 0, 64, 15, 7 },
    { 1152, -16, 384, 0, 0, 15, 15 },
};

/* 0x800FC9C0 */
BubblePlacement g_ninoRuinsCArea13BubblePlacements[8] = {
    { 512, -288, 864, 32, 112, 31, 7 }, { 416, -384, 864, 36, 112, 31, 7 }, { 608, -384, 864, 28, 112, 31, 7 },
    { 512, -480, 864, 32, 112, 31, 7 }, { 512, -288, 160, 0, 112, 31, 7 },  { 416, -384, 160, -4, 112, 31, 7 },
    { 608, -384, 160, 4, 112, 31, 7 },  { 512, -480, 160, 0, 112, 31, 7 },
};

/* 0x800FCA10 */
BubblePlacement g_ninoRuinsCArea14BubblePlacements[9] = {
    { -384, -16, -640, 0, 32, 15, 10 }, { -384, -112, -640, 0, 32, 15, 10 }, { -384, -192, -640, 0, 32, 15, 10 },
    { -128, -16, -640, 0, 32, 15, 10 }, { -128, -112, -640, 0, 32, 15, 10 }, { -128, -192, -640, 0, 32, 15, 10 },
    { 128, -16, -640, 0, 32, 15, 10 },  { 128, -112, -640, 0, 32, 15, 10 },  { 128, -192, -640, 0, 32, 15, 10 },
};

/* 0x800FCA6C */
BubblePlacement g_ninoRuinsCNoBubblePlacements[1] = {
    { 0, 0, 0, 0, 0, 0, -1 },
};

/* 0x800FCA78 */
BubblePlacement *g_ninoRuinsCUnderwaterBubblePlacements[16] = {
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea1BubblePlacements,  g_ninoRuinsCArea2BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea5BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCArea7BubblePlacements,  g_ninoRuinsCArea8BubblePlacements,
    g_ninoRuinsCArea9BubblePlacements,  g_ninoRuinsCNoBubblePlacements,     g_ninoRuinsCNoBubblePlacements,
    g_ninoRuinsCArea12BubblePlacements, g_ninoRuinsCArea13BubblePlacements, g_ninoRuinsCArea14BubblePlacements,
    g_ninoRuinsCNoBubblePlacements,
};

/* 0x800FCAB8 */
signed char g_ninoRuinsCUnderwaterBubblePlacementCounts[16] = {
    1, 3, 8, 1, 1, 3, 1, 3, 3, 3, 1, 1, 2, 8, 9, 1,
};

void SpawnNinoRuinsCEntities(SmallEntity *spawner);

/* 0x800FCB40 in DAT/ST37T.BIN */
SmallEntityFunc g_ninoRuinsCEnvironmentStates[] = {
    SpawnNinoRuinsCEntities,
    RunNinoRuinsCCurrentsAndBubbles,
};
