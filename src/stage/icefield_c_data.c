#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "auto_nav.h"
#include "callbacks.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_message_triggers.h"
#include "staff_roll_steps.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateFadingFlickerBurst(Unit *self);
void RunDialogueTriggerEvent(SmallEntity *trigger);
void UpdateMessageTrigger(SmallEntity *trigger);
void UpdateMammooSpawner(SmallEntity *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateHorokko(Actor *self);
void UpdatePoh(Actor *self);
void UpdateMammoo(Actor *self);
void UpdateRushMammoo(Actor *self);
void UpdateMammoo_Variant3(Actor *self);
void UpdateIcefieldProps(Model *self);
void UpdateRushMammooBeam(SceneObject *self);
void UpdateRushMammooBeam_KimotomaF(SceneObject *self);
void UpdateSnowstormOverlay(Unit *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void UpdateSightCheck(SmallEntity *self);
void UpdateDebrisBurst_Icefield(SmallEntity *self);
void UpdateCalbaniaPlainsASpawner(SmallEntity *self);
void SpawnHorokkoWhenPlayerNear(SmallEntity *self);

/* 0x800FB6E0 in DAT/ST1D01T.BIN */
ActorFunc g_icefieldCTownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x800FB6E4 in DAT/ST1D01T.BIN */
ActorFunc g_icefieldCHorokkoSubtypes[] = {
    UpdateHorokko,
};

/* 0x800FB6E8 in DAT/ST1D01T.BIN */
ActorFunc g_icefieldCPohSubtypes[] = {
    UpdatePoh,
};

/* 0x800FB6EC in DAT/ST1D01T.BIN */
ActorFunc g_icefieldCMammooSubtypes[] = {
    UpdateMammoo, UpdateMammoo, UpdateRushMammoo, UpdateMammoo_Variant3, UpdateMammoo,
};

/* 0x800FB7D4 in DAT/ST1D01T.BIN */
ModelFunc g_icefieldCPropsSubtypes[] = {
    UpdateIcefieldProps,
};

/* 0x800FB890 in DAT/ST1D01T.BIN */
SceneObjectFunc g_icefieldCObjectTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateRushMammooBeam,
};

/* 0x800FB8E4 in DAT/ST1D01T.BIN */
UnitFunc g_icefieldCUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateSnowstormOverlay, 0, 0, 0, 0, 0, 0, 0, UpdateFadingFlickerBurst,
};

/* 0x800FB92C in DAT/ST1D01T.BIN */
SmallEntityFunc g_icefieldCSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    UpdateDebrisBurst_Icefield,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMammooSpawner,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
    0,
    RunDialogueTriggerEvent,
    0,
    0,
    0,
    0,
    0,
    0,
    SpawnHorokkoWhenPlayerNear,
};

void RunEventScene13(EventScene *scene);

/* 0x800FBFFC in DAT/ST1D01T.BIN */
EventSceneStepFunc g_icefieldCEventScenes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, RunEventScene13,
};

void UpdateDebrisChunk(Model *self);
void UpdateDebrisChunk_Variant1(Model *self);
void UpdateDebrisChunk_Variant2(Model *self);
void UpdateFlickeringBarrier(Model *self);

/* 0x800FB7DC in DAT/ST1D01T.BIN */
ModelFunc g_icefieldCModelType20Subtypes[] = {
    UpdateDebrisChunk,
    UpdateDebrisChunk_Variant1,
    UpdateDebrisChunk_Variant2,
};

/* 0x800FB7E8 in DAT/ST1D01T.BIN */
ModelFunc g_icefieldCModelType28Subtypes[] = {
    UpdateFlickeringBarrier,
};

extern uint32_t g_icefieldCAreas0To2Sky[];

/* 0x800FBD78 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
SpawnTrigger g_icefieldCNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FBCE0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
uint32_t *g_icefieldCBackdrops[3] = {
    g_icefieldCAreas0To2Sky,
    g_icefieldCAreas0To2Sky,
    g_icefieldCAreas0To2Sky,
};

/* 0x800FBD80 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
SpawnTrigger *g_icefieldCSpawnTriggers[3] = {
    g_icefieldCNoSpawnTriggers,
    g_icefieldCNoSpawnTriggers,
    g_icefieldCNoSpawnTriggers,
};

/* clang-format off */
/* 0x800FC1D8 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
MapRenderSettings g_icefieldCAreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 6, 128, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3328, 1664, 832 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2304, 2304, 3072, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 128, { 3328, 1664, 832 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2304, 2304, 3072, 384 },
};
/* clang-format on */

extern ModelFunc g_icefieldCEmptyModelSubtypes[];

/* 0x800FB7EC in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
ModelFunc *g_icefieldCModelTypes[41] = {
    g_icefieldCEmptyModelSubtypes,
    g_icefieldCPropsSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_icefieldCModelType20Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_icefieldCModelType28Subtypes,
};

/* clang-format off */
/* 0x800FBD8C in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
EncounterEnemy g_icefieldCEncounterEnemies[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 0, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 1, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 2, 0, 0 } },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x29, 0, 0, 0, { 0, 3, 0, 0 } },
};
/* clang-format on */

/* 0x800FBDBC in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
signed char g_icefieldCEncounter0Members[8] = { 0, 1, 2, 3, -1, -1, -1, -1 };

/* 0x800FBDC4 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
Encounter g_icefieldCEncounterList[1] = {
    { g_icefieldCEncounter0Members, 0x0000, 800, 800, 90 },
};

/* 0x800FBDD0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
uint8_t g_icefieldCEncounterPicks[32] = { 0 };

/* clang-format off */
/* 0x800FBDF0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation0Spots[4] = {
    { -128, 0, -3584, 0 },
    { -256, 0, -3328, 0 },
    { -384, 0, -3072, 0 },
    { -512, 0, -2816, FORMATION_LAST | 0x0000 },
};

/* 0x800FBE10 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation3Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};

/* 0x800FBE30 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation1Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};

/* 0x800FBE50 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation2Spots[4] = {
    { -192, 0, -1536, 2048 },
    { -320, 0, -1280, 2048 },
    { -448, 0, -1024, 2048 },
    { -576, 0,  -768, FORMATION_LAST | 0x0800 },
};

/* 0x800FBE70 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation4Spots[4] = {
    { 128, 0, -3584, 0 },
    { 256, 0, -3328, 0 },
    { 384, 0, -3072, 0 },
    { 512, 0, -2816, FORMATION_LAST | 0x0000 },
};

/* 0x800FBE90 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation7Spots[4] = {
    { 1024, 0, -1536, 0 },
    {  896, 0, -1280, 0 },
    {  768, 0, -1024, 0 },
    {  640, 0,  -768, FORMATION_LAST | 0x0000 },
};

/* 0x800FBEB0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation5Spots[4] = {
    {  -640, 0, -1536, 0 },
    {  -768, 0, -1280, 0 },
    {  -896, 0, -1024, 0 },
    { -1024, 0,  -768, FORMATION_LAST | 0x0000 },
};

/* 0x800FBED0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationSpot g_icefieldCFormation6Spots[4] = {
    { 192, 0, -1536, 2048 },
    { 320, 0, -1280, 2048 },
    { 448, 0, -1024, 2048 },
    { 576, 0,  -768, FORMATION_LAST | 0x0800 },
};

/* 0x800FBEF0 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
Formation g_icefieldCFormations[8] = {
    { g_icefieldCFormation0Spots, 0, 0x0F, 0 },
    { g_icefieldCFormation1Spots, 0, 0x14, 0 },
    { g_icefieldCFormation2Spots, 0, 0x0F, 0 },
    { g_icefieldCFormation3Spots, 0, 0x14, 0 },
    { g_icefieldCFormation4Spots, 0, 0x00, 0 },
    { g_icefieldCFormation5Spots, 0, 0x00, 0 },
    { g_icefieldCFormation6Spots, 0, 0x00, 0 },
    { g_icefieldCFormation7Spots, 0, 0x00, 0 },
};
/* clang-format on */

/* 0x800FBF30 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
FormationRange g_icefieldCFormationRanges[2] = { { 0, 2 }, { 0, 0 } };

/* 0x800FBF34 in DAT/ST1D01T.BIN and DAT/ST1DT.BIN */
StageEncounters g_icefieldCEncounters = { g_icefieldCEncounterEnemies, g_icefieldCEncounterList,
                                          g_icefieldCEncounterPicks, g_icefieldCFormations,
                                          g_icefieldCFormationRanges };

extern ActorFunc g_icefieldCEmptyActorSubtypes[];

/* 0x800FB700 */
ActorFunc *g_icefieldCActorTypes[] = {
    g_icefieldCEmptyActorSubtypes,
    g_icefieldCTownspersonSubtypes,
    0,
    0,
    0,
    g_icefieldCHorokkoSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_icefieldCPohSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_icefieldCMammooSubtypes,
};

extern uint32_t g_icefieldCAreas0To2OpeningSky[];

/* 0x800FBB50 */
uint32_t *g_icefieldCOpeningBackdrops[] = {
    g_icefieldCAreas0To2OpeningSky,
    g_icefieldCAreas0To2OpeningSky,
    g_icefieldCAreas0To2OpeningSky,
};

extern EntitySpawn g_icefieldCArea0Entities[];
extern EntitySpawn g_icefieldCArea1Entities[];
extern EntitySpawn g_icefieldCArea2Entities[];

/* 0x800FBD64 */
EntitySpawn *g_icefieldCAreaEntities[] = {
    g_icefieldCArea0Entities,
    g_icefieldCArea1Entities,
    g_icefieldCArea2Entities,
};

extern AreaDoor g_icefieldCArea0Doors[];
extern AreaDoor g_icefieldCArea1Doors[];
extern AreaDoor g_icefieldCArea2Doors[];

/* 0x800FBFF0 */
AreaDoor *g_icefieldCAreaDoors[] = {
    g_icefieldCArea0Doors,
    g_icefieldCArea1Doors,
    g_icefieldCArea2Doors,
};

extern StageAreaUpdate g_calincaTundraAndIcefieldEmptyAreaUpdates[];
extern StageAreaUpdate g_icefieldCAreaUpdatesStory1[];
extern StageAreaUpdate g_icefieldCAreaUpdatesStory2To18[];

/* 0x800FC328 */
StageAreaUpdate *g_icefieldCStageAreaEvents[] = {
    g_calincaTundraAndIcefieldEmptyAreaUpdates, g_icefieldCAreaUpdatesStory1,     g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,           g_icefieldCAreaUpdatesStory2To18, g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,           g_icefieldCAreaUpdatesStory2To18, g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,           g_icefieldCAreaUpdatesStory2To18, g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,           g_icefieldCAreaUpdatesStory2To18, g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,           g_icefieldCAreaUpdatesStory2To18, g_icefieldCAreaUpdatesStory2To18,
    g_icefieldCAreaUpdatesStory2To18,
};

void Mammoo_Variant1_Init(Actor *self);
void Mammoo_Variant1_RunStep(Actor *self);
void RemoveActorState(struct Actor *self);

/* 0x800FCCCC */
extern ActorFunc g_mammooVariant1States[];

extern ActorFunc g_mammooVariant0States[];
extern ActorFunc g_mammooVariant4States[];

/* 0x800FCCE4 */
extern ActorFunc *g_mammooVariantStates[5];

/* 0x800FC058 */
MapTileTextures g_icefieldCMapTileTextures = {
    { { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
      { 0xC0, 0x20, 0xDF, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xE0, 0x40, 0xFF, 0x40 }, { 0xE0, 0x60, 0xFF, 0x60 },
      { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x40, 0x7F, 0x40 },
      { 0x40, 0xA0, 0x5F, 0xA0 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 },
      { 0x60, 0xA0, 0x7F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
      { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
      { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0x00, 0xE0, 0x1F, 0xE0 } },
    { { 0x00, 0x09, 0x08, 0x09 }, { 0x09, 0x09, 0x89, 0x89 }, { 0x06, 0x07, 0x01, 0x02 }, { 0x04, 0x05, 0x03, 0x09 },
      { 0xC7, 0x47, 0x07, 0x04 }, { 0x87, 0x86, 0xC7, 0x07 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x10, 0x11, 0x1A, 0x1B },
      { 0x10, 0x14, 0x1A, 0x1C }, { 0x10, 0x15, 0x1D, 0x09 }, { 0x16, 0x11, 0x09, 0x1E }, { 0x12, 0xDE, 0x1D, 0x09 },
      { 0x28, 0x29, 0x30, 0x31 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x66, 0x26, 0x26 },
      { 0x6B, 0x6B, 0x6B, 0xAC }, { 0x68, 0x28, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
      { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x10, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
      { 0x10, 0x11, 0x18, 0x30 }, { 0x35, 0x36, 0x3D, 0x3E }, { 0x34, 0x34, 0x34, 0x34 }, { 0x29, 0x2A, 0x2C, 0x2D },
      { 0x34, 0x32, 0x6D, 0x34 }, { 0x31, 0x34, 0xAD, 0x34 }, { 0x2B, 0x11, 0x32, 0x33 }, { 0x10, 0x28, 0x30, 0x31 } }
};

/* 0x800FC244 */
PaletteFadeKey g_icefieldCPaletteFade0Keys[2] = {
    { 0xB0, 0x02, 32, 0x00 },
    { 0xC0, 0x02, 32, 0x80 },
};

/* 0x800FC24C */
StagePaletteFade g_icefieldCPaletteFades[2] = {
    { g_icefieldCPaletteFade0Keys, 0 },
    { 0, 0 },
};

/* 0x800FB6DC */
ActorFunc g_icefieldCEmptyActorSubtypes[1] = { 0 };

/* 0x800FB7D8 */
ModelFunc g_icefieldCEmptyModelSubtypes[1] = { 0 };

/* 0x800FB9C0 */
BackgroundLayerSettings **g_icefieldCBackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800FB9CC */
uint32_t g_icefieldCAreas0To2OpeningSky[97] = {
    0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0,   0xC040A0, 0xC040A0,
    0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0,   0xC040A0, 0xC040A0,
    0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0, 0xC040A0,   0xC040A0, 0xC040A0,
    0xB84894, 0xB84894, 0xB05088, 0xB05088, 0xA45878, 0xA45878, 0x986068, 0x986068, 0x986068,   0x986068, 0x986068,
    0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068,   0x986068, 0x986068,
    0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068,   0x986068, 0x986068,
    0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068,   0x986068, 0x986068,
    0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068,   0x986068, 0x986068,
    0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0x986068, 0xFFFFFFFF,
};

/* 0x800FBB5C */
uint32_t g_icefieldCAreas0To2Sky[97] = {
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0,   0xE0D0A0, 0xE0D0A0,
    0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xE0D0A0, 0xFFFFFFFF,
};

/* clang-format off */
/* 0x800FBCEC */
EntitySpawn g_icefieldCArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -8704, -1, -8448, 3072 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FBD14 */
EntitySpawn g_icefieldCArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 768, -1, -5632, 2048 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FBD3C */
EntitySpawn g_icefieldCArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 768, -1, -5632, 2048 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FBD70 */
GroupSpawn *g_icefieldCSpawnGroups[] = {
    0,
    0,
};

/* clang-format off */
/* 0x800FBF48 */
AreaDoor g_icefieldCArea0Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x1D, 1, { 13568, -1568, 3328, 2048 },   { 768, -1, -6912, 2048 } },
    { 0, 0, 1, 0, MESSAGE_DOOR_LOCKED, 0x11, 0, { -13568, -1376, -8448, 1024 }, { 2816, -1, 12032, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FBF90 */
AreaDoor g_icefieldCArea1Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x1D, 0, { 768, -1376, -7424, 0 }, { 13568, -1, 2816, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FBFC0 */
AreaDoor g_icefieldCArea2Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x1D, 0, { 768, -1376, -7424, 0 }, { 13568, -1, 2816, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FC034 */
AreaCamera g_icefieldCAreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FC158 */
uint32_t g_icefieldCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

#if MML2_REGION_JP
/* 0x800FC25C */
MainDiscSegment g_icefieldCVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 480 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 3426 } } },
    { 11, 0, 0, { { 0x83, 0, 1219 } } }, { 11, 0, 0, { { 0x84, 0, 644 } } },  { 11, 0, 0, { { 0x85, 0, 1061 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1511 } } }, { 11, 0, 0, { { 0x88, 0, 680 } } },
    { 11, 0, 0, { { 0x89, 0, 425 } } },  { 11, 0, 0, { { 0x8A, 0, 522 } } },  { 11, 0, 0, { { 0x8B, 0, 1291 } } },
    { 11, 0, 0, { { 0x8C, 0, 3052 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 622 } } },
    { 11, 0, 0, { { 0x8F, 0, 2063 } } }, { 11, 0, 0, { { 0x90, 0, 784 } } },  { 11, 0, 0, { { 0x91, 0, 753 } } },
};
#else
/* 0x800FC25C */
MainDiscSegment g_icefieldCVoiceClipsHigh[18] = {
    { 11, 0, 0, { { 0x80, 0, 448 } } },  { 11, 0, 0, { { 0x81, 0, 289 } } },  { 11, 0, 0, { { 0x82, 0, 2210 } } },
    { 11, 0, 0, { { 0x83, 0, 1123 } } }, { 11, 0, 0, { { 0x84, 0, 580 } } },  { 11, 0, 0, { { 0x85, 0, 581 } } },
    { 11, 0, 0, { { 0x86, 0, 902 } } },  { 11, 0, 0, { { 0x87, 0, 1447 } } }, { 11, 0, 0, { { 0x88, 0, 648 } } },
    { 11, 0, 0, { { 0x89, 0, 393 } } },  { 11, 0, 0, { { 0x8A, 0, 362 } } },  { 11, 0, 0, { { 0x8B, 0, 747 } } },
    { 11, 0, 0, { { 0x8C, 0, 2732 } } }, { 11, 0, 0, { { 0x8D, 0, 973 } } },  { 11, 0, 0, { { 0x8E, 0, 462 } } },
    { 11, 0, 0, { { 0x8F, 0, 1903 } } }, { 11, 0, 0, { { 0x90, 0, 624 } } },  { 11, 0, 0, { { 0x91, 0, 689 } } },
};
#endif

/* 0x800FC2EC */
AreaSignal g_icefieldCAreaSignals[3] = {
    { 0x290020, 0, 0 },
    { 0x1340020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x800FC554 */
EntitySpawn g_stageAreaSpawn[1] = {
    { ENTITY_ACTIVE, 24, SPAWN_SMALL, SPAWN_STAGE_TYPE, 0x1B, 0, 5, 0, { MESSAGE_ICEFIELD_C_RETURN_TO_DROPSHIP, 0, 18, 0 }, 0, -1, 1536, 0x145 },
};
/* clang-format on */

/* 0x800FC568 */
AutoNavMarker g_icefieldCEarlyAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800004, 2304, -13568 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080011D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800FC5B8 */
AutoNavMarker g_icefieldCLateAutoNavExits[10] = {
    { 0xDA5B0010, 0, 0 },          { 0x80800104, 2256, -13056 },  { 0x80800110, 12032, 18688 },
    { 0x80800010, -4864, -26368 }, { 0x80800011, 4864, -11008 },  { 0x80800110, 3328, -12032 },
    { 0x8080001D, 2816, 13056 },   { 0x80800011, -13568, -8448 }, { 0x8080021D, 13568, 3328 },
    { 0x8080001D, 768, -7424 },
};

/* 0x800FC608 */
uint32_t g_icefieldCEarlyAutoNavAreas[7] = {
    0x1000004, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109111D, 0x7A0FFFF,
};

/* 0x800FC624 */
uint32_t g_icefieldCLateAutoNavAreas[7] = {
    0x1000104, 0x2011010, 0x2031110, 0x2051011, 0x207101D, 0x109121D, 0x7A0FFFF,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_icefield_c_data[] = {
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCActorTypes, sizeof(g_icefieldCActorTypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea0Doors, sizeof(g_icefieldCArea0Doors)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea0Entities, sizeof(g_icefieldCArea0Entities)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea1Doors, sizeof(g_icefieldCArea1Doors)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea1Entities, sizeof(g_icefieldCArea1Entities)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea2Doors, sizeof(g_icefieldCArea2Doors)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCArea2Entities, sizeof(g_icefieldCArea2Entities)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaCameras, sizeof(g_icefieldCAreaCameras)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaDoors, sizeof(g_icefieldCAreaDoors)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaDrawSettings, sizeof(g_icefieldCAreaDrawSettings)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaEntities, sizeof(g_icefieldCAreaEntities)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreaSignals, sizeof(g_icefieldCAreaSignals)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreas0To2OpeningSky, sizeof(g_icefieldCAreas0To2OpeningSky)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCAreas0To2Sky, sizeof(g_icefieldCAreas0To2Sky)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCBackdrops, sizeof(g_icefieldCBackdrops)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCBackgroundLayers, sizeof(g_icefieldCBackgroundLayers)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEarlyAutoNavAreas, sizeof(g_icefieldCEarlyAutoNavAreas)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEarlyAutoNavExits, sizeof(g_icefieldCEarlyAutoNavExits)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEmptyActorSubtypes, sizeof(g_icefieldCEmptyActorSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEmptyModelSubtypes, sizeof(g_icefieldCEmptyModelSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEncounter0Members, sizeof(g_icefieldCEncounter0Members)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEncounterEnemies, sizeof(g_icefieldCEncounterEnemies)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEncounterList, sizeof(g_icefieldCEncounterList)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEncounterPicks, sizeof(g_icefieldCEncounterPicks)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEncounters, sizeof(g_icefieldCEncounters)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCEventScenes, sizeof(g_icefieldCEventScenes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFogLevels, sizeof(g_icefieldCFogLevels)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation0Spots, sizeof(g_icefieldCFormation0Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation1Spots, sizeof(g_icefieldCFormation1Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation2Spots, sizeof(g_icefieldCFormation2Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation3Spots, sizeof(g_icefieldCFormation3Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation4Spots, sizeof(g_icefieldCFormation4Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation5Spots, sizeof(g_icefieldCFormation5Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation6Spots, sizeof(g_icefieldCFormation6Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormation7Spots, sizeof(g_icefieldCFormation7Spots)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormationRanges, sizeof(g_icefieldCFormationRanges)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCFormations, sizeof(g_icefieldCFormations)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCHorokkoSubtypes, sizeof(g_icefieldCHorokkoSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCLateAutoNavAreas, sizeof(g_icefieldCLateAutoNavAreas)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCLateAutoNavExits, sizeof(g_icefieldCLateAutoNavExits)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCMammooSubtypes, sizeof(g_icefieldCMammooSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCMapTileTextures, sizeof(g_icefieldCMapTileTextures)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCModelType20Subtypes, sizeof(g_icefieldCModelType20Subtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCModelType28Subtypes, sizeof(g_icefieldCModelType28Subtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCModelTypes, sizeof(g_icefieldCModelTypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCNoSpawnTriggers, sizeof(g_icefieldCNoSpawnTriggers)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCObjectTypes, sizeof(g_icefieldCObjectTypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCOpeningBackdrops, sizeof(g_icefieldCOpeningBackdrops)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCPaletteFade0Keys, sizeof(g_icefieldCPaletteFade0Keys)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCPaletteFades, sizeof(g_icefieldCPaletteFades)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCPohSubtypes, sizeof(g_icefieldCPohSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCPropsSubtypes, sizeof(g_icefieldCPropsSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCSmallTypes, sizeof(g_icefieldCSmallTypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCSpawnGroups, sizeof(g_icefieldCSpawnGroups)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCSpawnTriggers, sizeof(g_icefieldCSpawnTriggers)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCStageAreaEvents, sizeof(g_icefieldCStageAreaEvents)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCTownspersonSubtypes, sizeof(g_icefieldCTownspersonSubtypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCUnitTypes, sizeof(g_icefieldCUnitTypes)},
    {"DAT/ST1D01T.BIN", (void *)&g_icefieldCVoiceClipsHigh, sizeof(g_icefieldCVoiceClipsHigh)},
    {"DAT/ST1D01T.BIN", (void *)&g_stageAreaSpawn, sizeof(g_stageAreaSpawn)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCActorTypes, sizeof(g_icefieldCActorTypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea0Doors, sizeof(g_icefieldCArea0Doors)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea0Entities, sizeof(g_icefieldCArea0Entities)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea1Doors, sizeof(g_icefieldCArea1Doors)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea1Entities, sizeof(g_icefieldCArea1Entities)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea2Doors, sizeof(g_icefieldCArea2Doors)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCArea2Entities, sizeof(g_icefieldCArea2Entities)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaCameras, sizeof(g_icefieldCAreaCameras)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaDoors, sizeof(g_icefieldCAreaDoors)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaDrawSettings, sizeof(g_icefieldCAreaDrawSettings)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaEntities, sizeof(g_icefieldCAreaEntities)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreaSignals, sizeof(g_icefieldCAreaSignals)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreas0To2OpeningSky, sizeof(g_icefieldCAreas0To2OpeningSky)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCAreas0To2Sky, sizeof(g_icefieldCAreas0To2Sky)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCBackdrops, sizeof(g_icefieldCBackdrops)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCBackgroundLayers, sizeof(g_icefieldCBackgroundLayers)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEarlyAutoNavAreas, sizeof(g_icefieldCEarlyAutoNavAreas)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEarlyAutoNavExits, sizeof(g_icefieldCEarlyAutoNavExits)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEmptyActorSubtypes, sizeof(g_icefieldCEmptyActorSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEmptyModelSubtypes, sizeof(g_icefieldCEmptyModelSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEncounter0Members, sizeof(g_icefieldCEncounter0Members)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEncounterEnemies, sizeof(g_icefieldCEncounterEnemies)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEncounterList, sizeof(g_icefieldCEncounterList)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEncounterPicks, sizeof(g_icefieldCEncounterPicks)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEncounters, sizeof(g_icefieldCEncounters)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCEventScenes, sizeof(g_icefieldCEventScenes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFogLevels, sizeof(g_icefieldCFogLevels)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation0Spots, sizeof(g_icefieldCFormation0Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation1Spots, sizeof(g_icefieldCFormation1Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation2Spots, sizeof(g_icefieldCFormation2Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation3Spots, sizeof(g_icefieldCFormation3Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation4Spots, sizeof(g_icefieldCFormation4Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation5Spots, sizeof(g_icefieldCFormation5Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation6Spots, sizeof(g_icefieldCFormation6Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormation7Spots, sizeof(g_icefieldCFormation7Spots)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormationRanges, sizeof(g_icefieldCFormationRanges)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCFormations, sizeof(g_icefieldCFormations)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCHorokkoSubtypes, sizeof(g_icefieldCHorokkoSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCLateAutoNavAreas, sizeof(g_icefieldCLateAutoNavAreas)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCLateAutoNavExits, sizeof(g_icefieldCLateAutoNavExits)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCMammooSubtypes, sizeof(g_icefieldCMammooSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCMapTileTextures, sizeof(g_icefieldCMapTileTextures)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCModelType20Subtypes, sizeof(g_icefieldCModelType20Subtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCModelType28Subtypes, sizeof(g_icefieldCModelType28Subtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCModelTypes, sizeof(g_icefieldCModelTypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCNoSpawnTriggers, sizeof(g_icefieldCNoSpawnTriggers)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCObjectTypes, sizeof(g_icefieldCObjectTypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCOpeningBackdrops, sizeof(g_icefieldCOpeningBackdrops)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCPaletteFade0Keys, sizeof(g_icefieldCPaletteFade0Keys)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCPaletteFades, sizeof(g_icefieldCPaletteFades)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCPohSubtypes, sizeof(g_icefieldCPohSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCPropsSubtypes, sizeof(g_icefieldCPropsSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCSmallTypes, sizeof(g_icefieldCSmallTypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCSpawnGroups, sizeof(g_icefieldCSpawnGroups)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCSpawnTriggers, sizeof(g_icefieldCSpawnTriggers)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCStageAreaEvents, sizeof(g_icefieldCStageAreaEvents)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCTownspersonSubtypes, sizeof(g_icefieldCTownspersonSubtypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCUnitTypes, sizeof(g_icefieldCUnitTypes)},
    {"DAT/ST1DT.BIN", (void *)&g_icefieldCVoiceClipsHigh, sizeof(g_icefieldCVoiceClipsHigh)},
    {"DAT/ST1DT.BIN", (void *)&g_stageAreaSpawn, sizeof(g_stageAreaSpawn)},
    {0},
};
