#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "collision_shape.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "mammoo_pits_states.h"
#include "map_render_settings.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_functions.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "callbacks.h"
#include "message_ids.h"

void UpdateRisingSpriteStream(Unit *self);
void UpdateAttachedGlow(Unit *state);
void UpdateHomingTorpedo(SceneObject *self);
void UpdateRimblemenjiGelGlob(SceneObject *self);
void UpdateJanfodenBomb(SceneObject *self);
void UpdateExplosivePod(SceneObject *self);
void UpdateSnowlbitShot(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateHorokko(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateSnowlbit(Actor *self);
void UpdateHangekal(Actor *self);
void UpdateHangekal_Variant1(Actor *self);
void UpdatePuurian(Actor *self);
void UpdateJanfoden(Actor *self);
void UpdateGroundShockwave(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateBreakableFloor(Model *self);
void UpdateRaceHourglass(Model *self);
void UpdateRisingSmoke(Model *self);
void UpdateBazookaRocket(SceneObject *self);
void CalincaRuinsC_UpdateExplosivePod(SceneObject *self);
void CalincaRuinsC_UpdateExplosivePod2(SceneObject *self);
void CalincaRuinsC_UpdateExplosivePod3(SceneObject *self);
void CalincaRuinsC_UpdateExplosivePod4(SceneObject *self);
void CalincaRuinsC_UpdateExplosivePod5(SceneObject *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void UpdateColorBurstUnit(Unit *unit);
void WatchLinkedEntityCollision(SmallEntity *watcher);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x80101660 */
ActorFunc g_calincaRuinsCTownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x80101664 */
ActorFunc g_calincaRuinsCHorokkoSubtypes[] = {
    UpdateHorokko,
};

/* 0x80101668 */
ActorFunc g_calincaRuinsCTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x8010166C */
ActorFunc g_calincaRuinsCSnowlbitSubtypes[] = {
    UpdateSnowlbit,
};

/* 0x80101670 */
ActorFunc g_calincaRuinsCMammooSubtypes[] = {
    0, 0, 0, 0, 0, UpdateMammoo_CalincaRuinsPits_Variant5,
};

/* 0x80101688 */
ActorFunc g_calincaRuinsCHangekalSubtypes[] = {
    UpdateHangekal,
    UpdateHangekal_Variant1,
};

/* 0x80101690 */
ActorFunc g_mandaRuinsBPuurianSubtypes[] = {
    UpdatePuurian,
};

/* 0x80101694 */
ActorFunc g_calincaRuinsCJanfodenSubtypes[] = {
    UpdateJanfoden,
};

/* 0x80101850 */
ModelFunc g_calincaRuinsCModelType11Subtypes[] = {
    UpdateGroundShockwave,
};

/* 0x80101854 */
ModelFunc g_calincaRuinsCRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x80101A14 */
SceneObjectFunc g_calincaRuinsCObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLobbedShot,
    0,
    0,
    0,
    0,
    UpdateSnowlbitShot,
    UpdateExplosivePod,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateJanfodenBomb,
    0,
    UpdateRimblemenjiGelGlob,
    UpdateHomingTorpedo,
};

/* 0x80101A90 */
UnitFunc g_calincaRuinsCUnitTypes[] = {
    0, 0, 0, 0, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateRisingSpriteStream,
};

/* 0x80101AE0 */
Handler g_calincaRuinsCSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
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
    UpdateLockedDoorPaletteFades,
    0,
    0,
    0,
    EnablePlayerDampeningByStage,
    0,
    UpdateMessageTrigger,
};

/* 0x801026A8 */
EventSceneStepFunc g_calincaRuinsCEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateRimblemenji(Actor *self);
void UpdateRimblemenjiCore(Model *self);
void UpdateRuinsItemPickup(Model *self);
void UpdateHomingTorpedoSmokeTrail(Model *self);
void UpdateCalincaRuinsC_Area0(StageEventState *state);
void UpdateCalincaRuinsC_Area1(CalincaAreaEventState *event);
void CalincaRuinsC_CheckEventSceneRequest(StageEventState *state);
void CalincaRuinsC_CheckEventSceneRequest2(StageEventState *state);
void CalincaRuinsC_CheckEventSceneRequest3(StageEventState *state);
void UpdateCalincaRuinsC_Area5(StageEventState *state);
void UpdateCalincaRuinsC_Area6(StageEventState *state);
void UpdateCalincaRuinsC_Area7(StageEventState *state);
void UpdateCalincaRuinsC_Area8(StageEventState *state);

/* 0x80101690 */
ActorFunc g_calincaRuinsCRimblemenjiSubtypes[] = {
    UpdateRimblemenji,
};

/* 0x80101864 */
ModelFunc g_calincaRuinsCModelType39Subtypes[] = {
    UpdateRimblemenjiCore,
};

/* 0x80101868 */
ModelFunc g_calincaRuinsCModelType40Subtypes[] = {
    UpdateRuinsItemPickup,
};

/* 0x8010186C */
ModelFunc g_calincaRuinsCModelType68Subtypes[] = {
    UpdateHomingTorpedoSmokeTrail,
};

/* 0x80102D74 */
Handler g_calincaRuinsCAreaScripts[] = {
    UpdateCalincaRuinsC_Area0,
    UpdateCalincaRuinsC_Area1,
    CalincaRuinsC_CheckEventSceneRequest,
    CalincaRuinsC_CheckEventSceneRequest2,
    CalincaRuinsC_CheckEventSceneRequest3,
    UpdateCalincaRuinsC_Area5,
    UpdateCalincaRuinsC_Area6,
    UpdateCalincaRuinsC_Area7,
    UpdateCalincaRuinsC_Area8,
};

extern PaletteFadeKey g_calincaRuinsCPaletteFade0And1Keys[];
extern PaletteFadeKey g_calincaRuinsCPaletteFade2Keys[];
extern PaletteFadeKey g_calincaRuinsCPaletteFade3Keys[];
extern PaletteFadeKey g_calincaRuinsCPaletteFade4Keys[];

/* 0x80102A44 */
PaletteFadeKey g_calincaRuinsCPaletteFade5Keys[2] = {
    { 0x90, 0x00, 30, 0 },
    { 0x91, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80102A4C */
PaletteFadeKey g_calincaRuinsCPaletteFade6Keys[2] = {
    { 0xC2, 0x00, 30, 0 },
    { 0xC3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80102A54 */
PaletteFadeKey g_calincaRuinsCPaletteFade7Keys[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80102A5C */
StagePaletteFade g_calincaRuinsCPaletteFades[8] = {
    { g_calincaRuinsCPaletteFade0And1Keys, 0 }, { g_calincaRuinsCPaletteFade0And1Keys, 0 },
    { g_calincaRuinsCPaletteFade2Keys, 0 },     { g_calincaRuinsCPaletteFade3Keys, 0 },
    { g_calincaRuinsCPaletteFade4Keys, 0 },     { g_calincaRuinsCPaletteFade5Keys, 0 },
    { g_calincaRuinsCPaletteFade6Keys, 0 },     { g_calincaRuinsCPaletteFade7Keys, 0 },
};

/* 0x80102148 */
EncounterEnemy g_calincaRuinsCEncounterEnemies[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x05, 0, 0, 4, { 0, 0, 0, 0 } },
};

/* 0x80102154 */
signed char g_calincaRuinsCEncounter0Members[4] = { 0, 0, 0, -1 };

/* 0x80102158 */
signed char g_calincaRuinsCEncounter1Members[8] = { 0, 0, 0, 0, -1, -1, -1, -1 };

/* 0x80102160 */
signed char g_calincaRuinsCEncounter2Members[12] = { 0, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1 };

/* clang-format off */
/* 0x8010216C */
Encounter g_calincaRuinsCEncounterList[3] = {
    { g_calincaRuinsCEncounter0Members, 0x0020, 800, 800, 90 },
    { g_calincaRuinsCEncounter1Members, 0x0020, 800, 800, 90 },
    { g_calincaRuinsCEncounter2Members, 0x0000, 800, 800, 90 },
};
/* clang-format on */

/* 0x80102190 */
uint8_t g_calincaRuinsCEncounterPicks[32] = { 0, 1, 2, 0, 1, 2, 0, 1, 0, 1, 2, 0, 1, 2, 0, 2,
                                              0, 1, 2, 0, 1, 2, 2, 1, 0, 1, 2, 0, 1, 2, 0, 1 };

/* clang-format off */
/* 0x801021B0 */
FormationSpot g_calincaRuinsCFormation0Spots[9] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    {  576, 0,  -612, 0 },
    {  640, 0,  -325, 0 },
    {  419, 0,   -72, 0 },
    { -320, 0,  -861, 0 },
    { -480, 0,  -604, 0 },
    { -543, 0,  -346, 0 },
    { -415, 0,   -24, FORMATION_LAST | 0x0000 },
};

/* 0x801021F8 */
FormationSpot g_calincaRuinsCFormation1Spots[8] = {
    {  -896, 0,  -256, 0 },
    {  -768, 0,  -512, 0 },
    {  -704, 0,  -768, 0 },
    {  -640, 0, -1024, 0 },
    { -1088, 0,  -256, 0 },
    { -1024, 0,  -512, 0 },
    {  -960, 0,  -768, 0 },
    {  -896, 0, -1024, FORMATION_LAST | 0x0000 },
};

/* 0x80102238 */
FormationSpot g_calincaRuinsCFormation2Spots[8] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    {  160, 0, -256, 0 },
    {  320, 0,  -64, 0 },
    {  160, 0,   64, 0 },
    { -416, 0, -320, 0 },
    { -224, 0, -160, 0 },
    { -224, 0,  128, FORMATION_LAST | 0x0000 },
};

/* 0x80102278 */
FormationSpot g_calincaRuinsCFormation3Spots[8] = {
    {  896, 0,  -256, 0 },
    {  768, 0,  -512, 0 },
    {  704, 0,  -768, 0 },
    {  640, 0, -1024, 0 },
    { 1088, 0,  -256, 0 },
    { 1024, 0,  -512, 0 },
    {  960, 0,  -768, 0 },
    {  896, 0, -1024, FORMATION_LAST | 0x0000 },
};

/* 0x801022B8 */
FormationSpot g_calincaRuinsCFormation4Spots[4] = {
    {    0, 0, -1024, 0 },
    {  384, 0,  -864, 0 },
    { -320, 0,  -861, 0 },
    {  576, 0,  -612, FORMATION_LAST | 0x0000 },
};

/* 0x801022D8 */
FormationSpot g_calincaRuinsCFormation5Spots[4] = {
    {  -896, 0, -256, 0 },
    {  -768, 0, -512, 0 },
    { -1024, 0, -512, 0 },
    {  -704, 0, -768, FORMATION_LAST | 0x0000 },
};

/* 0x801022F8 */
FormationSpot g_calincaRuinsCFormation6Spots[4] = {
    { -192, 0, -480, 0 },
    {  352, 0, -320, 0 },
    { -416, 0, -320, 0 },
    {  160, 0, -256, FORMATION_LAST | 0x0000 },
};

/* 0x80102318 */
FormationSpot g_calincaRuinsCFormation7Spots[4] = {
    {  896, 0, -256, 0 },
    {  768, 0, -512, 0 },
    { 1024, 0, -512, 0 },
    {  704, 0, -768, FORMATION_LAST | 0x0000 },
};

/* 0x80102338 */
Formation g_calincaRuinsCFormations[8] = {
    { g_calincaRuinsCFormation0Spots, 2, 0x0F, 0 },
    { g_calincaRuinsCFormation1Spots, 1, 0x14, 0 },
    { g_calincaRuinsCFormation2Spots, 3, 0x0F, 0 },
    { g_calincaRuinsCFormation3Spots, 1, 0x14, 0 },
    { g_calincaRuinsCFormation4Spots, 2, 0x0F, 0 },
    { g_calincaRuinsCFormation5Spots, 1, 0x14, 0 },
    { g_calincaRuinsCFormation6Spots, 3, 0x0F, 0 },
    { g_calincaRuinsCFormation7Spots, 1, 0x14, 0 },
};
/* clang-format on */

/* 0x80102378 */
FormationRange g_calincaRuinsCFormationRanges[4] = { { 0, 1 }, { 1, 1 }, { 1, 1 }, { 0, 0 } };

/* 0x80102380 */
StageEncounters g_calincaRuinsCEncounters = { g_calincaRuinsCEncounterEnemies, g_calincaRuinsCEncounterList,
                                              g_calincaRuinsCEncounterPicks, g_calincaRuinsCFormations,
                                              g_calincaRuinsCFormationRanges };

/* 0x801023E0 */
SpawnTrigger g_calincaRuinsCAreas0To8SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x801023F0 */
SpawnTrigger *g_calincaRuinsCSpawnTriggers[9] = {
    g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers,
    g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers,
    g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers, g_calincaRuinsCAreas0To8SpawnTriggers,
};

extern ActorFunc g_calincaRuinsCEmptyActorSubtypes[];

/* 0x80101698 */
ActorFunc *g_calincaRuinsCActorTypes[] = {
    g_calincaRuinsCEmptyActorSubtypes,
    g_calincaRuinsCTownspersonSubtypes,
    0,
    0,
    0,
    g_calincaRuinsCHorokkoSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCTreasureChestSubtypes,
    0,
    g_calincaRuinsCSnowlbitSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCMammooSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCHangekalSubtypes,
    0,
    0,
    g_calincaRuinsCRimblemenjiSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCJanfodenSubtypes,
};

void UpdateBreakableFloor(Model *self);
void UpdateCalincaRuinsAppearingFloor(Model *self);

/* 0x80101858 */
ModelFunc g_calincaRuinsCBreakableFloorSubtypes[] = {
    UpdateBreakableFloor,
    0,
    UpdateCalincaRuinsAppearingFloor,
};

extern ModelFunc g_calincaRuinsCEmptyModelSubtypes[];

/* 0x80101870 */
ModelFunc *g_calincaRuinsCModelTypes[] = {
    g_calincaRuinsCEmptyModelSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCModelType11Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCBreakableFloorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCModelType39Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCModelType40Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_calincaRuinsCModelType68Subtypes,
};

extern EntitySpawn g_calincaRuinsCArea0Entities[];
extern EntitySpawn g_calincaRuinsCArea1Entities[];
extern EntitySpawn g_calincaRuinsCArea2Entities[];
extern EntitySpawn g_calincaRuinsCArea3Entities[];
extern EntitySpawn g_calincaRuinsCArea4Entities[];
extern EntitySpawn g_calincaRuinsCArea5StartEntities[];
extern EntitySpawn g_calincaRuinsCArea6StartEntities[];
extern EntitySpawn g_calincaRuinsCArea7StartEntities[];
extern EntitySpawn g_calincaRuinsCArea8StartEntities[];

/* 0x80102124 */
EntitySpawn *g_calincaRuinsCAreaEntities[] = {
    g_calincaRuinsCArea0Entities,      g_calincaRuinsCArea1Entities,      g_calincaRuinsCArea2Entities,
    g_calincaRuinsCArea3Entities,      g_calincaRuinsCArea4Entities,      g_calincaRuinsCArea5StartEntities,
    g_calincaRuinsCArea6StartEntities, g_calincaRuinsCArea7StartEntities, g_calincaRuinsCArea8StartEntities,
};

extern AreaDoor g_calincaRuinsCArea0Doors[];
extern AreaDoor g_calincaRuinsCArea1Doors[];
extern AreaDoor g_calincaRuinsCArea2Doors[];
extern AreaDoor g_calincaRuinsCArea3Doors[];
extern AreaDoor g_calincaRuinsCArea4Doors[];
extern AreaDoor g_calincaRuinsCArea5Doors[];
extern AreaDoor g_calincaRuinsCArea6Doors[];
extern AreaDoor g_calincaRuinsCArea7Doors[];
extern AreaDoor g_calincaRuinsCArea8Doors[];

/* 0x80102684 */
AreaDoor *g_calincaRuinsCAreaDoors[] = {
    g_calincaRuinsCArea0Doors, g_calincaRuinsCArea1Doors, g_calincaRuinsCArea2Doors,
    g_calincaRuinsCArea3Doors, g_calincaRuinsCArea4Doors, g_calincaRuinsCArea5Doors,
    g_calincaRuinsCArea6Doors, g_calincaRuinsCArea7Doors, g_calincaRuinsCArea8Doors,
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x801036E8 */
extern const TreasureChestContents *g_treasureChestContents[1];

/* clang-format off */
/* 0x80102394 */
GroupSpawn g_calincaRuinsCSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x17, 0, 0, 1, { 0, 0, 0, 0 },  1024, 0,  512,    0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x17, 0, 0, 1, { 0, 0, 0, 0 }, -1024, 0, -512, 2560, 1 },
    { LIST_END }
};
/* clang-format on */

/* 0x801023DC */
GroupSpawn *g_calincaRuinsCSpawnGroups[] = {
    g_calincaRuinsCSpawnGroup0,
};

/* 0x80102750 */
MapTileTextures g_calincaRuinsCMapTileTextures = {
    { { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
      { 0xC0, 0x20, 0xDF, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xE0, 0x40, 0xFF, 0x40 }, { 0xE0, 0x60, 0xFF, 0x60 },
      { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x40, 0x7F, 0x40 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 },
      { 0x40, 0xA0, 0x5F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0xE0, 0xA0, 0xFF, 0xA0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0x00, 0xE0, 0x1F, 0xE0 } },
    { { 0x00, 0x09, 0x08, 0x09 }, { 0x09, 0x09, 0x89, 0x89 }, { 0x06, 0x07, 0x01, 0x02 }, { 0x04, 0x05, 0x03, 0x09 },
      { 0xC7, 0x47, 0x07, 0x04 }, { 0x87, 0x86, 0xC7, 0x07 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x10, 0x11, 0x1A, 0x1B },
      { 0x10, 0x14, 0x1A, 0x1C }, { 0x10, 0x15, 0x1D, 0x09 }, { 0x16, 0x11, 0x09, 0x1E }, { 0x12, 0xDE, 0x1D, 0x09 },
      { 0x26, 0x27, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x66, 0x26, 0x26 },
      { 0x28, 0x28, 0x28, 0x29 }, { 0x68, 0x28, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x10, 0x11, 0x33, 0x33 }, { 0x24, 0x25, 0x26, 0x27 },
      { 0x10, 0x11, 0x18, 0x30 }, { 0x35, 0x36, 0x3D, 0x3E }, { 0x34, 0x34, 0x34, 0x34 }, { 0x29, 0x2A, 0x2C, 0x2D },
      { 0x34, 0x32, 0x6D, 0x34 }, { 0x31, 0x34, 0xAD, 0x34 }, { 0x2B, 0x11, 0x32, 0x33 }, { 0x10, 0x28, 0x30, 0x31 } }
};

/* 0x8010165C */
ActorFunc g_calincaRuinsCEmptyActorSubtypes[1] = { 0 };

/* 0x8010184C */
ModelFunc g_calincaRuinsCEmptyModelSubtypes[1] = { 0 };

/* 0x80101B50 */
BackgroundLayerSettings **g_calincaRuinsCBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80101B74 */
uint32_t *g_calincaRuinsCBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80101B98 */
EntitySpawn g_calincaRuinsCArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 7, 0, 0, 0 }, -1024, 0, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101BE8 */
EntitySpawn g_calincaRuinsCArea1Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 2, 0, 0, { 60, 67, 0, 0 }, -2048, -512, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 2, 1, 0, { 68, 67, 0, 0 }, 2048, -512, 2048, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 2, 2, 0, { 68, 59, 0, 0 }, 2048, -512, -2048, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 5, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101C88 */
EntitySpawn g_calincaRuinsCArea2Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 58, 0, { 0, 0, 0, 0 }, 0, 0, 1024, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101CEC */
EntitySpawn g_calincaRuinsCArea3Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 512, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101D3C */
EntitySpawn g_calincaRuinsCArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 59, 0, { 0, 0, 0, 0 }, 0, 0, -1024, 2048 },
    { LIST_END },
};

/* 0x80101D8C */
EntitySpawn g_calincaRuinsCArea5StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -513, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 10, 1, 0, 0 }, 1024, -512, 0, 1024 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101DF0 */
EntitySpawn g_calincaRuinsCArea6StartEntities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -7168, -257, 6144, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 9, 0, 0, 0 }, -7168, -256, 6144, 1024 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80101E40 */
EntitySpawn g_calincaRuinsCArea7StartEntities[32] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1792, -896, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1792, -896, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1792, -896, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1792, -896, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -768, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -256, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 256, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 768, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, -1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -768, -1216, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 768, -1216, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, -768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, -256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, -256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, 256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, 256, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -768, -1216, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 768, -1216, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, 768, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -1280, -1216, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -768, -1216, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, -256, -1216, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 256, -1216, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 768, -1216, 1280, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x1F, 0, 3, 0, { 0, 0, 0, 0 }, 1280, -1216, 1280, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x801020C0 */
EntitySpawn g_calincaRuinsCArea8StartEntities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_SMALL, 0x00, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80102414 */
AreaDoor g_calincaRuinsCArea0Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 1, { 448, 0, 0, 3072 }, { -3520, -512, 0, 3072 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 46, 10, { -1024, 0, 0, 3072 }, { -1024, -513, 0, 3072 } },
    { LIST_END },
};

/* 0x8010245C */
AreaDoor g_calincaRuinsCArea1Doors[5] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 0, { -3520, -512, 0, 1024 }, { 448, 0, 0, 1024 } },
    { 1, 1, 0, 0, MESSAGE_DOOR_LOCKED, 47, 2, { 0, -512, 3520, 2048 }, { 0, 0, -448, 2048 } },
    { 3, 3, 0, 0, MESSAGE_DOOR_LOCKED, 47, 3, { 0, -512, -3520, 0 }, { 0, 0, 960, 0 } },
    { 2, 2, 0, 0, MESSAGE_DOOR_LOCKED, 47, 5, { 3520, -512, 0, 3072 }, { -448, -512, 0, 3072 } },
    { LIST_END },
};

/* 0x801024D4 */
AreaDoor g_calincaRuinsCArea2Doors[2] = {
    { 1, 1, 0, 0, MESSAGE_DOOR_LOCKED, 47, 1, { 0, 0, -448, 0 }, { 0, -512, 3520, 0 } },
    { LIST_END },
};

/* 0x80102504 */
AreaDoor g_calincaRuinsCArea3Doors[3] = {
    { 3, 3, 0, 0, MESSAGE_DOOR_LOCKED, 47, 1, { 0, 0, 960, 2048 }, { 0, -512, -3520, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 4, { 0, 0, -960, 0 }, { 0, 0, 448, 0 } },
    { LIST_END },
};

/* 0x8010254C */
AreaDoor g_calincaRuinsCArea4Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 3, { 0, 0, 448, 2048 }, { 0, 0, -960, 2048 } },
    { LIST_END },
};

/* 0x8010257C */
AreaDoor g_calincaRuinsCArea5Doors[3] = {
    { 2, 2, 0, 0, MESSAGE_DOOR_LOCKED, 47, 1, { -448, -512, 0, 1024 }, { 3520, -512, 0, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 6, { 1024, -512, 0, 1024 }, { -7168, -257, 6144, 3072 } },
    { LIST_END },
};

/* 0x801025C4 */
AreaDoor g_calincaRuinsCArea6Doors[3] = {
    { 4, 4, 0, 0, MESSAGE_CALINCA_RUINS_C_DOOR_HAS_THREE_KEYHOLES, 47, 7, { 5120, 0, -7616, 0 }, { 0, -512, 3520, 0 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 47, 5, { -7168, -256, 6144, 1024 }, { 1024, -513, 0, 1024 } },
    { LIST_END },
};

/* 0x8010260C */
AreaDoor g_calincaRuinsCArea7Doors[3] = {
    { 6, 4, 0, 0, MESSAGE_DOOR_LOCKED, 47, 6, { 0, -512, 3520, 2048 }, { 5120, 0, -7616, 2048 } },
    { 7, 4, 0, 0, MESSAGE_DOOR_LOCKED, 47, 8, { 0, -512, -3520, 0 }, { 0, 0, 448, 0 } },
    { LIST_END },
};

/* 0x80102654 */
AreaDoor g_calincaRuinsCArea8Doors[2] = {
    { 5, 4, 0, 0, MESSAGE_CALINCA_RUINS_C_REAVERBOT_BEHIND_DOOR, 47, 7, { 0, 0, 448, 2048 }, { 0, -512, -3520, 2048 } },
    { LIST_END },
};

/* 0x801026E4 */
AreaCamera g_calincaRuinsCAreaCameras[9] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80102850 */
uint32_t g_calincaRuinsCAreaFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x801028D0 */
MapRenderSettings g_calincaRuinsCAreaDrawSettings[9] = {
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      64,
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
      64,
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
      64,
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
      64,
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
      64,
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
      64,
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
      64,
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
      64,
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
      64,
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

/* 0x80102A14 */
PaletteFadeKey g_calincaRuinsCPaletteFade0And1Keys[3] = {
    { 203, 0x00, 1, 0 },
    { 204, 0x00, 30, 0 },
    { 205, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80102A20 */
PaletteFadeKey g_calincaRuinsCPaletteFade2Keys[3] = {
    { 184, 0x00, 1, 0 },
    { 185, 0x00, 30, 0 },
    { 186, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80102A2C */
PaletteFadeKey g_calincaRuinsCPaletteFade3Keys[3] = {
    { 187, 0x00, 1, 0 },
    { 188, 0x00, 30, 0 },
    { 189, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80102A38 */
PaletteFadeKey g_calincaRuinsCPaletteFade4Keys[3] = {
    { 200, 0x00, 1, 0 },
    { 201, 0x00, 30, 0 },
    { 202, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80102A9C */
uint8_t g_calincaRuinsCCellZones[32] = {
    5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
};

#if MML2_REGION_JP
/* 0x80102ABC */
MainDiscSegment g_calincaRuinsCVoiceClips[23] = {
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
/* 0x80102ABC */
MainDiscSegment g_calincaRuinsCVoiceClips[23] = {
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
/* 0x80102B74 */
MainDiscSegment g_calincaRuinsCVoiceClipsHigh[61] = {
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
/* 0x80102B74 */
MainDiscSegment g_calincaRuinsCVoiceClipsHigh[61] = {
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

/* 0x80102D5C */
AreaSignal g_calincaRuinsCAreaSignals[3] = {
    { 0x31F0060, 0, 0 },
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x80102D98 */
EntitySpawn g_calincaRuinsCArea8Entities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x08, 0x40, 0, 1, 0, { 1, MESSAGE_CALINCA_RUINS_C_GOT_ITEM, 131, 6 }, 0, -256, -1024, 2048 },
};
/* clang-format on */

/* 0x80102DAC */
EntitySpawn g_calincaRuinsCArea7Entities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x4D, 0, 0, 0, { 0, 0, 0, 0 }, 0, -512, 0, 0 },
};

/* clang-format off */
/* 0x80102DC0 */
EntitySpawn g_calincaRuinsCArea5Entities[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, 912, -512, 442, 1024 },
};
/* clang-format on */

/* 0x80102E24 */
signed char g_calincaRuinsCCountingGroups[][2] = {
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { 0, 0 },   { -1, -1 }, { -1, -1 },
    { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 }, { -1, -1 },
};

/* 0x80103488 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x80103ACC */
CollisionCylinder g_doorKeyExtraCollisionShapes[1] = {
    { 0, 0, 0, 96, -512, 512 },
};

/* 0x80103D00 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80103D20 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x80103D48 */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80103D70 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x80103D98 */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80102E3C */
signed char g_calincaRuinsCSpawnerKinds[12] = { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_calinca_ruins_c_data[] = {
    {"DAT/ST13T.BIN", (void *)&g_mandaRuinsBPuurianSubtypes, sizeof(g_mandaRuinsBPuurianSubtypes)},
    {"DAT/ST14T.BIN", (void *)&g_doorKeyExtraCollisionShapes, sizeof(g_doorKeyExtraCollisionShapes)},
    {"DAT/ST28T.BIN", (void *)&g_doorKeyExtraCollisionShapes, sizeof(g_doorKeyExtraCollisionShapes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCActorTypes, sizeof(g_calincaRuinsCActorTypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea0Doors, sizeof(g_calincaRuinsCArea0Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea0Entities, sizeof(g_calincaRuinsCArea0Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea1Doors, sizeof(g_calincaRuinsCArea1Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea1Entities, sizeof(g_calincaRuinsCArea1Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea2Doors, sizeof(g_calincaRuinsCArea2Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea2Entities, sizeof(g_calincaRuinsCArea2Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea3Doors, sizeof(g_calincaRuinsCArea3Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea3Entities, sizeof(g_calincaRuinsCArea3Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea4Doors, sizeof(g_calincaRuinsCArea4Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea4Entities, sizeof(g_calincaRuinsCArea4Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea5Doors, sizeof(g_calincaRuinsCArea5Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea5Entities, sizeof(g_calincaRuinsCArea5Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea5StartEntities, sizeof(g_calincaRuinsCArea5StartEntities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea6Doors, sizeof(g_calincaRuinsCArea6Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea6StartEntities, sizeof(g_calincaRuinsCArea6StartEntities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea7Doors, sizeof(g_calincaRuinsCArea7Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea7Entities, sizeof(g_calincaRuinsCArea7Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea7StartEntities, sizeof(g_calincaRuinsCArea7StartEntities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea8Doors, sizeof(g_calincaRuinsCArea8Doors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea8Entities, sizeof(g_calincaRuinsCArea8Entities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCArea8StartEntities, sizeof(g_calincaRuinsCArea8StartEntities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaCameras, sizeof(g_calincaRuinsCAreaCameras)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaDoors, sizeof(g_calincaRuinsCAreaDoors)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaDrawSettings, sizeof(g_calincaRuinsCAreaDrawSettings)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaEntities, sizeof(g_calincaRuinsCAreaEntities)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaFogLevels, sizeof(g_calincaRuinsCAreaFogLevels)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaScripts, sizeof(g_calincaRuinsCAreaScripts)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreaSignals, sizeof(g_calincaRuinsCAreaSignals)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCAreas0To8SpawnTriggers, sizeof(g_calincaRuinsCAreas0To8SpawnTriggers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCBackdrops, sizeof(g_calincaRuinsCBackdrops)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCBackgroundLayers, sizeof(g_calincaRuinsCBackgroundLayers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCBreakableFloorSubtypes, sizeof(g_calincaRuinsCBreakableFloorSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCCellZones, sizeof(g_calincaRuinsCCellZones)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCCountingGroups, sizeof(g_calincaRuinsCCountingGroups)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEmptyActorSubtypes, sizeof(g_calincaRuinsCEmptyActorSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEmptyModelSubtypes, sizeof(g_calincaRuinsCEmptyModelSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounter0Members, sizeof(g_calincaRuinsCEncounter0Members)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounter1Members, sizeof(g_calincaRuinsCEncounter1Members)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounter2Members, sizeof(g_calincaRuinsCEncounter2Members)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounterEnemies, sizeof(g_calincaRuinsCEncounterEnemies)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounterList, sizeof(g_calincaRuinsCEncounterList)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounterPicks, sizeof(g_calincaRuinsCEncounterPicks)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEncounters, sizeof(g_calincaRuinsCEncounters)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCEventScenes, sizeof(g_calincaRuinsCEventScenes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation0Spots, sizeof(g_calincaRuinsCFormation0Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation1Spots, sizeof(g_calincaRuinsCFormation1Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation2Spots, sizeof(g_calincaRuinsCFormation2Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation3Spots, sizeof(g_calincaRuinsCFormation3Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation4Spots, sizeof(g_calincaRuinsCFormation4Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation5Spots, sizeof(g_calincaRuinsCFormation5Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation6Spots, sizeof(g_calincaRuinsCFormation6Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormation7Spots, sizeof(g_calincaRuinsCFormation7Spots)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormationRanges, sizeof(g_calincaRuinsCFormationRanges)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCFormations, sizeof(g_calincaRuinsCFormations)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCHangekalSubtypes, sizeof(g_calincaRuinsCHangekalSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCHorokkoSubtypes, sizeof(g_calincaRuinsCHorokkoSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCJanfodenSubtypes, sizeof(g_calincaRuinsCJanfodenSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCMammooSubtypes, sizeof(g_calincaRuinsCMammooSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCMapTileTextures, sizeof(g_calincaRuinsCMapTileTextures)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCModelType11Subtypes, sizeof(g_calincaRuinsCModelType11Subtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCModelType39Subtypes, sizeof(g_calincaRuinsCModelType39Subtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCModelType40Subtypes, sizeof(g_calincaRuinsCModelType40Subtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCModelType68Subtypes, sizeof(g_calincaRuinsCModelType68Subtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCModelTypes, sizeof(g_calincaRuinsCModelTypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCObjectTypes, sizeof(g_calincaRuinsCObjectTypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade0And1Keys, sizeof(g_calincaRuinsCPaletteFade0And1Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade2Keys, sizeof(g_calincaRuinsCPaletteFade2Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade3Keys, sizeof(g_calincaRuinsCPaletteFade3Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade4Keys, sizeof(g_calincaRuinsCPaletteFade4Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade5Keys, sizeof(g_calincaRuinsCPaletteFade5Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade6Keys, sizeof(g_calincaRuinsCPaletteFade6Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFade7Keys, sizeof(g_calincaRuinsCPaletteFade7Keys)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCPaletteFades, sizeof(g_calincaRuinsCPaletteFades)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCRimblemenjiSubtypes, sizeof(g_calincaRuinsCRimblemenjiSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCRuinsElevatorSubtypes, sizeof(g_calincaRuinsCRuinsElevatorSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSmallTypes, sizeof(g_calincaRuinsCSmallTypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSnowlbitSubtypes, sizeof(g_calincaRuinsCSnowlbitSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSpawnGroup0, sizeof(g_calincaRuinsCSpawnGroup0)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSpawnGroups, sizeof(g_calincaRuinsCSpawnGroups)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSpawnTriggers, sizeof(g_calincaRuinsCSpawnTriggers)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCSpawnerKinds, sizeof(g_calincaRuinsCSpawnerKinds)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCTownspersonSubtypes, sizeof(g_calincaRuinsCTownspersonSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCTreasureChestSubtypes, sizeof(g_calincaRuinsCTreasureChestSubtypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCUnitTypes, sizeof(g_calincaRuinsCUnitTypes)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCVoiceClips, sizeof(g_calincaRuinsCVoiceClips)},
    {"DAT/ST2FT.BIN", (void *)&g_calincaRuinsCVoiceClipsHigh, sizeof(g_calincaRuinsCVoiceClipsHigh)},
    {"DAT/ST2FT.BIN", (void *)&g_doorKeyExtraCollisionShapes, sizeof(g_doorKeyExtraCollisionShapes)},
    {0},
};
