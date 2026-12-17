#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "barrell_scene.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "callbacks.h"

void UpdateRoll_SulphurBottom(Actor *self);
void UpdateTron_SulphurBottom(Actor *self);
void UpdateServbot_SulphurBottom(Actor *self);
void UpdateBluecher_SulphurBottom(Actor *self);
void UpdateSulphurBottomShip_DeckScene(Actor *self);
void UpdateYuna_SulphurBottom(Actor *self);
void UpdateGeetz_SulphurBottom(Actor *self);
void UpdateGeetz_SulphurBottom_Variant1(Actor *self);
void UpdateGeetz_SulphurBottom_Variant2(Actor *self);
void UpdateGeetz_SulphurBottom_Variant3(Actor *self);
void UpdateBonBonne(Actor *self);
void UpdateYunaBody_SulphurBottomDeck(Actor *self);
void UpdateTeisel_SulphurBottom(Actor *self);
void UpdateSera_SulphurBottom(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateBonneDrache_SulphurBottom(Model *self);
void UpdateBonneDrache_SulphurBottomSpinner(Model *self);
void UpdateBonneDrache_SulphurBottom_Variant1(Model *self);
void UpdateGroundShockwave(Model *self);
void UpdateRuinsItemInHand(Model *self);
void UpdateGeetzWingtipTrail(Model *self);
void UpdateExplosionBlast_SulphurBottomDeck(SceneObject *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateGeetzWingShot(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateSulphurBottomDeckUnit(Unit *self);
void UpdateWhiteFlash(SmallEntity *self);
void UpdateSulphurBottomDeckArea0(StageEventState *state);
void SulphurBottomDeck_DoNothing(StageEventState *state);
void SulphurBottomDeck_DoNothing2(StageEventState *state);
void SulphurBottomDeck_DoNothing3(StageEventState *state);
void SulphurBottomDeck_DoNothing4(StageEventState *state);
void UpdateSulphurBottomDeckArea5(StageEventState *state);

/* 0x800F7F3C */
ActorFunc g_sulphurBottomDeckRollSubtypes[] = {
    UpdateRoll_SulphurBottom,
};

/* 0x800F7F40 */
ActorFunc g_sulphurBottomDeckTronSubtypes[] = {
    UpdateTron_SulphurBottom,
};

/* 0x800F7F44 */
ActorFunc g_sulphurBottomDeckServbotSubtypes[] = {
    UpdateServbot_SulphurBottom,
};

/* 0x800F7F48 */
ActorFunc g_sulphurBottomDeckBluecherSubtypes[] = {
    UpdateBluecher_SulphurBottom,
};

/* 0x800F7F4C */
ActorFunc g_sulphurBottomDeckBarrellSubtypes[] = {
    UpdateBarrell_SulphurBottom,
};

/* 0x800F7F50 */
ActorFunc g_sulphurBottomDeckSulphurBottomShipSubtypes[] = {
    UpdateSulphurBottomShip_DeckScene,
};

/* 0x800F7F54 */
ActorFunc g_sulphurBottomDeckYunaSubtypes[] = {
    UpdateYuna_SulphurBottom,
};

/* 0x800F7F58 */
ActorFunc g_sulphurBottomDeckGeetzSubtypes[] = {
    UpdateGeetz_SulphurBottom,
    UpdateGeetz_SulphurBottom_Variant1,
    UpdateGeetz_SulphurBottom_Variant2,
    UpdateGeetz_SulphurBottom_Variant3,
};

/* 0x800F7F68 */
ActorFunc g_sulphurBottomDeckBonBonneSubtypes[] = {
    UpdateBonBonne,
};

/* 0x800F7F6C */
ActorFunc g_sulphurBottomDeckYunaBodySubtypes[] = {
    UpdateYunaBody_SulphurBottomDeck,
};

/* 0x800F7F70 */
ActorFunc g_sulphurBottomDeckTeiselSubtypes[] = {
    UpdateTeisel_SulphurBottom,
};

/* 0x800F7F74 */
ActorFunc g_sulphurBottomDeckSeraSubtypes[] = {
    UpdateSera_SulphurBottom,
};

/* 0x800F8178 */
ModelFunc g_sulphurBottomDeckRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800F817C */
ModelFunc g_sulphurBottomDeckModelType06Subtypes[] = {
    UpdateBonneDrache_SulphurBottom,
    UpdateBonneDrache_SulphurBottomSpinner,
    UpdateBonneDrache_SulphurBottom_Variant1,
};

/* 0x800F8188 */
ModelFunc g_sulphurBottomDeckModelType11Subtypes[] = {
    UpdateGroundShockwave,
};

/* 0x800F818C */
ModelFunc g_sulphurBottomDeckModelType40Subtypes[] = {
    UpdateRuinsItemInHand,
};

/* 0x800F8190 */
ModelFunc g_sulphurBottomDeckModelType52Subtypes[] = {
    UpdateGeetzWingtipTrail,
};

/* 0x800F8314 */
SceneObjectFunc g_sulphurBottomDeckObjectTypes[] = {
    0,
    0,
    0,
    UpdateExplosionBlast_SulphurBottomDeck,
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
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateGeetzWingShot,
};

/* 0x800F83D8 */
UnitFunc g_sulphurBottomDeckUnitTypes[] = {
    0,
    0,
    0,
    UpdateBlastRing,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateScreenWave,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSulphurBottomDeckUnit,
};

/* 0x800F845C */
SmallEntityFunc g_sulphurBottomDeckSmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateWhiteFlash, 0,
};

/* 0x800F8DB8 */
StageAreaUpdate g_sulphurBottomDeckAreaUpdates[] = {
    UpdateSulphurBottomDeckArea0, SulphurBottomDeck_DoNothing,  SulphurBottomDeck_DoNothing2,
    SulphurBottomDeck_DoNothing3, SulphurBottomDeck_DoNothing4, UpdateSulphurBottomDeckArea5,
};

extern ActorFunc g_sulphurBottomDeckRollSubtypes[];
extern ActorFunc g_sulphurBottomDeckTronSubtypes[];
extern ActorFunc g_sulphurBottomDeckServbotSubtypes[];
extern ActorFunc g_sulphurBottomDeckBluecherSubtypes[];
extern ActorFunc g_sulphurBottomDeckBarrellSubtypes[];
extern ActorFunc g_sulphurBottomDeckSulphurBottomShipSubtypes[];
extern ActorFunc g_sulphurBottomDeckYunaSubtypes[];
extern ActorFunc g_sulphurBottomDeckGeetzSubtypes[];
extern ActorFunc g_sulphurBottomDeckBonBonneSubtypes[];
extern ActorFunc g_sulphurBottomDeckYunaBodySubtypes[];
extern ActorFunc g_sulphurBottomDeckTeiselSubtypes[];
extern ActorFunc g_sulphurBottomDeckSeraSubtypes[];
extern ModelFunc g_sulphurBottomDeckRisingSmokeSubtypes[];
extern ModelFunc g_sulphurBottomDeckModelType06Subtypes[];
extern ModelFunc g_sulphurBottomDeckModelType11Subtypes[];
extern ModelFunc g_sulphurBottomDeckModelType40Subtypes[];
extern ModelFunc g_sulphurBottomDeckModelType52Subtypes[];

/* 0x800F7F78 */
ActorFunc *g_sulphurBottomDeckActorTypes[128] = {
    /* 0x00 */ 0,
    0,
    g_sulphurBottomDeckRollSubtypes,
    0,
    0,
    0,
    0,
    0,
    /* 0x08 */ 0,
    g_sulphurBottomDeckTronSubtypes,
    0,
    g_sulphurBottomDeckServbotSubtypes,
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
    g_sulphurBottomDeckBluecherSubtypes,
    0,
    /* 0x18 */ 0,
    0,
    g_sulphurBottomDeckBarrellSubtypes,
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
    g_sulphurBottomDeckSulphurBottomShipSubtypes,
    /* 0x28 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_sulphurBottomDeckYunaSubtypes,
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
    g_sulphurBottomDeckGeetzSubtypes,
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
    /* 0x50 */ g_sulphurBottomDeckBonBonneSubtypes,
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
    /* 0x68 */ g_sulphurBottomDeckYunaBodySubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    /* 0x70 */ 0,
    0,
    g_sulphurBottomDeckTeiselSubtypes,
    0,
    0,
    g_sulphurBottomDeckSeraSubtypes,
    0,
    0,
    /* 0x78 */ 0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};

/* 0x800F8194 */
ModelFunc *g_sulphurBottomDeckModelTypes[96] = {
    /* 0x00 */ 0,
    0,
    0,
    g_sulphurBottomDeckRisingSmokeSubtypes,
    0,
    0,
    g_sulphurBottomDeckModelType06Subtypes,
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
    g_sulphurBottomDeckModelType11Subtypes,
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
    /* 0x40 */ g_sulphurBottomDeckModelType40Subtypes,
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
    g_sulphurBottomDeckModelType52Subtypes,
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
    0
};

/* 0x800F8650 */
EntitySpawn g_sulphurBottomDeckArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F8678 */
EntitySpawn g_sulphurBottomDeckArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F86A0 */
EntitySpawn g_sulphurBottomDeckArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F86DC */
EntitySpawn g_sulphurBottomDeckArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F8704 */
EntitySpawn g_sulphurBottomDeckArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F872C */
EntitySpawn g_sulphurBottomDeckArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 }, /* MegaMan */
    { LIST_END },
};

/* 0x800F8754 */
EntitySpawn *g_sulphurBottomDeckAreaEntities[6] = {
    g_sulphurBottomDeckArea0Entities, g_sulphurBottomDeckArea1Entities, g_sulphurBottomDeckArea2Entities,
    g_sulphurBottomDeckArea3Entities, g_sulphurBottomDeckArea4Entities, g_sulphurBottomDeckArea5Entities
};

/* 0x800F8788 */
SpawnTrigger g_sulphurBottomDeckArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800F8790 */
SpawnTrigger *g_sulphurBottomDeckSpawnTriggers[6] = {
    g_sulphurBottomDeckArea0SpawnTriggers, g_sulphurBottomDeckArea0SpawnTriggers, g_sulphurBottomDeckArea0SpawnTriggers,
    g_sulphurBottomDeckArea0SpawnTriggers, g_sulphurBottomDeckArea0SpawnTriggers, g_sulphurBottomDeckArea0SpawnTriggers
};

/* 0x800F87A8 */
AreaDoor g_sulphurBottomDeckArea0Doors[1] = {
    { LIST_END },
};

/* 0x800F87C0 */
AreaDoor g_sulphurBottomDeckArea1Doors[1] = {
    { LIST_END },
};

/* 0x800F87D8 */
AreaDoor g_sulphurBottomDeckArea2Doors[1] = {
    { LIST_END },
};

/* 0x800F87F0 */
AreaDoor g_sulphurBottomDeckArea3Doors[1] = {
    { LIST_END },
};

/* 0x800F8808 */
AreaDoor g_sulphurBottomDeckArea4Doors[1] = {
    { LIST_END },
};

/* 0x800F8820 */
AreaDoor g_sulphurBottomDeckArea5Doors[1] = {
    { LIST_END },
};

/* 0x800F8838 */
AreaDoor *g_sulphurBottomDeckAreaDoors[6] = { g_sulphurBottomDeckArea0Doors, g_sulphurBottomDeckArea1Doors,
                                              g_sulphurBottomDeckArea2Doors, g_sulphurBottomDeckArea3Doors,
                                              g_sulphurBottomDeckArea4Doors, g_sulphurBottomDeckArea5Doors };

extern uint32_t g_sulphurBottomDeckArea3Sky[];
extern GroupSpawn g_sulphurBottomDeckSpawnGroup0[];

/* 0x800F8638 */
uint32_t *g_sulphurBottomDeckBackdrops[6] = {
    0, 0, 0, g_sulphurBottomDeckArea3Sky, 0, g_sulphurBottomDeckArea3Sky,
};

/* 0x800F8784 */
GroupSpawn *g_sulphurBottomDeckSpawnGroups[1] = {
    g_sulphurBottomDeckSpawnGroup0,
};

extern PaletteFadeKey g_sulphurBottomDeckPaletteFade1Steps[];

/* 0x800F8B30 */
PaletteFadeKey g_sulphurBottomDeckPaletteFade0Steps[14] = {
    { 0xE0, 0x00, 5, 0 }, { 0xE1, 0x00, 5, 0 },
    { 0xE2, 0x00, 5, 0 }, { 0xE3, 0x00, 5, 0 },
    { 0xE4, 0x00, 5, 0 }, { 0xE5, 0x00, 5, 0 },
    { 0xE6, 0x00, 5, 0 }, { 0xE7, 0x00, 5, 0 },
    { 0xE6, 0x00, 5, 0 }, { 0xE5, 0x00, 5, 0 },
    { 0xE4, 0x00, 5, 0 }, { 0xE3, 0x00, 5, 0 },
    { 0xE2, 0x00, 5, 0 }, { 0xE1, 0x00, 5, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F8BA0 */
StagePaletteFade g_sulphurBottomDeckPaletteFades[2] = {
    { g_sulphurBottomDeckPaletteFade0Steps, 0 },
    { g_sulphurBottomDeckPaletteFade1Steps, 0 },
};

void Barrell_SulphurBottomDeck_Variant0_ReactToCues(Actor *self, EventScene *scene);
void Barrell_SulphurBottomDeck_Variant1_ReactToCues(Actor *self, EventScene *scene);
void Barrell_SulphurBottomDeck_Variant2_ReactToCues(Actor *self, EventScene *scene);

/* 0x800F90B0 */
ActorSceneFunc g_sulphurBottomDeckBarrellVariants[] = {
    Barrell_SulphurBottomDeck_Variant0_ReactToCues,
    Barrell_SulphurBottomDeck_Variant1_ReactToCues,
    Barrell_SulphurBottomDeck_Variant2_ReactToCues,
};

void Geetz_SulphurBottom_Init(Actor *self, EventScene *scene);
void Geetz_SulphurBottom_RunVariant(Actor *self, EventScene *scene);
void RemoveActorState(struct Actor *self);

/* 0x800F94F8 */
Handler g_geetzSulphurBottomStates[3] = {
    Geetz_SulphurBottom_Init,
    Geetz_SulphurBottom_RunVariant,
    RemoveActorState,
};

/* 0x800F849C */
BackgroundLayerSettings **g_sulphurBottomDeckBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F84B4 */
uint32_t g_sulphurBottomDeckArea3Sky[97] = {
    0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040,   0xE03040, 0xE03040,
    0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040, 0xE03040,   0xE03040, 0xE23642,
    0xE23642, 0xE43C44, 0xE43C44, 0xE64246, 0xE64246, 0xE84848, 0xE84848, 0xEA4E4A, 0xEA4E4A,   0xEC544C, 0xEC544C,
    0xEE5A4E, 0xEE5A4E, 0xF06050, 0xF06050, 0xE87060, 0xE87060, 0xE08070, 0xE08070, 0xE08070,   0xE08070, 0xE08070,
    0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070,   0xE08070, 0xE08070,
    0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070,   0xE08070, 0xE08070,
    0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070,   0xE08070, 0xE08070,
    0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070,   0xE08070, 0xE08070,
    0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xE08070, 0xFFFFFFFF,
};

/* 0x800F876C */
GroupSpawn g_sulphurBottomDeckSpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F8850 */
EventSceneStepFunc g_sulphurBottomDeckEventScenes[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

/* 0x800F8890 */
AreaCamera g_sulphurBottomDeckAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F88D8 */
MapTileTextures g_sulphurBottomDeckMapTileTextures = {
    { { 0x80, 0x00, 0x9F, 0x00 }, { 0x60, 0xC0, 0x7F, 0xC0 }, { 0x80, 0x00, 0x9F, 0x00 }, { 0x80, 0x60, 0x9F, 0x60 },
      { 0xA0, 0x60, 0xBF, 0x60 }, { 0xA0, 0x00, 0xBF, 0x00 }, { 0x80, 0x80, 0x9F, 0x80 }, { 0xA0, 0x80, 0xBF, 0x80 },
      { 0x80, 0xA0, 0x9F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x20, 0xC0, 0x3F, 0xC0 }, { 0x80, 0x20, 0x9F, 0x20 },
      { 0xC0, 0x40, 0xDF, 0x40 }, { 0xC0, 0x20, 0xDF, 0x20 }, { 0x80, 0x00, 0x9F, 0x00 }, { 0xA0, 0x20, 0xBF, 0x20 },
      { 0xE0, 0x00, 0xFF, 0x00 }, { 0x40, 0xC0, 0x5F, 0xC0 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0xC0, 0x00, 0xDF, 0x00 }, { 0xE0, 0xE0, 0xFF, 0xE0 } },
    { { 0x00, 0x01, 0x08, 0x09 }, { 0x00, 0x01, 0x33, 0x33 }, { 0x12, 0x13, 0x1A, 0x1B }, { 0x00, 0x13, 0x1A, 0x06 },
      { 0x12, 0x01, 0x06, 0x1B }, { 0x02, 0x03, 0x0A, 0x0B }, { 0x06, 0x21, 0x28, 0x0B }, { 0x20, 0x06, 0x0A, 0x29 },
      { 0x02, 0x23, 0x2A, 0x06 }, { 0x22, 0x03, 0x06, 0x2B }, { 0x7F, 0x31, 0x38, 0x0B }, { 0x1F, 0x1F, 0x27, 0x27 },
      { 0x1E, 0x0F, 0x0F, 0x09 }, { 0x9E, 0x17, 0x17, 0x06 }, { 0x10, 0x51, 0x18, 0x19 }, { 0x0D, 0x47, 0x4A, 0x0D },
      { 0xC7, 0x47, 0x47, 0x47 }, { 0x72, 0x72, 0x72, 0x32 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x06, 0x06, 0x06, 0x06 }, { 0x3F, 0x3F, 0x3F, 0x3F } }
};

/* 0x800F89D8 */
uint8_t g_sulphurBottomDeckFogLevels[128] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F8A58 */
MapRenderSettings g_sulphurBottomDeckAreaDrawSettings[6] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 4, 66, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 768, 0, 64, 2560, 2816, 5632, 384 },
};
/* clang-format on */

/* 0x800F8B68 */
PaletteFadeKey g_sulphurBottomDeckPaletteFade1Steps[14] = {
    { 0xF0, 0x00, 14, 0 }, { 0xF1, 0x00, 1, 0 },
    { 0xF1, 0x00, 14, 0 }, { 0xF2, 0x00, 1, 0 },
    { 0xF2, 0x00, 14, 0 }, { 0xF3, 0x00, 1, 0 },
    { 0xF3, 0x00, 14, 0 }, { 0xF4, 0x00, 1, 0 },
    { 0xF4, 0x00, 14, 0 }, { 0xF5, 0x00, 1, 0 },
    { 0xF5, 0x00, 14, 0 }, { 0xF6, 0x00, 1, 0 },
    { 0xF6, 0x00, 14, 0 }, { 0xF7, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x800F8BB0 */
MainDiscSegment g_sulphurBottomDeckStageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13545 } } },  { 2, 0, 13544, { { 0x1, 1, 6953 } } },
    { 2, 1, 6952, { { 0x1, 1, 20305 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11107 } } },
    { 2, 0, 11104, { { 0x3, 0, 20291 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3527 } } },   { 2, 0, 3520, { { 0x7, 0, 4799 } } },
    { 2, 0, 4792, { { 0x7, 0, 8351 } } },   { 2, 0, 8344, { { 0x7, 0, 39255 } } },
    { 2, 0, 39248, { { 0x7, 0, 55871 } } }, { 2, 0, 55864, { { 0x7, 0, 58199 } } },
    { 2, 0, 58192, { { 0x7, 0, 61591 } } }, { 2, 0, 61584, { { 0x7, 0, 63759 } } },
};
#else
/* 0x800F8BB0 */
MainDiscSegment g_sulphurBottomDeckStageVoiceClipList[30] = {
    { 2, 0, 0, { { 0, 0, 21104 } } },       { 2, 0, 21104, { { 0, 0, 38288 } } },
    { 2, 0, 38288, { { 0, 1, 5168 } } },    { 2, 0, 0, { { 0x1, 0, 7145 } } },
    { 2, 0, 7144, { { 0x1, 0, 13721 } } },  { 2, 0, 13720, { { 0x1, 1, 7129 } } },
    { 2, 1, 7128, { { 0x1, 1, 20481 } } },  { 2, 0, 0, { { 0x2, 0, 6250 } } },
    { 2, 0, 6248, { { 0x2, 0, 23682 } } },  { 2, 0, 0, { { 0x3, 0, 11099 } } },
    { 2, 0, 11096, { { 0x3, 0, 20283 } } }, { 2, 0, 0, { { 0x4, 0, 12948 } } },
    { 2, 0, 12944, { { 0x4, 0, 15972 } } }, { 2, 0, 15968, { { 0x4, 0, 28628 } } },
    { 2, 0, 0, { { 0x5, 0, 1805 } } },      { 2, 0, 1800, { { 0x5, 0, 5357 } } },
    { 2, 0, 5352, { { 0x5, 0, 11853 } } },  { 2, 0, 11848, { { 0x5, 0, 37693 } } },
    { 2, 0, 0, { { 0x6, 0, 24702 } } },     { 2, 0, 24696, { { 0x6, 0, 29974 } } },
    { 2, 0, 29968, { { 0x6, 0, 34550 } } }, { 2, 0, 0, { { 0x7, 0, 2135 } } },
    { 2, 0, 2128, { { 0x7, 0, 3607 } } },   { 2, 0, 3600, { { 0x7, 0, 4919 } } },
    { 2, 0, 4912, { { 0x7, 0, 8471 } } },   { 2, 0, 8464, { { 0x7, 0, 39375 } } },
    { 2, 0, 39368, { { 0x7, 0, 55991 } } }, { 2, 0, 55984, { { 0x7, 0, 58319 } } },
    { 2, 0, 58312, { { 0x7, 0, 61711 } } }, { 2, 0, 61704, { { 0x7, 0, 63143 } } },
};
#endif

#if MML2_REGION_JP
/* 0x800F8CA0 */
MainDiscSegment g_sulphurBottomDeckStageVoiceClipListHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 736 } } },    { 19, 0, 0, { { 0x81, 0, 1345 } } },  { 19, 0, 0, { { 0x82, 0, 1410 } } },
    { 19, 0, 0, { { 0x83, 0, 1347 } } },   { 19, 0, 0, { { 0x84, 0, 932 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 648 } } },
    { 19, 0, 0, { { 0x89, 0, 1033 } } },   { 19, 0, 0, { { 0x8A, 0, 1066 } } },  { 19, 0, 0, { { 0x8B, 0, 523 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 749 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 591 } } },    { 19, 0, 0, { { 0x90, 0, 1232 } } },  { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1266 } } },   { 19, 0, 0, { { 0x93, 0, 979 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 405 } } },    { 19, 0, 0, { { 0x96, 0, 1334 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 505 } } },    { 19, 0, 480, { { 0x99, 0, 793 } } }, { 19, 0, 0, { { 0x9A, 0, 698 } } },
    { 19, 0, 672, { { 0x9A, 0, 1306 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 1051 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 893 } } },
};
#else
/* 0x800F8CA0 */
MainDiscSegment g_sulphurBottomDeckStageVoiceClipListHigh[35] = {
    { 19, 0, 0, { { 0x80, 0, 704 } } },    { 19, 0, 0, { { 0x81, 0, 929 } } },   { 19, 0, 0, { { 0x82, 0, 1282 } } },
    { 19, 0, 0, { { 0x83, 0, 1571 } } },   { 19, 0, 0, { { 0x84, 0, 740 } } },   { 19, 0, 0, { { 0x85, 0, 933 } } },
    { 19, 0, 0, { { 0x86, 0, 934 } } },    { 19, 0, 0, { { 0x87, 0, 455 } } },   { 19, 0, 0, { { 0x88, 0, 456 } } },
    { 19, 0, 0, { { 0x89, 0, 617 } } },    { 19, 0, 0, { { 0x8A, 0, 1034 } } },  { 19, 0, 0, { { 0x8B, 0, 395 } } },
    { 19, 0, 0, { { 0x8C, 0, 748 } } },    { 19, 0, 0, { { 0x8D, 0, 685 } } },   { 19, 0, 0, { { 0x8E, 0, 718 } } },
    { 19, 0, 0, { { 0x8F, 0, 399 } } },    { 19, 0, 0, { { 0x90, 0, 688 } } },   { 19, 0, 0, { { 0x91, 0, 497 } } },
    { 19, 0, 0, { { 0x92, 0, 1234 } } },   { 19, 0, 0, { { 0x93, 0, 947 } } },   { 19, 0, 0, { { 0x94, 0, 1268 } } },
    { 19, 0, 0, { { 0x95, 0, 533 } } },    { 19, 0, 0, { { 0x96, 0, 1238 } } },  { 19, 0, 0, { { 0x97, 0, 567 } } },
    { 19, 0, 544, { { 0x97, 0, 951 } } },  { 19, 0, 0, { { 0x98, 0, 248 } } },   { 19, 0, 224, { { 0x98, 0, 728 } } },
    { 19, 0, 0, { { 0x99, 0, 377 } } },    { 19, 0, 352, { { 0x99, 0, 697 } } }, { 19, 0, 0, { { 0x9A, 0, 602 } } },
    { 19, 0, 576, { { 0x9A, 0, 1178 } } }, { 19, 0, 0, { { 0x9B, 0, 475 } } },   { 19, 0, 448, { { 0x9B, 0, 987 } } },
    { 19, 0, 0, { { 0x9C, 0, 572 } } },    { 19, 0, 0, { { 0x9D, 0, 701 } } },
};
#endif

/* 0x800FAC8C */
EntitySpawn g_sulphurBottomDeckEvent5BSpawn1[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x3F, 3, 1, 0, { 0, 0, 0, 0 }, 0, -720, 0, 0 },
};

/* 0x800FACA0 */
EntitySpawn g_sulphurBottomDeckEvent5BSpawn2[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 0, 4096, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_sulphur_bottom_deck_data[] = {
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckBarrellVariants, sizeof(g_sulphurBottomDeckBarrellVariants)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckStageVoiceClipList, sizeof(g_sulphurBottomDeckStageVoiceClipList)},
    {"DAT/ST4BT.BIN", (void *)&g_sulphurBottomDeckStageVoiceClipListHigh, sizeof(g_sulphurBottomDeckStageVoiceClipListHigh)},
    {0},
};
