#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "callbacks.h"
#include "encounter_geometry.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "icefield_stage.h"
#include "main_disc.h"
#include "message_ids.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_tables.h"

void UpdateSnowlbit(Actor *self);
void UpdatePoh(Actor *self);
void UpdateWolfon(Actor *self);
void UpdateWolfon_Variant1(Actor *self);
void UpdateFlickeringBarrier(Model *self);
void UpdateSnowlbitShot(SceneObject *self);
void UpdateSnowstormOverlay(Unit *self);
void UpdateIcefieldAurora(Unit *self);
void UpdateWhiteFlash(SmallEntity *self);
void UpdateMessageTrigger(SmallEntity *trigger);
void RunDialogueTriggerEvent(SmallEntity *trigger);
void RunEventScene13(EventScene *scene);

/* 0x800F1FA0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_icefieldBEmptyActorSubtypes[1] = { 0 };

/* 0x800F1FA4 */
ActorFunc g_icefieldBSnowlbitSubtypes[1] = { UpdateSnowlbit };

/* 0x800F1FA8 */
ActorFunc g_icefieldBPohSubtypes[1] = { UpdatePoh };

/* 0x800F1FAC */
ActorFunc g_icefieldBWolfonSubtypes[2] = { UpdateWolfon, UpdateWolfon_Variant1 };

/* clang-format off */
/* 0x800F1FB4 */
ActorFunc *g_icefieldBActorTypes[60] = {
    /* 0x00 */ g_icefieldBEmptyActorSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, g_icefieldBSnowlbitSubtypes,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, g_icefieldBPohSubtypes, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, g_icefieldBWolfonSubtypes
};
/* clang-format on */

/* 0x800F20A4 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_icefieldBEmptyModelSubtypes[1] = { 0 };

/* 0x800F20A8 */
ModelFunc g_icefieldBModelType28Subtypes[1] = { UpdateFlickeringBarrier };

/* clang-format off */
/* 0x800F20AC */
ModelFunc *g_icefieldBModelTypes[41] = {
    /* 0x00 */ g_icefieldBEmptyModelSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ g_icefieldBModelType28Subtypes
};
/* clang-format on */

/* clang-format off */
/* 0x800F2150 */
SceneObjectFunc g_icefieldBObjectTypes[13] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, UpdateSnowlbitShot
};
/* clang-format on */

/* clang-format off */
/* 0x800F2184 */
UnitFunc g_icefieldBUnitTypes[12] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, UpdateSnowstormOverlay, 0, UpdateIcefieldAurora
};
/* clang-format on */

/* clang-format off */
/* 0x800F21B4 */
SmallEntityFunc g_icefieldBSmallTypes[30] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, UpdateWhiteFlash, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, UpdateMessageTrigger, 0, RunDialogueTriggerEvent
};
/* clang-format on */

/* 0x800F222C */
BackgroundLayerSettings **g_icefieldBBackgroundLayers[1] = { 0 };

/* 0x800F2230 */
/* The top and bottom color (0x00BBGGRR) of each 32-pixel band from the top of the screen down; 0xFFFFFFFF ends
   the list. */
uint32_t g_icefieldBOpeningArea0Sky[97] = {
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0,
    0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00C040A0, 0x00B84894, 0x00B84894, 0x00B05088,
    0x00B05088, 0x00A45878, 0x00A45878, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068,
    0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0x00986068, 0xFFFFFFFF,
};

/* 0x800F23B4 */
uint32_t *g_icefieldBOpeningBackdrops[1] = { g_icefieldBOpeningArea0Sky };

/* 0x800F23B8 */
uint32_t g_icefieldBArea0Sky[97] = {
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0,
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0xFFFFFFFF,
};

/* 0x800F253C */
uint32_t *g_icefieldBBackdrops[1] = { g_icefieldBArea0Sky };

/* 0x800F2540 */
EntitySpawn g_icefieldBArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 3328, -1, -11520, 2048 },
    { LIST_END },
};

/* 0x800F2568 */
EntitySpawn *g_icefieldBAreaEntities[1] = { g_icefieldBArea0Entities };

/* 0x800F256C */
GroupSpawn *g_icefieldBSpawnGroups[1] = { 0 };

/* 0x800F2570 */
SpawnTrigger g_icefieldBNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800F2578 */
SpawnTrigger *g_icefieldBSpawnTriggers[1] = { g_icefieldBNoSpawnTriggers };

/* 0x800F257C */
EncounterEnemy g_icefieldBEncounterEnemies[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 0, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 1, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 2, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 3, 0, 0 } },
};

/* 0x800F25AC */
/* Rows of g_icefieldBEncounterEnemies, one for each formation spot; -1 ends the list. */
signed char g_icefieldBEncounter0Members[8] = { 0, 1, 2, 3, -1, -1, -1, -1 };

/* 0x800F25B4 */
Encounter g_icefieldBEncounterList[1] = {
    { g_icefieldBEncounter0Members, 0x0000, 800, 800, 90 },
};

/* 0x800F25C0 */
uint8_t g_icefieldBEncounterPicks[32] = { 0 };

/* 0x800F25E0 */
/* clang-format off */
FormationSpot g_icefieldBFormation0Spots[4] = {
    { -128, 0, -3584, 0 },
    { -256, 0, -3328, 0 },
    { -384, 0, -3072, 0 },
    { -512, 0, -2816, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F2600 */
/* clang-format off */
FormationSpot g_icefieldBFormation3Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F2620 */
/* clang-format off */
FormationSpot g_icefieldBFormation1Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F2640 */
/* clang-format off */
FormationSpot g_icefieldBFormation2Spots[4] = {
    { -192, 0, -1536, 2048 },
    { -320, 0, -1280, 2048 },
    { -448, 0, -1024, 2048 },
    { -576, 0,  -768, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* 0x800F2660 */
/* clang-format off */
FormationSpot g_icefieldBFormation4Spots[4] = {
    { 128, 0, -3584, 0 },
    { 256, 0, -3328, 0 },
    { 384, 0, -3072, 0 },
    { 512, 0, -2816, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F2680 */
/* clang-format off */
FormationSpot g_icefieldBFormation7Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F26A0 */
/* clang-format off */
FormationSpot g_icefieldBFormation5Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};
/* clang-format on */

/* 0x800F26C0 */
/* clang-format off */
FormationSpot g_icefieldBFormation6Spots[4] = {
    { 192, 0, -1536, 2048 },
    { 320, 0, -1280, 2048 },
    { 448, 0, -1024, 2048 },
    { 576, 0,  -768, FORMATION_LAST | 0x0800 },
};
/* clang-format on */

/* 0x800F26E0 */
/* Four per choice, one for each quarter turn of the player's heading (PickFormation). */
/* clang-format off */
Formation g_icefieldBFormations[8] = {
    { g_icefieldBFormation0Spots, 0, 0x0F, 0 },
    { g_icefieldBFormation1Spots, 0, 0x14, 0 },
    { g_icefieldBFormation2Spots, 0, 0x0F, 0 },
    { g_icefieldBFormation3Spots, 0, 0x14, 0 },
    { g_icefieldBFormation4Spots, 0, 0x00, 0 },
    { g_icefieldBFormation5Spots, 0, 0x00, 0 },
    { g_icefieldBFormation6Spots, 0, 0x00, 0 },
    { g_icefieldBFormation7Spots, 0, 0x00, 0 },
};
/* clang-format on */

/* 0x800F2720 */
FormationRange g_icefieldBFormationRanges[2] = { { 0, 2 }, { 0, 0 } };

/* 0x800F2724 */
StageEncounters g_icefieldBEncounters = {
    g_icefieldBEncounterEnemies, g_icefieldBEncounterList,   g_icefieldBEncounterPicks,
    g_icefieldBFormations,       g_icefieldBFormationRanges,
};

/* 0x800F2738 */
/* clang-format off */
AreaDoor g_icefieldBArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x10, 1, { 3328, -2512, -12032, 0 },   { 4864, -1121, 4864, 0 } },
    { 0x00, 0, 0x01, 0, MESSAGE_DOOR_LOCKED, 0x1D, 0, { 2816, -1888, 13056, 2048 }, { -12544, -1, -8448, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800F2780 */
AreaDoor *g_icefieldBAreaDoors[1] = { g_icefieldBArea0Doors };

/* clang-format off */
/* 0x800F2784 */
EventSceneStepFunc g_icefieldBEventScenes[14] = {
    /* 0x00 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, RunEventScene13
};
/* clang-format on */

/* 0x800F27BC */
AreaCamera g_icefieldBAreaCameras[1] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F28C8 */
uint32_t g_icefieldBFogLevels[32] = {
    0, 0, 0, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* clang-format off */
/* 0x800F2948 */
MapRenderSettings g_icefieldBAreaDrawSettings[1] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800F296C */
MainDiscSegment g_icefieldBVoiceClips[23] = {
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
/* 0x800F296C */
MainDiscSegment g_icefieldBVoiceClips[23] = {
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
/* 0x800F2A24 */
MainDiscSegment g_icefieldBVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 480 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 3426 } } },
    { 11, 0, 0, { { 0x83, 0, 1219 } } }, { 11, 0, 0, { { 0x84, 0, 644 } } },  { 11, 0, 0, { { 0x85, 0, 1061 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1511 } } }, { 11, 0, 0, { { 0x88, 0, 680 } } },
    { 11, 0, 0, { { 0x89, 0, 425 } } },  { 11, 0, 0, { { 0x8A, 0, 522 } } },  { 11, 0, 0, { { 0x8B, 0, 1291 } } },
    { 11, 0, 0, { { 0x8C, 0, 3052 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 622 } } },
    { 11, 0, 0, { { 0x8F, 0, 2063 } } }, { 11, 0, 0, { { 0x90, 0, 784 } } },  { 11, 0, 0, { { 0x91, 0, 753 } } },
};
#else
/* 0x800F2A24 */
MainDiscSegment g_icefieldBVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 448 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 2210 } } },
    { 11, 0, 0, { { 0x83, 0, 1123 } } }, { 11, 0, 0, { { 0x84, 0, 580 } } },  { 11, 0, 0, { { 0x85, 0, 581 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1447 } } }, { 11, 0, 0, { { 0x88, 0, 648 } } },
    { 11, 0, 0, { { 0x89, 0, 393 } } },  { 11, 0, 0, { { 0x8A, 0, 362 } } },  { 11, 0, 0, { { 0x8B, 0, 747 } } },
    { 11, 0, 0, { { 0x8C, 0, 2732 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 462 } } },
    { 11, 0, 0, { { 0x8F, 0, 1903 } } }, { 11, 0, 0, { { 0x90, 0, 624 } } },  { 11, 0, 0, { { 0x91, 0, 689 } } },
};
#endif

/* 0x800F2AB4 */
AreaSignal g_icefieldBAreaSignals[2] = {
    { 0x290020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_b_2_data[] = {
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBActorTypes, sizeof(g_icefieldBActorTypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBArea0Doors, sizeof(g_icefieldBArea0Doors)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBArea0Entities, sizeof(g_icefieldBArea0Entities)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBArea0Sky, sizeof(g_icefieldBArea0Sky)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaCameras, sizeof(g_icefieldBAreaCameras)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaDoors, sizeof(g_icefieldBAreaDoors)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaDrawSettings, sizeof(g_icefieldBAreaDrawSettings)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaEntities, sizeof(g_icefieldBAreaEntities)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBAreaSignals, sizeof(g_icefieldBAreaSignals)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBBackdrops, sizeof(g_icefieldBBackdrops)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBBackgroundLayers, sizeof(g_icefieldBBackgroundLayers)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEmptyActorSubtypes, sizeof(g_icefieldBEmptyActorSubtypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEmptyModelSubtypes, sizeof(g_icefieldBEmptyModelSubtypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEncounter0Members, sizeof(g_icefieldBEncounter0Members)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEncounterEnemies, sizeof(g_icefieldBEncounterEnemies)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEncounterList, sizeof(g_icefieldBEncounterList)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEncounterPicks, sizeof(g_icefieldBEncounterPicks)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEncounters, sizeof(g_icefieldBEncounters)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBEventScenes, sizeof(g_icefieldBEventScenes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFogLevels, sizeof(g_icefieldBFogLevels)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation0Spots, sizeof(g_icefieldBFormation0Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation1Spots, sizeof(g_icefieldBFormation1Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation2Spots, sizeof(g_icefieldBFormation2Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation3Spots, sizeof(g_icefieldBFormation3Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation4Spots, sizeof(g_icefieldBFormation4Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation5Spots, sizeof(g_icefieldBFormation5Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation6Spots, sizeof(g_icefieldBFormation6Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormation7Spots, sizeof(g_icefieldBFormation7Spots)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormationRanges, sizeof(g_icefieldBFormationRanges)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBFormations, sizeof(g_icefieldBFormations)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBModelType28Subtypes, sizeof(g_icefieldBModelType28Subtypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBModelTypes, sizeof(g_icefieldBModelTypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBNoSpawnTriggers, sizeof(g_icefieldBNoSpawnTriggers)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBObjectTypes, sizeof(g_icefieldBObjectTypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBOpeningArea0Sky, sizeof(g_icefieldBOpeningArea0Sky)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBOpeningBackdrops, sizeof(g_icefieldBOpeningBackdrops)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBPohSubtypes, sizeof(g_icefieldBPohSubtypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBSmallTypes, sizeof(g_icefieldBSmallTypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBSnowlbitSubtypes, sizeof(g_icefieldBSnowlbitSubtypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBSpawnGroups, sizeof(g_icefieldBSpawnGroups)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBSpawnTriggers, sizeof(g_icefieldBSpawnTriggers)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBUnitTypes, sizeof(g_icefieldBUnitTypes)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBVoiceClips, sizeof(g_icefieldBVoiceClips)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBVoiceClipsHigh, sizeof(g_icefieldBVoiceClipsHigh)},
    {"DAT/ST1101T.BIN", (void *)&g_icefieldBWolfonSubtypes, sizeof(g_icefieldBWolfonSubtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBActorTypes, sizeof(g_icefieldBActorTypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBArea0Doors, sizeof(g_icefieldBArea0Doors)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBArea0Entities, sizeof(g_icefieldBArea0Entities)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBArea0Sky, sizeof(g_icefieldBArea0Sky)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaCameras, sizeof(g_icefieldBAreaCameras)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaDoors, sizeof(g_icefieldBAreaDoors)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaDrawSettings, sizeof(g_icefieldBAreaDrawSettings)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaEntities, sizeof(g_icefieldBAreaEntities)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBAreaSignals, sizeof(g_icefieldBAreaSignals)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBBackdrops, sizeof(g_icefieldBBackdrops)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBBackgroundLayers, sizeof(g_icefieldBBackgroundLayers)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEmptyActorSubtypes, sizeof(g_icefieldBEmptyActorSubtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEmptyModelSubtypes, sizeof(g_icefieldBEmptyModelSubtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEncounter0Members, sizeof(g_icefieldBEncounter0Members)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEncounterEnemies, sizeof(g_icefieldBEncounterEnemies)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEncounterList, sizeof(g_icefieldBEncounterList)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEncounterPicks, sizeof(g_icefieldBEncounterPicks)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEncounters, sizeof(g_icefieldBEncounters)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBEventScenes, sizeof(g_icefieldBEventScenes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFogLevels, sizeof(g_icefieldBFogLevels)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation0Spots, sizeof(g_icefieldBFormation0Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation1Spots, sizeof(g_icefieldBFormation1Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation2Spots, sizeof(g_icefieldBFormation2Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation3Spots, sizeof(g_icefieldBFormation3Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation4Spots, sizeof(g_icefieldBFormation4Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation5Spots, sizeof(g_icefieldBFormation5Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation6Spots, sizeof(g_icefieldBFormation6Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormation7Spots, sizeof(g_icefieldBFormation7Spots)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormationRanges, sizeof(g_icefieldBFormationRanges)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBFormations, sizeof(g_icefieldBFormations)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBModelType28Subtypes, sizeof(g_icefieldBModelType28Subtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBModelTypes, sizeof(g_icefieldBModelTypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBNoSpawnTriggers, sizeof(g_icefieldBNoSpawnTriggers)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBObjectTypes, sizeof(g_icefieldBObjectTypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBOpeningArea0Sky, sizeof(g_icefieldBOpeningArea0Sky)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBOpeningBackdrops, sizeof(g_icefieldBOpeningBackdrops)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBPohSubtypes, sizeof(g_icefieldBPohSubtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBSmallTypes, sizeof(g_icefieldBSmallTypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBSnowlbitSubtypes, sizeof(g_icefieldBSnowlbitSubtypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBSpawnGroups, sizeof(g_icefieldBSpawnGroups)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBSpawnTriggers, sizeof(g_icefieldBSpawnTriggers)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBUnitTypes, sizeof(g_icefieldBUnitTypes)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBVoiceClips, sizeof(g_icefieldBVoiceClips)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBVoiceClipsHigh, sizeof(g_icefieldBVoiceClipsHigh)},
    {"DAT/ST11T.BIN", (void *)&g_icefieldBWolfonSubtypes, sizeof(g_icefieldBWolfonSubtypes)},
    {0},
};
