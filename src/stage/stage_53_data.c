#include "background_layer_data.h"
#include "area_signal.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "stage_tables.h"
#include "state_tables.h"

#include "player.h"
#include "scene_actors.h"
#include "tron_story.h"
#include "area_camera.h"
#include "entity_spawn.h"
#include "map_render_settings.h"
#include "scalar_types.h"
#include "main_disc.h"

void UpdateGemeinschaftGlydeCar_TrainScenes(Actor *self);
void UpdateTron_TrainScenes_Variant1(Actor *self);
void UpdateTron_TrainScenes(Actor *self);
void UpdateTron_Stage5301_TrainScenes(Actor *self);
void UpdateTron_TrainScenes_Variant2(Actor *self);
void UpdateBola_TrainScenes(Actor *self);
void UpdateBirdbot_TrainScenes(Actor *self);
void UpdateKlaymoor_TrainScenes(Actor *self);
void UpdateGlyde_TrainScenes(Actor *self);
void UpdateGlyde_TrainScenes_Variant1(Actor *self);
void UpdateTeisel_TrainScenes(Actor *self);
void UpdateTeisel_TrainScenes_Variant1(Actor *self);
void UpdateTeisel_TrainScenes_Variant2(Actor *self);
void UpdateGemeinschaft_TrainScenes(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateDamagedShipSmoke(Model *self);
void UpdateCalincaTrain_TrainScenes(Model *self);

/* 0x800EDBFC */
ActorFunc g_stage53TronSubtypes[] = {
    UpdateTron_TrainScenes,
    UpdateTron_TrainScenes_Variant1,
    UpdateTron_TrainScenes_Variant2,
};

ActorFunc g_stage5301Stage53TronSubtypes[] = {
    UpdateTron_Stage5301_TrainScenes,
    UpdateTron_TrainScenes_Variant1,
    UpdateTron_TrainScenes_Variant2,
};

/* 0x800EDC08 in DAT/ST5301T.BIN */
ActorFunc g_stage53BolaSubtypes[] = {
    UpdateBola_TrainScenes,
};

/* 0x800EDC0C in DAT/ST5301T.BIN */
ActorFunc g_stage53BirdbotSubtypes[] = {
    UpdateBirdbot_TrainScenes,
};

/* 0x800EDC10 in DAT/ST5301T.BIN */
ActorFunc g_stage53KlaymoorSubtypes[] = {
    UpdateKlaymoor_TrainScenes,
};

/* 0x800EDC14 in DAT/ST5301T.BIN */
ActorFunc g_stage53GlydeSubtypes[] = {
    UpdateGlyde_TrainScenes,
    UpdateGlyde_TrainScenes_Variant1,
};

/* 0x800EDC1C in DAT/ST5301T.BIN */
ActorFunc g_stage53TeiselSubtypes[] = {
    UpdateTeisel_TrainScenes,
    UpdateTeisel_TrainScenes_Variant1,
    UpdateTeisel_TrainScenes_Variant2,
};

/* 0x800EDC28 in DAT/ST5301T.BIN */
ActorFunc g_stage53GemeinschaftSubtypes[] = {
    UpdateGemeinschaft_TrainScenes,
};

/* 0x800EDE20 in DAT/ST5301T.BIN */
ModelFunc g_stage53RisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800EDE24 in DAT/ST5301T.BIN */
ModelFunc g_stage53ModelType26Subtypes[] = {
    UpdateDamagedShipSmoke,
};

/* 0x800EDE28 in DAT/ST5301T.BIN */
ModelFunc g_stage53ModelType4ESubtypes[] = {
    UpdateCalincaTrain_TrainScenes,
};

extern ActorFunc g_stage53GemeinschaftGlydeCarSubtypes[];

/* 0x800EDC30 in DAT/ST5301T.BIN */
ActorFunc *g_stage53ActorTypes[124] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    g_stage53TronSubtypes,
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
    g_stage53BolaSubtypes,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    g_stage53BirdbotSubtypes,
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
    g_stage53KlaymoorSubtypes,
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
    g_stage53GlydeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    g_stage53TeiselSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x78 */ 0,
    0,
    g_stage53GemeinschaftSubtypes,
    g_stage53GemeinschaftGlydeCarSubtypes
};

ActorFunc *g_stage5301Stage53ActorTypes[124] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    g_stage5301Stage53TronSubtypes,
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
    g_stage53BolaSubtypes,
    0,
    0,
    0,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    g_stage53BirdbotSubtypes,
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
    g_stage53KlaymoorSubtypes,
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
    g_stage53GlydeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    g_stage53TeiselSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x78 */ 0,
    0,
    g_stage53GemeinschaftSubtypes,
    g_stage53GemeinschaftGlydeCarSubtypes
};

/* 0x800EE248 in DAT/ST53T.BIN */
GroupSpawn g_stage53SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EE260 in DAT/ST5301T.BIN */
GroupSpawn *g_stage53SpawnGroups[1] = { g_stage53SpawnGroup0 };

/* 0x800EE264 in DAT/ST5301T.BIN */
SpawnTrigger g_stage53Area0SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EDE2C in DAT/ST53T.BIN */
ModelFunc *g_stage53ModelTypes[79] = {
    /* 0x00 */ 0,
    0,
    0,
    g_stage53RisingSmokeSubtypes,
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
    0,
    g_stage53ModelType26Subtypes,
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
    g_stage53ModelType4ESubtypes,
};

/* 0x800EE274 in DAT/ST53T.BIN */
SpawnTrigger *g_stage53SpawnTriggers[3] = {
    g_stage53Area0SpawnTriggers,
    g_stage53Area0SpawnTriggers,
    g_stage53Area0SpawnTriggers,
};

/* 0x800EDC2C in DAT/ST5301T.BIN */
ActorFunc g_stage53GemeinschaftGlydeCarSubtypes[] = {
    UpdateGemeinschaftGlydeCar_TrainScenes,
};

/* 0x800EE280 in DAT/ST53T.BIN */
AreaDoor g_stage53Area0Doors[1] = {
    { LIST_END },
};

/* 0x800EE298 in DAT/ST53T.BIN */
AreaDoor g_stage53Area1Doors[1] = {
    { LIST_END },
};

/* 0x800EE2B0 in DAT/ST53T.BIN */
AreaDoor g_stage53Area2Doors[1] = {
    { LIST_END },
};

/* 0x800EE2C8 in DAT/ST5301T.BIN */
AreaDoor *g_stage53AreaDoors[3] = { g_stage53Area0Doors, g_stage53Area1Doors, g_stage53Area2Doors };

/* 0x800EE2D4 */
EventSceneStepFunc g_stage53EventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EE034 */
uint32_t g_stage53Area0Sky[97] = {
    0x00B8B0B0, 0x00B8B0B0, /* band 0 */
    0x00B8B0B0, 0x00B8B0B0, /* band 1 */
    0x00B8B0B0, 0x00B8B0B0, /* band 2 */
    0x00B8B0B0, 0x00B8B0B0, /* band 3 */
    0x00B8B0B0, 0x00B8B0B0, /* band 4 */
    0x00B8B0B0, 0x00B8B0B0, /* band 5 */
    0x00B8B0B0, 0x00B8B0B0, /* band 6 */
    0x00B8B0B0, 0x00B8B0B0, /* band 7 */
    0x00B8B0B0, 0x00B8B0B0, /* band 8 */
    0x00B8B0B0, 0x00B8B0B0, /* band 9 */
    0x00B8B0B0, 0x00B8B0B0, /* band 10 */
    0x00B8B0B0, 0x00B8B0B0, /* band 11 */
    0x00B8B0B0, 0x00B8B0B0, /* band 12 */
    0x00B8B0B0, 0x00B8B0B0, /* band 13 */
    0x00B8B0B0, 0x00B8B0B0, /* band 14 */
    0x00B8B0B0, 0x00B8B0B0, /* band 15 */
    0x00B8B0B0, 0x00B8B0B0, /* band 16 */
    0x00B8B0B0, 0x00B8B0B0, /* band 17 */
    0x00B8B0B0, 0x00B8B0B0, /* band 18 */
    0x00B8B0B0, 0x00B8B0B0, /* band 19 */
    0x00B8B0B0, 0x00B8B0B0, /* band 20 */
    0x00B8B0B0, 0x00B8B0B0, /* band 21 */
    0x00B8B0B0, 0x00B8B0B0, /* band 22 */
    0x00B8B0B0, 0x00B8B0B0, /* band 23 */
    0x00B8B0B0, 0x00B8B0B0, /* band 24 */
    0x00B8B0B0, 0x00B8B0B0, /* band 25 */
    0x00B8B0B0, 0x00B8B0B0, /* band 26 */
    0x00B8B0B0, 0x00B8B0B0, /* band 27 */
    0x00B8B0B0, 0x00B8B0B0, /* band 28 */
    0x00B8B0B0, 0x00B8B0B0, /* band 29 */
    0x00B8B0B0, 0x00B8B0B0, /* band 30 */
    0x00B8B0B0, 0x00B8B0B0, /* band 31 */
    0x00B8B0B0, 0x00B8B0B0, /* band 32 */
    0x00B8B0B0, 0x00B8B0B0, /* band 33 */
    0x00B8B0B0, 0x00B8B0B0, /* band 34 */
    0x00B8B0B0, 0x00B8B0B0, /* band 35 */
    0x00B8B0B0, 0x00B8B0B0, /* band 36 */
    0x00B8B0B0, 0x00B8B0B0, /* band 37 */
    0x00B8B0B0, 0x00B8B0B0, /* band 38 */
    0x00B8B0B0, 0x00B8B0B0, /* band 39 */
    0x00B8B0B0, 0x00B8B0B0, /* band 40 */
    0x00B8B0B0, 0x00B8B0B0, /* band 41 */
    0x00B8B0B0, 0x00B8B0B0, /* band 42 */
    0x00B8B0B0, 0x00B8B0B0, /* band 43 */
    0x00B8B0B0, 0x00B8B0B0, /* band 44 */
    0x00B8B0B0, 0x00B8B0B0, /* band 45 */
    0x00B8B0B0, 0x00B8B0B0, /* band 46 */
    0x00B8B0B0, 0x00B8B0B0, /* band 47 */
    0xFFFFFFFF              /* end */
};

/* 0x800EE1B8 in DAT/ST5301T.BIN */
uint32_t *g_stage53Backdrops[3] = {
    g_stage53Area0Sky,
    0,
    0,
};

/* clang-format off */
/* 0x800EE1C4 */
EntitySpawn g_stage53Area0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -7680, -1153, 2816, 3072 }, /* MegaMan */
    { LIST_END },
};
/* clang-format on */

/* 0x800EE1EC */
EntitySpawn g_stage53Area1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EE214 */
EntitySpawn g_stage53Area2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800EE23C in DAT/ST5301T.BIN */
EntitySpawn *g_stage53AreaEntities[3] = {
    g_stage53Area0Entities,
    g_stage53Area1Entities,
    g_stage53Area2Entities,
};

void UpdateStage53Area0(StageEventState *state);
void UpdateStage53Area1(StageEventState *state);
void UpdateAreaDefault(StageEventState *state);

/* 0x800EE6E4 in DAT/ST5301T.BIN */
StageAreaUpdate g_stage53AreaUpdatesStory0To14And16To18[] = {
    DoNothing,
    DoNothing,
    DoNothing,
};

/* 0x800EE6F0 in DAT/ST5301T.BIN */
StageAreaUpdate g_stage53AreaUpdatesStory15[] = {
    UpdateStage53Area0,
    UpdateStage53Area1,
    UpdateAreaDefault,
};

/* 0x800EE6FC */
StageAreaUpdate *g_stage53StageAreaUpdates[] = {
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory15,
    g_stage53AreaUpdatesStory0To14And16To18, g_stage53AreaUpdatesStory0To14And16To18,
    g_stage53AreaUpdatesStory0To14And16To18,
};

void Tron_TrainScenes_Init(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800EE7E0 */
extern SceneActorFunc g_tronTrainScenesStates[2];

void Tron_TrainScenes_TalkOnCue6(Actor *self, SceneActorData *track, EventScene *scene);
void Tron_TrainScenes_TalkOnCue8(Actor *self, SceneActorData *track, EventScene *scene);

/* 0x800EE7E8 */
extern SceneActorFunc g_tronTrainScenesActions[];

/* 0x800EDF68 */
SceneObjectFunc g_stage53ObjectTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EDFA8 */
UnitFunc g_stage53UnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800EDFE8 */
SmallEntityFunc g_stage53SmallTypes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800EE028 */
BackgroundLayerSettings **g_stage53BackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800EE314 */
AreaCamera g_stage53AreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800EE338 */
MapTileTextures g_stage53MapTileTextures = {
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

/* 0x800EE438 */
uint8_t g_stage53AreaFogLevels[][128] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0,
      1, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 0, 3, 0, 0, 0, 3, 0, 0, 0, 4, 0, 0, 0, 4, 0, 0, 0,
      5, 0, 0, 0, 5, 0, 0, 0, 6, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0,
      7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0, 7, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800EE5B8 */
MapRenderSettings g_stage53AreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0,  0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800EE624 */
MainDiscSegment g_stage53StageVoiceClipList[23] = {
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
/* 0x800EE624 */
MainDiscSegment g_stage53StageVoiceClipList[23] = {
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

/* 0x800EE6DC */
extern MainDiscSegment g_emptyVoiceClipsHigh[1];

/* 0x800EF140 */
EntitySpawn g_stage53Event61Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x09, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, 87, 0 },
};

/* 0x800EF154 */
EntitySpawn g_stage53Event61Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x72, 1, 0, 0, { 0, 0, 0, 0 }, -56, 0, 149, 0 },
};

/* 0x800EF168 */
EntitySpawn g_stage53Event61Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x02, 0x69, 1, 0, 0, { 0, 0, 0, 0 }, 0, 0, 212, 0 },
};

/* 0x800EF17C */
EntitySpawn g_stage53Event61Slot3Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_ACTOR, 0x02, 0x2D, 0, 0, 0, { 0, 0, 0, 0 }, -102, 0, -102, 0 },
};

/* 0x800EF2BC */
EntitySpawn g_stage53Event62Slot0Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x09, 2, 0, 0, { 0, 0, 0, 0 }, 0, 0, 87, 0 },
};

/* 0x800EF2D0 */
EntitySpawn g_stage53Event62Slot1Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x02, 0x72, 2, 0, 0, { 0, 0, 0, 0 }, -56, 0, 149, 0 },
};

/* 0x800EF2E4 */
EntitySpawn g_stage53Event62Slot2Spawn[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, 0x0A, 0x4E, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1152, 768, 3072 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_53_data[] = {
    {"DAT/ST5301T.BIN", (void *)&g_stage5301Stage53ActorTypes, sizeof(g_stage5301Stage53ActorTypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage5301Stage53TronSubtypes, sizeof(g_stage5301Stage53TronSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area0Doors, sizeof(g_stage53Area0Doors)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area0Entities, sizeof(g_stage53Area0Entities)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area0Sky, sizeof(g_stage53Area0Sky)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area0SpawnTriggers, sizeof(g_stage53Area0SpawnTriggers)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area1Doors, sizeof(g_stage53Area1Doors)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area1Entities, sizeof(g_stage53Area1Entities)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area2Doors, sizeof(g_stage53Area2Doors)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Area2Entities, sizeof(g_stage53Area2Entities)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaCameras, sizeof(g_stage53AreaCameras)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaDoors, sizeof(g_stage53AreaDoors)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaDrawSettings, sizeof(g_stage53AreaDrawSettings)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaEntities, sizeof(g_stage53AreaEntities)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaFogLevels, sizeof(g_stage53AreaFogLevels)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaUpdatesStory0To14And16To18, sizeof(g_stage53AreaUpdatesStory0To14And16To18)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53AreaUpdatesStory15, sizeof(g_stage53AreaUpdatesStory15)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Backdrops, sizeof(g_stage53Backdrops)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53BackgroundLayers, sizeof(g_stage53BackgroundLayers)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53BirdbotSubtypes, sizeof(g_stage53BirdbotSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53BolaSubtypes, sizeof(g_stage53BolaSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61Slot0Spawn, sizeof(g_stage53Event61Slot0Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61Slot1Spawn, sizeof(g_stage53Event61Slot1Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61Slot2Spawn, sizeof(g_stage53Event61Slot2Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event61Slot3Spawn, sizeof(g_stage53Event61Slot3Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62Slot0Spawn, sizeof(g_stage53Event62Slot0Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62Slot1Spawn, sizeof(g_stage53Event62Slot1Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53Event62Slot2Spawn, sizeof(g_stage53Event62Slot2Spawn)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53EventScenes, sizeof(g_stage53EventScenes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53GemeinschaftGlydeCarSubtypes, sizeof(g_stage53GemeinschaftGlydeCarSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53GemeinschaftSubtypes, sizeof(g_stage53GemeinschaftSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53GlydeSubtypes, sizeof(g_stage53GlydeSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53KlaymoorSubtypes, sizeof(g_stage53KlaymoorSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53MapTileTextures, sizeof(g_stage53MapTileTextures)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53ModelType26Subtypes, sizeof(g_stage53ModelType26Subtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53ModelType4ESubtypes, sizeof(g_stage53ModelType4ESubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53ModelTypes, sizeof(g_stage53ModelTypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53ObjectTypes, sizeof(g_stage53ObjectTypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53RisingSmokeSubtypes, sizeof(g_stage53RisingSmokeSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53SmallTypes, sizeof(g_stage53SmallTypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53SpawnGroup0, sizeof(g_stage53SpawnGroup0)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53SpawnGroups, sizeof(g_stage53SpawnGroups)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53SpawnTriggers, sizeof(g_stage53SpawnTriggers)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53StageAreaUpdates, sizeof(g_stage53StageAreaUpdates)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53StageVoiceClipList, sizeof(g_stage53StageVoiceClipList)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53TeiselSubtypes, sizeof(g_stage53TeiselSubtypes)},
    {"DAT/ST5301T.BIN", (void *)&g_stage53UnitTypes, sizeof(g_stage53UnitTypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53ActorTypes, sizeof(g_stage53ActorTypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area0Doors, sizeof(g_stage53Area0Doors)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area0Entities, sizeof(g_stage53Area0Entities)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area0Sky, sizeof(g_stage53Area0Sky)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area0SpawnTriggers, sizeof(g_stage53Area0SpawnTriggers)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area1Doors, sizeof(g_stage53Area1Doors)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area1Entities, sizeof(g_stage53Area1Entities)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area2Doors, sizeof(g_stage53Area2Doors)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Area2Entities, sizeof(g_stage53Area2Entities)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaCameras, sizeof(g_stage53AreaCameras)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaDoors, sizeof(g_stage53AreaDoors)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaDrawSettings, sizeof(g_stage53AreaDrawSettings)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaEntities, sizeof(g_stage53AreaEntities)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaFogLevels, sizeof(g_stage53AreaFogLevels)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaUpdatesStory0To14And16To18, sizeof(g_stage53AreaUpdatesStory0To14And16To18)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53AreaUpdatesStory15, sizeof(g_stage53AreaUpdatesStory15)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Backdrops, sizeof(g_stage53Backdrops)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53BackgroundLayers, sizeof(g_stage53BackgroundLayers)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53BirdbotSubtypes, sizeof(g_stage53BirdbotSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53BolaSubtypes, sizeof(g_stage53BolaSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61Slot0Spawn, sizeof(g_stage53Event61Slot0Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61Slot1Spawn, sizeof(g_stage53Event61Slot1Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61Slot2Spawn, sizeof(g_stage53Event61Slot2Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event61Slot3Spawn, sizeof(g_stage53Event61Slot3Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62Slot0Spawn, sizeof(g_stage53Event62Slot0Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62Slot1Spawn, sizeof(g_stage53Event62Slot1Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53Event62Slot2Spawn, sizeof(g_stage53Event62Slot2Spawn)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53EventScenes, sizeof(g_stage53EventScenes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53GemeinschaftGlydeCarSubtypes, sizeof(g_stage53GemeinschaftGlydeCarSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53GemeinschaftSubtypes, sizeof(g_stage53GemeinschaftSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53GlydeSubtypes, sizeof(g_stage53GlydeSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53KlaymoorSubtypes, sizeof(g_stage53KlaymoorSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53MapTileTextures, sizeof(g_stage53MapTileTextures)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53ModelType26Subtypes, sizeof(g_stage53ModelType26Subtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53ModelType4ESubtypes, sizeof(g_stage53ModelType4ESubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53ModelTypes, sizeof(g_stage53ModelTypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53ObjectTypes, sizeof(g_stage53ObjectTypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53RisingSmokeSubtypes, sizeof(g_stage53RisingSmokeSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53SmallTypes, sizeof(g_stage53SmallTypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53SpawnGroup0, sizeof(g_stage53SpawnGroup0)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53SpawnGroups, sizeof(g_stage53SpawnGroups)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53SpawnTriggers, sizeof(g_stage53SpawnTriggers)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53StageAreaUpdates, sizeof(g_stage53StageAreaUpdates)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53StageVoiceClipList, sizeof(g_stage53StageVoiceClipList)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53TeiselSubtypes, sizeof(g_stage53TeiselSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53TronSubtypes, sizeof(g_stage53TronSubtypes)},
    {"DAT/ST5302T.BIN", (void *)&g_stage53UnitTypes, sizeof(g_stage53UnitTypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53ActorTypes, sizeof(g_stage53ActorTypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area0Doors, sizeof(g_stage53Area0Doors)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area0Entities, sizeof(g_stage53Area0Entities)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area0Sky, sizeof(g_stage53Area0Sky)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area0SpawnTriggers, sizeof(g_stage53Area0SpawnTriggers)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area1Doors, sizeof(g_stage53Area1Doors)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area1Entities, sizeof(g_stage53Area1Entities)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area2Doors, sizeof(g_stage53Area2Doors)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Area2Entities, sizeof(g_stage53Area2Entities)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaCameras, sizeof(g_stage53AreaCameras)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaDoors, sizeof(g_stage53AreaDoors)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaDrawSettings, sizeof(g_stage53AreaDrawSettings)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaEntities, sizeof(g_stage53AreaEntities)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaFogLevels, sizeof(g_stage53AreaFogLevels)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaUpdatesStory0To14And16To18, sizeof(g_stage53AreaUpdatesStory0To14And16To18)},
    {"DAT/ST53T.BIN", (void *)&g_stage53AreaUpdatesStory15, sizeof(g_stage53AreaUpdatesStory15)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Backdrops, sizeof(g_stage53Backdrops)},
    {"DAT/ST53T.BIN", (void *)&g_stage53BackgroundLayers, sizeof(g_stage53BackgroundLayers)},
    {"DAT/ST53T.BIN", (void *)&g_stage53BirdbotSubtypes, sizeof(g_stage53BirdbotSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53BolaSubtypes, sizeof(g_stage53BolaSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61Slot0Spawn, sizeof(g_stage53Event61Slot0Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61Slot1Spawn, sizeof(g_stage53Event61Slot1Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61Slot2Spawn, sizeof(g_stage53Event61Slot2Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event61Slot3Spawn, sizeof(g_stage53Event61Slot3Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62Slot0Spawn, sizeof(g_stage53Event62Slot0Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62Slot1Spawn, sizeof(g_stage53Event62Slot1Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53Event62Slot2Spawn, sizeof(g_stage53Event62Slot2Spawn)},
    {"DAT/ST53T.BIN", (void *)&g_stage53EventScenes, sizeof(g_stage53EventScenes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53GemeinschaftGlydeCarSubtypes, sizeof(g_stage53GemeinschaftGlydeCarSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53GemeinschaftSubtypes, sizeof(g_stage53GemeinschaftSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53GlydeSubtypes, sizeof(g_stage53GlydeSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53KlaymoorSubtypes, sizeof(g_stage53KlaymoorSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53MapTileTextures, sizeof(g_stage53MapTileTextures)},
    {"DAT/ST53T.BIN", (void *)&g_stage53ModelType26Subtypes, sizeof(g_stage53ModelType26Subtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53ModelType4ESubtypes, sizeof(g_stage53ModelType4ESubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53ModelTypes, sizeof(g_stage53ModelTypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53ObjectTypes, sizeof(g_stage53ObjectTypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53RisingSmokeSubtypes, sizeof(g_stage53RisingSmokeSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53SmallTypes, sizeof(g_stage53SmallTypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53SpawnGroup0, sizeof(g_stage53SpawnGroup0)},
    {"DAT/ST53T.BIN", (void *)&g_stage53SpawnGroups, sizeof(g_stage53SpawnGroups)},
    {"DAT/ST53T.BIN", (void *)&g_stage53SpawnTriggers, sizeof(g_stage53SpawnTriggers)},
    {"DAT/ST53T.BIN", (void *)&g_stage53StageAreaUpdates, sizeof(g_stage53StageAreaUpdates)},
    {"DAT/ST53T.BIN", (void *)&g_stage53StageVoiceClipList, sizeof(g_stage53StageVoiceClipList)},
    {"DAT/ST53T.BIN", (void *)&g_stage53TeiselSubtypes, sizeof(g_stage53TeiselSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53TronSubtypes, sizeof(g_stage53TronSubtypes)},
    {"DAT/ST53T.BIN", (void *)&g_stage53UnitTypes, sizeof(g_stage53UnitTypes)},
    {0},
};
