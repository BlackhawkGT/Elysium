#include "background_layer_data.h"
#include "area_camera.h"
#include "common_entity_dispatchers.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "map_render_settings.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_00.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "texture_value_animation.h"

void UpdateTownsperson(Actor *self);
void UpdateStage00Miniature(Actor *self);
void UpdateExaminableObject(Model *self);
void UpdateStage00Props(Model *self);
void UpdateFingeriiEnergyBall(SceneObject *self);
void UpdateFingeriiChargeArcs(Unit *self);
void UpdateRainbow(SmallEntity *self);
void StartOrUpdateSmallEntity(SmallEntity *self);
void UpdateStage00TextureScroll(SmallEntity *self);

/* 0x800EEC78 */
ActorFunc g_stage00TownspersonSubtypes[] = {
    UpdateTownsperson,
};

/* 0x800EEC7C */
ActorFunc g_stage00MiniatureSubtypes[] = {
    UpdateStage00Miniature,
};

/* 0x800EEC8C */
ModelFunc g_stage00ExaminableObjectSubtypes[] = {
    UpdateExaminableObject,
};

/* 0x800EEC90 */
ModelFunc g_stage00PropsSubtypes[] = {
    UpdateStage00Props,
};

/* 0x800EEC9C */
SceneObjectFunc g_stage00ObjectTypes[] = {
    0, 0, 0, 0, UpdateFingeriiEnergyBall,
};

/* 0x800EECB0 */
UnitFunc g_stage00UnitTypes[] = {
    0, 0, 0, 0, UpdateFingeriiChargeArcs,
};

/* 0x800EECC4 */
SmallEntityFunc g_stage00SmallTypes[] = {
    0,
    0,
    UpdateRainbow,
    0,
    StartOrUpdateSmallEntity,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateStage00TextureScroll,
};

extern ActorFunc g_stage00TownspersonSubtypes[];
extern ActorFunc g_stage00MiniatureSubtypes[];
extern ModelFunc g_stage00ExaminableObjectSubtypes[];
extern ModelFunc g_stage00PropsSubtypes[];

/* 0x800EEC80 */
ActorFunc *g_stage00ActorTypes[3] = {
    g_stage00TownspersonSubtypes,
    0,
    g_stage00MiniatureSubtypes,
};

/* 0x800EEC94 */
ModelFunc *g_stage00ModelTypes[2] = {
    g_stage00ExaminableObjectSubtypes,
    g_stage00PropsSubtypes,
};

/* 0x800EF034 */
GroupSpawn g_stage00SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800EF04C */
GroupSpawn *g_stage00SpawnGroups[1] = { g_stage00SpawnGroup0 };

/* 0x800EF050 */
SpawnTrigger g_stage00Areas0To1SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800EF060 */
SpawnTrigger *g_stage00SpawnTriggers[2] = { g_stage00Areas0To1SpawnTriggers, g_stage00Areas0To1SpawnTriggers };

extern EntitySpawn g_stage00Area0Entities[];
extern EntitySpawn g_stage00Area1Entities[];
extern uint32_t g_stage00Area0Backdrop[];

/* 0x800EEEBC */
uint32_t *g_stage00Backdrops[2] = {
    g_stage00Area0Backdrop,
    0,
};

/* 0x800EF02C */
EntitySpawn *g_stage00AreaEntities[2] = {
    g_stage00Area0Entities,
    g_stage00Area1Entities,
};

void Rain_Init(Unit *rain);
void Rain_Update(Unit *rain);

/* 0x800EF98C */
UnitFunc g_stage00SpriteUnitStates[] = {
    Rain_Init,
    Rain_Update,
};

/* 0x800EED30 */
BackgroundLayerSettings **g_stage00BackgroundLayers[] = {
    0,
    0,
};

/* 0x800EED38 */
uint32_t g_stage00Area0Backdrop[97] = {
    0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8,   0xE0E0F8, 0xE0E0F8,
    0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xE0E0F8, 0xDCDCF4, 0xDCDCF4, 0xD8D8F0,   0xD8D8F0, 0xD4D4F0,
    0xD4D4F0, 0xD0D0F0, 0xD0D0F0, 0xCCCCF0, 0xCCCCF0, 0xC8C8F0, 0xC8C8F0, 0xC4C4F0, 0xC4C4F0,   0xC0C0F0, 0xC0C0F0,
    0xBCBCF0, 0xBCBCF0, 0xB8B8F0, 0xB8B8F0, 0xB4B4EC, 0xB4B4EC, 0xB0B0E8, 0xB0B0E8, 0xACACE8,   0xACACE8, 0xA8A8E8,
    0xA8A8E8, 0xA4A4E8, 0xA4A4E8, 0xA0A0E8, 0xA0A0E8, 0x9C9CE8, 0x9C9CE8, 0x9898E8, 0x9898E8,   0x9494E8, 0x9494E8,
    0x9090E8, 0x9090E8, 0x8C8CE4, 0x8C8CE4, 0x8888E0, 0x8888E0, 0x8484E0, 0x8484E0, 0x8080E0,   0x8080E0, 0x7C7CE0,
    0x7C7CE0, 0x7878E0, 0x7878E0, 0x7878E0, 0x7878E0, 0x7878E0, 0x7878E0, 0x7474E0, 0x7474E0,   0x7070E0, 0x7070E0,
    0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0,   0x7070E0, 0x7070E0,
    0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0x7070E0, 0xFFFFFFFF,
};

/* 0x800EEEC4 */
EntitySpawn g_stage00Area0Entities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, -1632, -64, 4096, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 1, 0, { 0, 0, 0, 0 }, -1792, -64, 4096, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 2, 0, { 0, 0, 0, 0 }, 8192, -64, 4096, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 3, 0, { 0, 0, 0, 0 }, 4096, -512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 4, 0, { 0, 0, 0, 0 }, 6144, -512, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x02, 0, 5, 0, { 0, 0, 0, 0 }, -3072, -64, -4096, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x04, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800EEF78 */
EntitySpawn g_stage00Area1Entities[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 21248, -1, -256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 21296, -312, -16, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 20568, 0, -152, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 2, 0, { 0, 0, 0, 0 }, 21296, -656, -16, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 3, 0, { 0, 0, 0, 0 }, 21368, 0, -504, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x01, 0, 4, 0, { 0, 0, 0, 0 }, 20664, -432, 648, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x04, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x00, 0, 3, 0, { 0, 0, 0, 0 }, 21349, 0, 144, 0 },
    { LIST_END },
};

/* 0x800EF068 */
EventSceneStepFunc g_stage00EventScenes[1] = { 0 };

/* 0x800EF06C */
AreaCamera g_stage00AreaCameras[2] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 2, 192, 256, 2048, 480, 0 },
};

/* 0x800EF084 */
MapTileTextures g_stage00MapTileTextures = {
    { { 0x80, 0x00, 0x9F, 0x00 }, { 0xA0, 0x00, 0xBF, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x01, 0x01 }, { 0x02, 0x02, 0x03, 0x03 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800EF184 */
uint32_t g_stage00AreaFogLevels[2][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x800EF284 */
MapRenderSettings g_stage00AreaDrawSettings[2] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* 0x800EF2CC */
uint32_t g_stage00Area1MapAnimations[59] = {
    12,         0x240217,   0x190802,   0x2C0217,   0x190800,   0x320217,   0x220803,   0x560217,   0x220803,
    0x1C0217,   0x2B0301,   0x1F0217,   0x2B0307,   0x210217,   0x2B0301,   0x1E0217,   0x2B0307,   0x230217,
    0x300301,   0x2D0217,   0x300301,   0x2E0217,   0x300301,   0x1A0418,   0x350403,   0x2010A00,  0x2030202,
    0x2020A04,  0x2010200,  0x27270000, 0x274F0028, 0x27770050, 0x279F0078, 0x27C700A0, 0x2010A00,  0x2030202,
    0x2020A04,  0x2010200,  0x67274000, 0x674F4028, 0x67774050, 0x679F4078, 0x67C740A0, 0x2010200,  514,
    0x323F2800, 0x327F2840, 0x32BF2880, 0x2010200,  514,        0x3F3F3800, 0x3F7F3840, 0x3FBF3880, 0x4010400,
    0x4030402,  0xF737C000, 0xF76FC038, 0xF7A7C070, 0xF7DFC0A8,
};

/* 0x800EF9BC */
TextureValueAnimation g_stage00Area1MapAnimationSequences[12] = {
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
    { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 }, { 0x00, 0, 0, 0, 0, { 0 }, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_00_data[] = {
    {"DAT/ST00T.BIN", &g_stage00Area1MapAnimationSequences, sizeof(g_stage00Area1MapAnimationSequences)},
    {0},
};
