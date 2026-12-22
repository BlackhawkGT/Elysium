#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "miitan_callbacks.h"
#include "nino_ruins_bubbles.h"
#include "nino_ruins_map.h"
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

void UpdateScreenWave(Unit *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateAttachedGlow(Unit *self);
void UpdateHomingSparkBall_NinoRuins(SceneObject *self);
void UpdateHomingEnergyBall(SceneObject *self);
void UpdateHomingTorpedo(SceneObject *self);
void UpdateEnergyBallShot(SceneObject *self);
void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateNinoRuinsFish(Actor *self);
void UpdateMandomantal(Actor *self);
void UpdateBouncingDebris(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateCrate(Model *self);
void UpdateJuunid(Model *self);
void UpdateUnderwaterBubbles(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateGolbeshSprayShot(SceneObject *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust(SmallEntity *self);
void UpdateNinoRuinsDEnvironment(SmallEntity *self);
void UpdateGrayParticleBurst(SmallEntity *self);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);
void NinoRuinsD_UpdateAreaDefault(StageEventState *state);
void UpdateNinoRuinsArea1(StageEventState *state);
void UpdateNinoRuinsD_Area2(StageEventState *state);
void UpdateNinoRuinsD_Area3(StageEventState *state);
void NinoRuinsD_UpdateAreaDefault2(StageEventState *state);
void UpdateNinoRuinsD_Area5(StageEventState *state);
void UpdateNinoRuinsD_Area6(StageEventState *state);
void UpdateNinoRuinsD_Area7(StageEventState *state);
void UpdateNinoRuinsD_Area8(StageEventState *state);
void NinoRuinsD_UpdateAreaDefault3(StageEventState *state);
void UpdateNinoRuinsD_Area10(StageEventState *state);
void UpdateNinoRuinsD_Area11(StageEventState *state);
void UpdateNinoRuinsD_Area12(StageEventState *state);

/* 0x800FC2F4 */
ActorFunc g_ninoRuinsDGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800FC2F8 */
ActorFunc g_ninoRuinsDTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x800FC2FC */
ActorFunc g_ninoRuinsDNinoRuinsFishSubtypes[] = {
    UpdateNinoRuinsFish,
};

/* 0x800FC304 */
ActorFunc g_ninoRuinsDMandomantalSubtypes[] = {
    UpdateMandomantal,
};

/* 0x800FC50C */
ModelFunc g_ninoRuinsDMiitanSubtypes[] = {
    UpdateMiitan,
};

/* 0x800FC514 */
ModelFunc g_ninoRuinsDRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x800FC518 */
ModelFunc g_ninoRuinsDCrateSubtypes[] = {
    UpdateCrate,
};

/* 0x800FC51C */
ModelFunc g_ninoRuinsDModelType45Subtypes[] = {
    UpdateJuunid,
};

/* 0x800FC520 */
ModelFunc g_ninoRuinsDModelType48Subtypes[] = {
    UpdateUnderwaterBubbles,
};

/* 0x800FC6A8 */
SceneObjectFunc g_ninoRuinsDObjectTypes[] = {
    UpdateEnergyBallShot,
    0,
    0,
    0,
    0,
    UpdateFlameSpray,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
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
    UpdateGolbeshSprayShot,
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
    UpdateHomingSparkBall_NinoRuins,
};

/* 0x800FC768 */
UnitFunc g_ninoRuinsDUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, UpdateEnergyBallBurst, 0, UpdateScreenWave, 0, 0, 0, 0, 0,
};

/* 0x800FC7A8 */
SmallEntityFunc g_ninoRuinsDSmallTypes[] = {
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
    UpdateNinoRuinsDEnvironment,
    0,
    0,
    0,
    0,
    UpdateGrayParticleBurst,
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

/* 0x800FD43C */
EventSceneStepFunc g_ninoRuinsDEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14, 0,
};

/* 0x800FDAE4 */
StageAreaUpdate g_ninoRuinsDAreaUpdatesStory10To20[] = {
    NinoRuinsD_UpdateAreaDefault,  UpdateNinoRuinsArea1,          UpdateNinoRuinsD_Area2,  UpdateNinoRuinsD_Area3,
    NinoRuinsD_UpdateAreaDefault2, UpdateNinoRuinsD_Area5,        UpdateNinoRuinsD_Area6,  UpdateNinoRuinsD_Area7,
    UpdateNinoRuinsD_Area8,        NinoRuinsD_UpdateAreaDefault3, UpdateNinoRuinsD_Area10, UpdateNinoRuinsD_Area11,
    UpdateNinoRuinsD_Area12,
};

/* 0x800FDB18 */
StageAreaUpdate g_ninoRuinsDAreaUpdatesStory0To9[] = {
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
    DoNothing, DoNothing, DoNothing, DoNothing, DoNothing, DoNothing,
};

void UpdateElectricBall(Model *self);

/* 0x800FC524 */
ModelFunc g_ninoRuinsDModelType5ASubtypes[] = {
    UpdateElectricBall,
};

extern ModelFunc g_ninoRuinsDBouncingDebrisSubtypes[];

/* 0x800FC508 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_ninoRuinsDEmptyModelSubtypes[1] = { 0 };

/* 0x800FC528 */
ModelFunc *g_ninoRuinsDModelTypes[96] = {
    /* 0x00 */ g_ninoRuinsDEmptyModelSubtypes,
    0,
    0,
    0,
    g_ninoRuinsDMiitanSubtypes,
    g_ninoRuinsDBouncingDebrisSubtypes,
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
    g_ninoRuinsDRuinsElevatorSubtypes,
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
    g_ninoRuinsDCrateSubtypes,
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
    g_ninoRuinsDModelType45Subtypes,
    0,
    0,
    /* 0x48 */ g_ninoRuinsDModelType48Subtypes,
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
    g_ninoRuinsDModelType5ASubtypes,
    0,
    0,
    0,
    0,
    0
};

/* 0x800FD008 */
SpawnTrigger g_ninoRuinsDArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FD010 */
SpawnTrigger *g_ninoRuinsDSpawnTriggers[14] = { g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers,
                                                g_ninoRuinsDArea0SpawnTriggers, g_ninoRuinsDArea0SpawnTriggers };

/* 0x800FC510 */
ModelFunc g_ninoRuinsDBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

extern ActorFunc g_ninoRuinsDNorieibiSubtypes[];

/* 0x800FC2F0 */
ActorFunc g_ninoRuinsDEmptyActorSubtypes[1] = {
    0,
};

/* 0x800FC308 */
ActorFunc *g_ninoRuinsDActorTypes[128] = {
    g_ninoRuinsDEmptyActorSubtypes,
    0,
    0,
    0,
    g_ninoRuinsDGolbeshSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsDTreasureChestSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsDNinoRuinsFishSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_ninoRuinsDNorieibiSubtypes,
    0,
    g_ninoRuinsDMandomantalSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
};

/* 0x800FDB4C */
StageAreaUpdate *g_ninoRuinsDAreaUpdates[21] = {
    g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,
    g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,
    g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory0To9,
    g_ninoRuinsDAreaUpdatesStory0To9,   g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20,
    g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20,
    g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20,
    g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20, g_ninoRuinsDAreaUpdatesStory10To20,
};

/* 0x800FE630 */
BubblePlacement g_ninoRuinsDArea1BubblePlacements[3] = {
    { 768, 0, -1536, 0, 0, 15, 15 },
    { 768, 0, -1536, 0, 0, 7, 15 },
    { 432, 0, 2240, 0, 0, 15, 15 },
};

/* 0x800FE650 */
BubblePlacement g_ninoRuinsDArea2BubblePlacements[5] = {
    { 0, 0, 0, 0, 0, 15, 15 },     { 128, -16, -368, 0, 64, 15, 10 }, { 1440, -480, -512, 56, 48, 15, 15 },
    { 464, 0, 960, 0, 0, 15, 15 }, { -568, 0, -1160, 0, 0, 15, 15 },
};

/* 0x800FE684 */
BubblePlacement g_ninoRuinsDArea3BubblePlacements[6] = {
    { -256, 0, 0, 0, 0, 15, 15 }, { -256, 0, 0, 0, 0, 7, 15 }, { -256, 0, 0, 0, 0, 7, 10 },
    { -256, 0, 0, 0, 0, 7, 8 },   { -256, 0, 0, 0, 0, 7, 8 },  { -256, 0, 0, 0, 0, 7, 8 },
};

/* 0x800FE6C0 */
BubblePlacement g_ninoRuinsDArea5BubblePlacements[4] = {
    { 704, 0, 0, 0, 0, 15, 15 },
    { 704, 0, 0, 0, 0, 7, 15 },
    { -896, 0, 2576, 0, 0, 15, 15 },
    { -896, 0, 2576, 0, 0, 7, 15 },
};

/* 0x800FE6E8 */
BubblePlacement g_ninoRuinsDArea6BubblePlacements[2] = {
    { 256, 0, 1136, 0, 0, 15, 15 },
    { 256, 0, 1136, 0, 0, 7, 15 },
};

/* 0x800FE6FC */
BubblePlacement g_ninoRuinsDArea7BubblePlacements[4] = {
    { 1152, 0, 0, 0, 0, 15, 15 },
    { 1152, 0, 0, 0, 0, 7, 15 },
    { 512, 0, 1152, 0, 0, 15, 15 },
    { 512, 0, 1152, 0, 0, 7, 15 },
};

/* 0x800FE724 */
BubblePlacement g_ninoRuinsDArea8BubblePlacements[5] = {
    { -2336, 0, -240, 0, 0, 15, 15 }, { -544, 0, 3824, 0, 0, 15, 15 }, { 1072, 0, 592, 0, 0, 15, 15 },
    { 2576, 0, -336, 0, 0, 15, 15 },  { 2784, 0, 1408, 0, 0, 15, 15 },
};

/* 0x800FE758 */
BubblePlacement g_ninoRuinsDArea9BubblePlacements[2] = {
    { 0, 0, 512, 0, 0, 15, 7 },
    { 0, 0, 512, 0, 0, 7, 7 },
};

/* 0x800FE76C */
BubblePlacement g_ninoRuinsDArea10BubblePlacements[2] = {
    { 256, 0, -256, 0, 0, 15, 7 },
    { 256, 0, -256, 0, 0, 7, 7 },
};

/* 0x800FE780 */
BubblePlacement g_ninoRuinsDArea11BubblePlacements[3] = {
    { -960, 0, 3008, 0, 0, 15, -1 },
    { 1536, 0, -1488, 0, 0, 15, -1 },
    { -864, 0, 128, 0, 0, 15, -1 },
};

/* 0x800FE7A0 */
BubblePlacement g_ninoRuinsDNoBubblePlacements[1] = {
    { 0, 0, 0, 0, 0, 0, -1 },
};

/* 0x800FE7AC */
BubblePlacement *g_ninoRuinsDUnderwaterBubblePlacements[13] = {
    g_ninoRuinsDNoBubblePlacements,    g_ninoRuinsDArea1BubblePlacements,  g_ninoRuinsDArea2BubblePlacements,
    g_ninoRuinsDArea3BubblePlacements, g_ninoRuinsDNoBubblePlacements,     g_ninoRuinsDArea5BubblePlacements,
    g_ninoRuinsDArea6BubblePlacements, g_ninoRuinsDArea7BubblePlacements,  g_ninoRuinsDArea8BubblePlacements,
    g_ninoRuinsDArea9BubblePlacements, g_ninoRuinsDArea10BubblePlacements, g_ninoRuinsDArea11BubblePlacements,
    g_ninoRuinsDNoBubblePlacements,
};

/* clang-format off */
/* 0x800FC89C */
EntitySpawn g_ninoRuinsDArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 8, 0, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC8D8 */
EntitySpawn g_ninoRuinsDArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,  0, 0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC914 */
EntitySpawn g_ninoRuinsDArea2Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },   0,   -1,    0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 44, 0, { 0, 0, 0, 0 },   0, -864, 3328,     0 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },   0,    0,    0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  0, 0, { MESSAGE_NINO_RUINS_D_HIGH_DOOR, 0, 10, 0 }, 0,    0,    0, 0x59C }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC978 */
EntitySpawn g_ninoRuinsDArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC9B4 */
EntitySpawn g_ninoRuinsDArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 8, 0, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FC9F0 */
EntitySpawn g_ninoRuinsDArea5Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  1024, -1,  0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,  0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 7, 0, { MESSAGE_NINO_RUINS_D_CANNOT_BREAK_WALL, 0, 10, 0 }, 160, -1, -1, 0x5A1 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA40 */
EntitySpawn g_ninoRuinsDArea6Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },    0,   -1, 1024, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x02, 0x45, 0, 1, 0, { 0, 0, 0, 0 }, 1024, -256, 1024, 0 }, /* Juunid */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },    0,    0,    0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCA90 */
EntitySpawn g_ninoRuinsDArea7Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 }, 0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 45, 0, { 0, 0, 0, 0 }, 0,  0, -2176, 2048 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 }, 0,  0,     0,    0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCAE0 */
EntitySpawn g_ninoRuinsDArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   0, -1, 0,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },   0,  0, 0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 4, 0, { MESSAGE_NINO_RUINS_D_DOOR_ABOVE_ENTRANCE, 0, 10, 0 }, 0, -1, 0, 0x59D }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCB30 */
EntitySpawn g_ninoRuinsDArea9Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     0, -1, 0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 46, 0, { 0, 0, 0, 0 }, -1024,  0, 0, 3072 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },     0,  0, 0,    0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCB80 */
EntitySpawn g_ninoRuinsDArea10Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0,  0, 0, 0 }, /* area setup and bubbles */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCBBC */
EntitySpawn g_ninoRuinsDArea11Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },     0,    -1,  512,     0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 47, 0, { 0, 0, 0, 0 }, -3072, -1536,    0,  2048 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x02, 0x15, 0, 48, 0, { 0, 0, 0, 0 },  2048, -1536, 2048,  2048 }, /* treasure chest */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL,  0x02, 0x0A, 0,  0, 0, { 0, 0, 0, 0 },     0,     0,    0,     0 }, /* area setup and bubbles */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 13, 0, { MESSAGE_NINO_RUINS_D_HUGE_FIELD, 0, 10, 1 }, 146,    -1,   -1, 0x59E }, /* message trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 13, 0, { MESSAGE_NINO_RUINS_D_HUGE_FIELD_2, 0, 10, 0 }, 146,    -1,   -1, 0x59F }, /* message trigger */
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0,  6, 0, { MESSAGE_NINO_RUINS_D_KEY_ON_PILLAR, 0, 10, 32 },  0,    -1,    0, 0x5A0 }, /* message trigger */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FCC5C */
EntitySpawn g_ninoRuinsDArea12Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  0, -1,     0,    0 }, /* MegaMan */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 10, 1, 0, 0 }, 0,  0, -1024, 2048 }, /* ruins elevator */
    { LIST_END },
};
/* clang-format on */

/* 0x800FCC98 */
EntitySpawn *g_ninoRuinsDAreaEntities[13] = {
    g_ninoRuinsDArea0Entities, g_ninoRuinsDArea1Entities, g_ninoRuinsDArea2Entities,  g_ninoRuinsDArea3Entities,
    g_ninoRuinsDArea4Entities, g_ninoRuinsDArea5Entities, g_ninoRuinsDArea6Entities,  g_ninoRuinsDArea7Entities,
    g_ninoRuinsDArea8Entities, g_ninoRuinsDArea9Entities, g_ninoRuinsDArea10Entities, g_ninoRuinsDArea11Entities,
    g_ninoRuinsDArea12Entities
};

/* clang-format off */
/* 0x800FD048 */
AreaDoor g_ninoRuinsDArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38,  1, { 0, 0, 464, 2048 },   { 1024, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 10, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};

/* 0x800FD090 */
AreaDoor g_ninoRuinsDArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 0, { 1024, 0, -2000, 0 }, { 0, 0, 464, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 2, { -464, 0, 2560, 1024 },  { 2512, -3168, -1024, 1024 } },
    { LIST_END },
};

/* 0x800FD0D8 */
AreaDoor g_ninoRuinsDArea2Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 1, { 2512, -3168, -1024, 3072 }, { -464, 0, 2560, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 3, { 0, 0, -2512, 0 },        { 0, 0, 2000, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 5, { -2512, -864, 1024, 1024 },  { 2512, 0, 512, 1024 } },
    { LIST_END },
};

/* 0x800FD138 */
AreaDoor g_ninoRuinsDArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 2, { 0, 0, 2000, 2048 },  { 0, 0, -2512, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 4, { 0, 0, -2000, 0 }, { 0, 0, 464, 0 } },
    { LIST_END },
};

/* 0x800FD180 */
AreaDoor g_ninoRuinsDArea4Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38,  3, { 0, 0, 464, 2048 },   { 0, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x37, 15, { 0, 0, -1024, 2048 }, { 0, 0, -512, 2048 } },
    { LIST_END },
};

/* 0x800FD1C8 */
AreaDoor g_ninoRuinsDArea5Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 2, { 2512, 0, 512, 3072 },   { -2512, -864, 1024, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 6, { 1024, 0, -2000, 0 }, { 0, 0, 2512, 0 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 8, { -2512, 0, 2560, 1024 }, { 4560, -3168, 512, 1024 } },
    { LIST_END },
};

/* 0x800FD228 */
AreaDoor g_ninoRuinsDArea6Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 5, { 0, 0, 2512, 2048 },     { 1024, 0, -2000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 7, { 1024, 0, -2512, 0 }, { 0, 0, 1488, 0 } },
    { LIST_END },
};

/* 0x800FD270 */
AreaDoor g_ninoRuinsDArea7Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 6, { 0, 0, 1488, 2048 }, { 1024, 0, -2512, 2048 } },
    { LIST_END },
};

/* 0x800FD2A0 */
AreaDoor g_ninoRuinsDArea8Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38,  5, { 4560, -3168, 512, 3072 },  { -2512, 0, 2560, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38,  9, { -4560, -3168, 512, 1024 }, { 464, 0, 0, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 10, { -2048, 0, -976, 0 },    { 0, 0, 976, 0 } },
    { LIST_END },
};

/* 0x800FD300 */
AreaDoor g_ninoRuinsDArea9Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 8, { 464, 0, 0, 3072 }, { -4560, -3168, 512, 3072 } },
    { LIST_END },
};

/* 0x800FD330 */
AreaDoor g_ninoRuinsDArea10Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38,  8, { 0, 0, 976, 2048 },  { -2048, 0, -976, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 11, { 0, 0, -976, 0 }, { 0, 0, 5584, 0 } },
    { LIST_END },
};

/* 0x800FD378 */
AreaDoor g_ninoRuinsDArea11Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 10, { 0, 0, 5584, 2048 },  { 0, 0, -976, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 12, { 0, 0, -5584, 0 }, { 0, 0, 464, 0 } },
    { LIST_END },
};

/* 0x800FD3C0 */
AreaDoor g_ninoRuinsDArea12Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x38, 11, { 0, 0, 464, 2048 },   { 0, 0, -5584, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x35,  3, { 0, 0, -1024, 2048 }, { 0, 0, -1024, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FD408 */
AreaDoor *g_ninoRuinsDAreaDoors[13] = { g_ninoRuinsDArea0Doors, g_ninoRuinsDArea1Doors,  g_ninoRuinsDArea2Doors,
                                        g_ninoRuinsDArea3Doors, g_ninoRuinsDArea4Doors,  g_ninoRuinsDArea5Doors,
                                        g_ninoRuinsDArea6Doors, g_ninoRuinsDArea7Doors,  g_ninoRuinsDArea8Doors,
                                        g_ninoRuinsDArea9Doors, g_ninoRuinsDArea10Doors, g_ninoRuinsDArea11Doors,
                                        g_ninoRuinsDArea12Doors };

/* 0x800FD89C */
PaletteFadeKey g_ninoRuinsDPaletteFade0Steps[3] = {
    { 0xA0, 0x00, 1, 0 },
    { 0xA1, 0x00, 30, 0 },
    { 0xA2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FD8A8 */
PaletteFadeKey g_ninoRuinsDPaletteFade1Steps[3] = {
    { 0xB0, 0x00, 1, 0 },
    { 0xB1, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x800FD8B4 */
StagePaletteFade g_ninoRuinsDPaletteFades[2] = { { g_ninoRuinsDPaletteFade0Steps, 0 },
                                                 { g_ninoRuinsDPaletteFade1Steps, 0 } };

void UpdateNorieibi(Actor *self);
void UpdateNorieibi_Variant1(Actor *self);

/* 0x800FC300 */
ActorFunc g_ninoRuinsDNorieibiSubtypes[] = {
    UpdateNorieibi,
#if MML2_REGION_US
    UpdateNorieibi_Variant1,
#endif
};

/* 0x800FDEB0 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800FE110 */
extern const TreasureChestContents *g_treasureChestContents[1];

void CrumbleDust_Variant0(SmallEntity *self);
void SpawnBrokenMapPieceAndDrawGrid(SmallEntity *self);

/* 0x800FE858 */
extern SmallEntityFunc g_crumbleDustVariants[];

/* 0x800FEAC8 */
extern MapItemMarker g_ninoRuinsNoMapMarkers[1];

/* 0x800FEAD0 */
extern MapItemMarker g_ninoRuinsRoom9MapMarkers[2];

/* 0x800FEAE0 */
extern MapItemMarker g_ninoRuinsRoom11MapMarkers[2];

/* 0x800FEAF0 */
extern MapItemMarker g_ninoRuinsRoom12MapMarkers[2];

/* 0x800FEB00 */
extern MapItemMarker g_ninoRuinsRoom18MapMarkers[2];

/* 0x800FEB10 */
extern MapItemMarker g_ninoRuinsRoom31MapMarkers[2];

/* 0x800FEB20 */
extern MapItemMarker g_ninoRuinsRoom33MapMarkers[2];

/* 0x800FEB30 */
extern MapItemMarker g_ninoRuinsRoom38MapMarkers[2];

/* 0x800FEB40 */
extern MapItemMarker g_ninoRuinsRoom43MapMarkers[2];

/* 0x800FEB50 */
extern MapItemMarker g_ninoRuinsRoom45MapMarkers[2];

/* 0x800FEB60 */
extern MapItemMarker g_ninoRuinsRoom47MapMarkers[3];

/* 0x800FEB78 */
extern MapItemMarker *g_ninoRuinsMapMarkers[];

/* clang-format off */
/* 0x800FCCCC */
GroupSpawn g_ninoRuinsDSpawnGroup0[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  928, -512, 512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1120, -512, 768, 0, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  928, -256, 768, 0, 2 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 1120, -256, 512, 0, 3 },
    { LIST_END }
};

/* 0x800FCD44 */
GroupSpawn g_ninoRuinsDSpawnGroup1[] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 1, 0, 0, 0 }, -256, -128,  -256,    0,  4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 0, 0, 0, { 1, 0, 0, 0 },  256, -256,   256, 1024,  5 },
    { LIST_END },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -512, -128,   512,    0,  4 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -256, -128,   768,  256,  5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },    0, -256,  1024,  512,  6 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  512, -256,  1280,  768,  7 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  768, -192,  1536, 1024,  8 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  640,  -64,     0, 1280,  9 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  208,  -64,  1280, 2064, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -432, -512,   640, 2144, 11 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -608, -512, -1536, 3520, 12 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  352, -128, -1248,   64, 13 },
    { LIST_END }
#endif
};

/* 0x800FCD8C */
GroupSpawn g_ninoRuinsDSpawnGroup2[4] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  128, -512, -1280, 2048,  6 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  128, -512, -1280, 2048, 14 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -512, -1024, 2048,  7 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -512, -1024, 2048, 15 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },    0,    0,  -512, 2048,  8 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },    0,    0,  -512, 2048, 16 },
#endif
    { LIST_END }
};

/* 0x800FCDEC */
GroupSpawn g_ninoRuinsDSpawnGroup3[4] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  128, -256, -1280,    0,  6 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  128, -256, -1280,    0, 14 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -256, -1024,    0,  7 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -128, -256, -1024,    0, 15 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },    0,    0,  -512, 2048,  8 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },    0,    0,  -512, 2048, 16 },
#endif
    { LIST_END }
};

/* 0x800FCE4C */
GroupSpawn g_ninoRuinsDSpawnGroup4[4] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1120,    0,  512, 3072,  9 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 },  1120,    0,  512, 3072, 17 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -936, -256, 2604, 3072, 10 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -936, -256, 2604, 3072, 18 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -256, 2563, 3072, 11 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -256, 2563, 3072, 19 },
#endif
    { LIST_END }
};

/* 0x800FCEAC */
GroupSpawn g_ninoRuinsDSpawnGroup5[4] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },  1120,    0,  512, 3072,  9 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 },  1120,    0,  512, 3072, 17 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -936, -256, 2604, 3072, 10 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  -936, -256, 2604, 3072, 18 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -256, 2563, 3072, 11 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -2304, -256, 2563, 3072, 19 },
#endif
    { LIST_END }
};

/* 0x800FCF0C */
GroupSpawn g_ninoRuinsDSpawnGroup6[2] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 1043, 0, -1979, 2048, 12 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 1043, 0, -1979, 2048, 20 },
#endif
    { LIST_END }
};

/* 0x800FCF3C */
GroupSpawn g_ninoRuinsDSpawnGroup7[2] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 1043, 0, -1979, 2048, 12 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 1, { 0, 0, 0, 0 }, 1043, 0, -1979, 2048, 20 },
#endif
    { LIST_END }
};

/* 0x800FCF6C */
GroupSpawn g_ninoRuinsDSpawnGroup8[5] = {
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },    65, -3168, 236, 3072, 13 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },    65, -3168, 236, 3072, 21 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1755, -3168, 236, 3072, 14 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1755, -3168, 236, 3072, 22 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  1826, -3168, 864, 3072, 15 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 },  1826, -3168, 864, 3072, 23 },
#endif
#if MML2_REGION_JP
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1446, -3168, 864, 3072, 16 },
#else
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, -1446, -3168, 864, 3072, 24 },
#endif
    { LIST_END }
};
/* clang-format on */

#if MML2_REGION_US
/* clang-format off */
/* 0x800FE210 in the US version, which adds this group */
GroupSpawn g_ninoRuinsDSpawnGroup9[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -256, -128,   768,  256,  5 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  512, -256,  1280,  768,  7 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  208,  -64,  1280, 2064, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 }, -608, -512, -1536, 3520, 12 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x77, 1, 0, 0, { 9, 0, 0, 0 },  352, -128, -1248,   64, 13 },
    { LIST_END }
};
/* clang-format on */
#endif

/* 0x800FCFE4 */
GroupSpawn *g_ninoRuinsDSpawnGroups[] = {
    g_ninoRuinsDSpawnGroup0, g_ninoRuinsDSpawnGroup1, g_ninoRuinsDSpawnGroup2,
    g_ninoRuinsDSpawnGroup3, g_ninoRuinsDSpawnGroup4, g_ninoRuinsDSpawnGroup5,
    g_ninoRuinsDSpawnGroup6, g_ninoRuinsDSpawnGroup7, g_ninoRuinsDSpawnGroup8,
#if MML2_REGION_US
    g_ninoRuinsDSpawnGroup9,
#endif
};

/* 0x800FC82C */
BackgroundLayerSettings **g_ninoRuinsDBackgroundLayers[14] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FC864 */
uint32_t *g_ninoRuinsDBackdrops[14] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FD47C */
AreaCamera g_ninoRuinsDAreaCameras[14] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FD524 */
MapTileTextures g_ninoRuinsDMapTileTextures = {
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

/* 0x800FD624 */
uint32_t g_ninoRuinsDFogLevels[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                       0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800FD6A4 */
MapRenderSettings g_ninoRuinsDAreaDrawSettings[14] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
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
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 8, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};

#if MML2_REGION_JP
/* 0x800FD8C4 */
MainDiscSegment g_ninoRuinsDVoiceClips[19] = {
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
/* 0x800FEB84 */
MainDiscSegment g_ninoRuinsDVoiceClips[19] = {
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
/* 0x800FD95C */
MainDiscSegment g_ninoRuinsDVoiceClipsHigh[49] = {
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
/* 0x800FEC1C */
MainDiscSegment g_ninoRuinsDVoiceClipsHigh[49] = {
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
/* 0x800FDBA0 */
EntitySpawn g_ninoRuinsDUnderwaterEntities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_UNIT,  SPAWN_STAGE_TYPE,  0x0A, 0, 1, 0, { 96, 96, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL, SPAWN_LATE_UPDATE, 0x20, 0, 0, 0, { 0, 0, 0, 0 },     0, 0, 0, 0 },
};
/* clang-format on */

#if MML2_REGION_US
/* clang-format off */
/* 0x800FEE88 in the US version only; nothing reads it */
EntitySpawn g_ninoRuinsDUnusedUnderwaterFish[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 0, 0, 0, 0 }, 0, -128, 0,   0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 1, 0, 0, 0 }, 0, -384, 0, 256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 2, 0, 0, 0 }, 0, -640, 0, 512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 3, 0, 0, 0 }, 0, -896, 0, 768 },
};
/* clang-format on */
#endif

/* clang-format off */
/* 0x800FDBC8 */
EntitySpawn g_ninoRuinsDArea7Fish[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 0, 0, 0, 0 }, 0, -128, 0,   0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 1, 0, 0, 0 }, 0, -384, 0, 256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 2, 0, 0, 0 }, 0, -640, 0, 512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 3, 0, 0, 0 }, 0, -896, 0, 768 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FDC18 */
EntitySpawn g_ninoRuinsDArea8Fish[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 0, 0, 0, 0 }, 0,  -128, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 1, 0, 0, 0 }, 0,  -384, 0,  256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 2, 0, 0, 0 }, 0,  -640, 0,  512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 3, 0, 0, 0 }, 0,  -896, 0,  768 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 4, 0, 0, 0 }, 0,  -256, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 5, 0, 0, 0 }, 0,  -512, 0, 1280 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 6, 0, 0, 0 }, 0,  -768, 0, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 4, 0, 0, 0 }, 0, -1024, 0, 1792 },
};
/* clang-format on */

/* clang-format off */
/* 0x800FDCB8 */
EntitySpawn g_ninoRuinsDMandomantalAndFish[17] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x79, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, 0, 1280 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 0, 0, 0, 0 }, 0, -128, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 1, 0, 0, 0 }, 0, -136, 0,  256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 2, 0, 0, 0 }, 0, -144, 0,  512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 3, 0, 0, 0 }, 0, -152, 0,  768 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 4, 0, 0, 0 }, 0, -160, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 5, 0, 0, 0 }, 0, -168, 0, 1280 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 6, 0, 0, 0 }, 0, -176, 0, 1536 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 4, 0, 0, 0 }, 0, -184, 0, 1792 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 5, 0, 0, 0 }, 0, -192, 0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 6, 0, 0, 0 }, 0, -200, 0, 2304 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 0, 0, 0, 0 }, 0, -208, 0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 1, 0, 0, 0 }, 0, -216, 0,  256 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 2, 0, 0, 0 }, 0, -224, 0,  512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 3, 0, 0, 0 }, 0, -232, 0,  768 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 4, 0, 0, 0 }, 0, -240, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x42, 0, 0, 0, { 5, 0, 0, 0 }, 0, -248, 0, 1280 },
};
/* clang-format on */

/* 0x800FE510 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FE530 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x800FE558 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x800FE580 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x800FE5A8 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800FE7E0 */
signed char g_ninoRuinsDUnderwaterBubblePlacementCounts[16] = { 1, 3, 5, 6, 1, 4, 1, 4, 5, 2, 2, 3, 1, 0, 0, 0 };

void SpawnNinoRuinsDEntities(SmallEntity *spawner);

/* 0x800FE82C in DAT/ST38T.BIN */
SmallEntityFunc g_ninoRuinsDEnvironmentStates[] = {
    SpawnNinoRuinsDEntities,
    RunNinoRuinsDBubbles,
};
