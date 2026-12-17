#include "background_layer_data.h"
#include "area_camera.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gatz_human_form.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_effect_state_runners.h"
#include "stage_tables.h"
#include "state_tables.h"

void UpdateBluecher_AfterForbiddenIsland(Actor *self);
void UpdateBarrell_AfterForbiddenIsland(Actor *self);
void UpdateSulphurBottomSailor_AfterForbiddenIsland(Actor *self);
void UpdateGlyde_AfterForbiddenIsland(Actor *self);
void UpdateTeisel_AfterForbiddenIsland(Actor *self);
void UpdateSulphurBottomShip_AfterForbiddenIsland(Actor *self);
void UpdateTron_AfterForbiddenIsland(Actor *self);
void UpdateYuna_AfterForbiddenIsland(Actor *self);
void UpdateKlaymoor_AfterForbiddenIsland(Actor *self);
void UpdateGatz_AfterForbiddenIsland(Actor *self);
void UpdateGeetzHumanForm_AfterForbiddenIsland(Actor *self);
void UpdateSera_AfterForbiddenIsland(Actor *self);
void UpdateYunaBody_Stage1C(Actor *self);
void UpdateSeraOnSulphurBottom(Actor *self);
void UpdateAfterForbiddenIslandProps(Model *self);
void UpdateWeatherParticles(Model *self);
void UpdateSunLensFlare(SmallEntity *self);

/* 0x800F26C4 */
ActorFunc g_stage1CBluecherSubtypes[] = {
    UpdateBluecher_AfterForbiddenIsland,
};

/* 0x800F26C8 */
ActorFunc g_stage1CBarrellSubtypes[] = {
    UpdateBarrell_AfterForbiddenIsland,
};

/* 0x800F26CC */
ActorFunc g_stage1CSulphurBottomSailorSubtypes[] = {
    UpdateSulphurBottomSailor_AfterForbiddenIsland,
};

/* 0x800F26D0 */
ActorFunc g_stage1CGlydeSubtypes[] = {
    UpdateGlyde_AfterForbiddenIsland,
};

/* 0x800F26D4 */
ActorFunc g_stage1CTeiselSubtypes[] = {
    UpdateTeisel_AfterForbiddenIsland,
};

/* 0x800F26D8 */
ActorFunc g_stage1CSulphurBottomShipSubtypes[] = {
    UpdateSulphurBottomShip_AfterForbiddenIsland,
};

/* 0x800F26DC */
ActorFunc g_stage1CTronSubtypes[] = {
    UpdateTron_AfterForbiddenIsland,
};

/* 0x800F26E0 */
ActorFunc g_stage1CYunaSubtypes[] = {
    UpdateYuna_AfterForbiddenIsland,
};

/* 0x800F26E4 */
ActorFunc g_stage1CKlaymoorSubtypes[] = {
    UpdateKlaymoor_AfterForbiddenIsland,
};

/* 0x800F26E8 */
ActorFunc g_stage1CGatzSubtypes[] = {
    UpdateGatz_AfterForbiddenIsland,
};

/* 0x800F26EC */
ActorFunc g_stage1CGatzHumanFormSubtypes[] = {
    UpdateGatzHumanForm,
};

/* 0x800F26F0 */
ActorFunc g_stage1CGeetzHumanFormSubtypes[] = {
    UpdateGeetzHumanForm_AfterForbiddenIsland,
};

/* 0x800F26F4 */
ActorFunc g_stage1CSeraSubtypes[] = {
    UpdateSera_AfterForbiddenIsland,
};

/* 0x800F26F8 */
ActorFunc g_stage1CYunaBodySubtypes[] = {
    UpdateYunaBody_Stage1C,
};

/* 0x800F26FC */
ActorFunc g_stage1CSeraOnSulphurBottomSubtypes[] = {
    UpdateSeraOnSulphurBottom,
};

/* 0x800F28B4 */
ModelFunc g_stage1CAfterForbiddenIslandPropsSubtypes[] = {
    UpdateAfterForbiddenIslandProps,
};

/* 0x800F28B8 */
ModelFunc g_stage1CWeatherParticlesSubtypes[] = {
    UpdateWeatherParticles,
};

/* 0x800F2A00 */
UnitFunc g_stage1CUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateCutsceneLightEffect,
};

/* 0x800F2A68 */
SmallEntityFunc g_stage1CSmallTypes[] = {
    0,
    UpdateSunLensFlare,
};

extern ModelFunc g_stage1CSulphurBottomVentSubtypes[];
extern ModelFunc g_stage1CSeraRoomChairSubtypes[];

/* 0x800F26C0 */
/* Unused actor type 0 has one null subtype. */
ActorFunc g_stage1CEmptyActorSubtypes[1] = { 0 };

/* clang-format off */
/* 0x800F2700 */
ActorFunc *g_stage1CActorTypes[108] = {
    /* 0x00 */ g_stage1CEmptyActorSubtypes, 0, 0, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, g_stage1CBluecherSubtypes, 0,
    /* 0x18 */ 0, 0, g_stage1CBarrellSubtypes, 0, 0, g_stage1CSulphurBottomSailorSubtypes, g_stage1CGlydeSubtypes,
               0,
    /* 0x20 */ 0, g_stage1CTeiselSubtypes, 0, 0, 0, 0, 0, g_stage1CSulphurBottomShipSubtypes,
    /* 0x28 */ g_stage1CTronSubtypes, 0, 0, 0, 0, 0, 0, g_stage1CYunaSubtypes,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, g_stage1CKlaymoorSubtypes, 0, 0, g_stage1CGatzSubtypes,
    /* 0x40 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x50 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x58 */ 0, g_stage1CGatzHumanFormSubtypes, g_stage1CGeetzHumanFormSubtypes, 0, 0, g_stage1CSeraSubtypes, 0, 0,
    /* 0x60 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x68 */ g_stage1CYunaBodySubtypes, 0, 0, g_stage1CSeraOnSulphurBottomSubtypes
};
/* clang-format on */

/* 0x800F28B0 */
/* Unused model type 0 has one null subtype. */
ModelFunc g_stage1CEmptyModelSubtypes[1] = { 0 };

/* clang-format off */
/* 0x800F28C4 */
ModelFunc *g_stage1CModelTypes[78] = {
    /* 0x00 */ g_stage1CEmptyModelSubtypes, g_stage1CAfterForbiddenIslandPropsSubtypes,
               g_stage1CWeatherParticlesSubtypes, 0, 0, 0, 0, 0,
    /* 0x08 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x10 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x18 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x20 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x28 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x30 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x38 */ 0, 0, 0, 0, 0, 0, 0, 0,
    /* 0x40 */ 0, g_stage1CSulphurBottomVentSubtypes, 0, 0, 0, 0, 0, 0,
    /* 0x48 */ 0, 0, 0, 0, 0, g_stage1CSeraRoomChairSubtypes
};
/* clang-format on */

/* 0x800F2A88 */
uint32_t g_stage1CArea0Sky[97] = {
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
    0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0x00E0D0A0, 0xFFFFFFFF
};

/* 0x800F2C0C */
uint32_t *g_stage1CBackdrops[6] = { g_stage1CArea0Sky, g_stage1CArea0Sky, g_stage1CArea0Sky, 0, 0, g_stage1CArea0Sky };

/* clang-format off */
/* 0x800F2C24 */
EntitySpawn g_stage1CArea0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800F2C4C */
EntitySpawn g_stage1CArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800F2C74 */
EntitySpawn g_stage1CArea2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800F2C9C */
EntitySpawn g_stage1CArea3Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800F2CC4 */
EntitySpawn g_stage1CArea4Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* clang-format off */
/* 0x800F2CEC */
EntitySpawn g_stage1CArea5Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { LIST_END }
};
/* clang-format on */

/* 0x800F2D14 */
EntitySpawn *g_stage1CAreaEntities[6] = { g_stage1CArea0Entities, g_stage1CArea1Entities, g_stage1CArea2Entities,
                                          g_stage1CArea3Entities, g_stage1CArea4Entities, g_stage1CArea5Entities };

/* clang-format off */
/* 0x800F2D34 */
SpawnTrigger g_stage1CNoSpawnTriggers[1] = {
    { LIST_END }
};
/* clang-format on */

/* 0x800F2D3C */
SpawnTrigger *g_stage1CSpawnTriggers[6] = { g_stage1CNoSpawnTriggers, g_stage1CNoSpawnTriggers,
                                            g_stage1CNoSpawnTriggers, g_stage1CNoSpawnTriggers,
                                            g_stage1CNoSpawnTriggers, g_stage1CNoSpawnTriggers };

/* clang-format off */
/* 0x800F2D54 */
AreaDoor g_stage1CNoDoors[1] = {
    { LIST_END }
};
/* clang-format on */

/* 0x800F2D6C */
AreaDoor *g_stage1CAreaDoors[6] = { g_stage1CNoDoors, g_stage1CNoDoors, g_stage1CNoDoors,
                                    g_stage1CNoDoors, g_stage1CNoDoors, g_stage1CNoDoors };

/* clang-format off */
/* 0x800F2DD0 */
MapTileTextures g_stage1CMapTileTextures = {
    {
        { 0x40, 0x20, 0x5F, 0x20 }, { 0x60, 0x20, 0x7F, 0x20 }, { 0x80, 0x20, 0x9F, 0x20 }, { 0xA0, 0x20, 0xBF, 0x20 },
        { 0xC0, 0x20, 0xDF, 0x20 }, { 0xE0, 0x20, 0xFF, 0x20 }, { 0xE0, 0x40, 0xFF, 0x40 }, { 0xE0, 0x60, 0xFF, 0x60 },
        { 0x00, 0x80, 0x1F, 0x80 }, { 0x20, 0x80, 0x3F, 0x80 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x40, 0x7F, 0x40 },
        { 0xC0, 0x80, 0xDF, 0x80 }, { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 },
        { 0x40, 0xA0, 0x5F, 0xA0 }, { 0xA0, 0xA0, 0xBF, 0xA0 }, { 0x40, 0x80, 0x5F, 0x80 }, { 0x60, 0x80, 0x7F, 0x80 },
        { 0xC0, 0x80, 0xDF, 0x80 }, { 0xE0, 0x80, 0xFF, 0x80 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
        { 0x60, 0xE0, 0x7F, 0xE0 }, { 0xC0, 0xA0, 0xDF, 0xA0 }, { 0x80, 0xC0, 0x9F, 0xC0 }, { 0x40, 0xE0, 0x5F, 0xE0 },
        { 0x60, 0xE0, 0x7F, 0xE0 }, { 0x20, 0xE0, 0x3F, 0xE0 }, { 0x80, 0xE0, 0x9F, 0xE0 }, { 0x00, 0xE0, 0x1F, 0xE0 }
    },
    {
        { 0x00, 0x09, 0x08, 0x09 }, { 0x09, 0x09, 0x89, 0x89 }, { 0x06, 0x07, 0x01, 0x02 }, { 0x04, 0x05, 0x03, 0x09 },
        { 0xC7, 0x47, 0x07, 0x04 }, { 0x87, 0x86, 0xC7, 0x07 }, { 0x10, 0x11, 0x18, 0x19 }, { 0x10, 0x11, 0x1A, 0x1B },
        { 0x10, 0x14, 0x1A, 0x1C }, { 0x10, 0x15, 0x1D, 0x09 }, { 0x16, 0x11, 0x09, 0x1E }, { 0x12, 0xDE, 0x1D, 0x09 },
        { 0x26, 0x27, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x26, 0x26, 0x26 }, { 0x26, 0x66, 0x26, 0x26 },
        { 0x28, 0x28, 0x28, 0x29 }, { 0x68, 0x28, 0x2B, 0x2C }, { 0x82, 0x81, 0x01, 0x02 }, { 0x82, 0xC5, 0x01, 0x05 },
        { 0x22, 0x22, 0x22, 0x23 }, { 0x22, 0x24, 0x22, 0x23 }, { 0x10, 0x11, 0x33, 0x33 }, { 0x34, 0x34, 0x35, 0x35 },
        { 0x10, 0x11, 0x18, 0x30 }, { 0x35, 0x36, 0x3D, 0x3E }, { 0x34, 0x34, 0x34, 0x34 }, { 0x29, 0x2A, 0x2C, 0x2D },
        { 0x34, 0x32, 0x6D, 0x34 }, { 0x31, 0x34, 0xAD, 0x34 }, { 0x2B, 0x11, 0x32, 0x33 }, { 0x10, 0x28, 0x30, 0x31 }
    }
};
/* clang-format on */

void UpdateSulphurBottomVent(Model *self);
void UpdateSeraRoomChair(Model *self);

/* 0x800F28BC */
ModelFunc g_stage1CSulphurBottomVentSubtypes[] = {
    UpdateSulphurBottomVent,
};

/* 0x800F28C0 */
ModelFunc g_stage1CSeraRoomChairSubtypes[] = {
    UpdateSeraRoomChair,
};

void UpdateGrowingPulseGlow(Unit *self);
void StartGrowingPulseGlow(Unit *self);
void StartFadingScreenOverlay(Unit *self);
void DespawnUnit(Unit *unit);

/* 0x800F48F0 */
UnitFunc g_cutsceneLightEffectGrowingPulseGlowStates[] = {
    StartGrowingPulseGlow,
    UpdateGrowingPulseGlow,
    DespawnUnit,
};

void DrawFadingScreenOverlay(Unit *self);

/* 0x800F4914 */
UnitFunc g_cutsceneLightEffectFadingScreenOverlayStates[] = {
    StartFadingScreenOverlay,
    DrawFadingScreenOverlay,
    DespawnUnit,
};

extern UnitFunc g_cutsceneLightEffectLensFlareStates[];
extern UnitFunc g_cutsceneLightEffectTravelingPulseGlowStates[];
extern UnitFunc g_cutsceneLightEffectSparkingGlowStates[];
extern UnitFunc g_cutsceneLightEffectSpinningStarFlashStates[];
extern UnitFunc g_cutsceneLightEffectAnimatedQuadStates[];

/* 0x800F492C */
UnitFunc *g_cutsceneLightEffectStates[] = {
    g_cutsceneLightEffectLensFlareStates,         g_cutsceneLightEffectTravelingPulseGlowStates,
    g_cutsceneLightEffectGrowingPulseGlowStates,  g_cutsceneLightEffectSparkingGlowStates,
    g_cutsceneLightEffectSpinningStarFlashStates, g_cutsceneLightEffectFadingScreenOverlayStates,
    g_cutsceneLightEffectAnimatedQuadStates,
};

/* 0x800F29FC */
SceneObjectFunc g_stage1CObjectTypes[1] = { 0 };

/* 0x800F2A70 */
BackgroundLayerSettings **g_stage1CBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F2D2C */
GroupSpawn *g_stage1CSpawnGroups[] = {
    0,
    0,
};

/* 0x800F2D84 */
EventSceneStepFunc g_stage1CEmptyEventScenes[1] = { 0 };

/* 0x800F2D88 */
AreaCamera g_stage1CAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F2ED0 */
uint32_t g_stage1CAreaFogLevels[6][32] = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
};

/* 0x800F31D0 */
MapRenderSettings g_stage1CAreaDrawSettings[6] = {
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      14,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      10,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      0,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      9,
      66,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      66,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
    { { 0x40, 0x40, 0x40 },
      0,
      13107,
      8,
      66,
      { 3584, 1792, 896 },
      1,
      { 3584, 1792, 896 },
      0,
      1,
      0,
      0,
      2560,
      2816,
      5632,
      384 },
};

#if MML2_REGION_JP
/* 0x800F32A8 */
MainDiscSegment g_stage1CStageVoiceClipList[30] = {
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
/* 0x800F32A8 */
MainDiscSegment g_stage1CStageVoiceClipList[30] = {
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

/* 0x800F3398 */
MainDiscSegment g_stage1CEmptyVoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};

/* 0x800F4C50 */
EntitySpawn g_stage1CEventPart0WeatherParticles[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, 0x0C, 0x02, 0, 0, 0, { 6, 12, 24, 4 }, 0, 0, 0, 0 },
};

/* 0x800F4C64 */
EntitySpawn g_stage1CEventPart0Cue2SulphurBottomShip[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 3772, -3988, 5808, 2356 },
};

/* 0x800F4C78 */
EntitySpawn g_stage1CEventPart0CutsceneLightEffect[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_UNIT, 0x0C, 0x19, 0, 0, 0, { 254, 1, 236, 2 }, 0, 0, 0, 0 },
};

/* 0x800F4C8C */
EntitySpawn g_stage1CEventPart0Cue3SulphurBottomShip[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x27, 0, 0, 0, { 0, 0, 0, 0 }, 0, -2183, 325, 0 },
};

/* 0x800F4CA0 */
EntitySpawn g_stage1CEventPart1Barrell[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x08, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, -44, -248, 1624, 0 },
};

/* 0x800F4CB4 */
EntitySpawn g_stage1CEventPart1Bluecher[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x16, 0, 0, 0, { 0, 0, 0, 0 }, 60, -248, 1640, 0 },
};

/* 0x800F4CC8 */
EntitySpawn g_stage1CEventPart2Klaymoor[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x08, 0x3C, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 2048 },
};

/* 0x800F4CDC */
EntitySpawn g_stage1CEventPart2Glyde[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x1E, 0, 0, 0, { 0, 0, 0, 0 }, 72, 0, 56, 2560 },
};

/* 0x800F4CF0 */
EntitySpawn g_stage1CEventPart2Cue0Tron[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x08, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, -8, 19, 168, 1987 },
};

/* 0x800F4D04 */
EntitySpawn g_stage1CEventPart2Cue0Teisel[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x21, 0, 0, 0, { 0, 0, 0, 0 }, 48, 16, 128, 2168 },
};

/* 0x800F4D18 */
EntitySpawn g_stage1CEventPart2Cue1Tron[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x28, 0, 0, 0, { 0, 0, 0, 0 }, 11, 0, 172, 1787 },
};

/* 0x800F4D2C */
EntitySpawn g_stage1CEventPart2Cue1Teisel[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x21, 0, 0, 0, { 0, 0, 0, 0 }, -48, 0, 136, 2048 },
};

/* 0x800F4D40 */
EntitySpawn g_stage1CEventPart2WeatherParticles[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_MODEL, 0x0C, 0x02, 0, 1, 0, { 6, 4, 3, 8 }, 0, 0, 0, 0 },
};

/* 0x800F4D54 */
EntitySpawn g_stage1CEventPart2AfterForbiddenIslandProps[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_MODEL, 0x08, 0x01, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1616, 4608, 0 },
};

/* clang-format off */
/* 0x800F4D68 */
EntitySpawn g_stage1CEventPart2Cue2PaletteFade = { ENTITY_ACTIVE, 8, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 };
/* clang-format on */

/* 0x800F4D90 */
EntitySpawn g_stage1CEventPart3AfterForbiddenIslandProps[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x08, 0x01, 0, 1, 0, { 0, 0, 0, 0 }, 512, -1104, 4608, 0 },
};

/* clang-format off */
/* 0x800F4DA4 */
EntitySpawn g_stage1CEventPart3PaletteFade = { ENTITY_ACTIVE, 2, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 };
/* clang-format on */

/* 0x800F4DF4 */
EntitySpawn g_stage1CEventPart4Cue2Sera[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x5D, 0, 0, 0, { 0, 0, 0, 0 }, 512, -536, 4976, 2048 },
};

/* 0x800F4E08 */
EntitySpawn g_stage1CEventPart4GeetzHumanForm[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x5A, 0, 0, 0, { 0, 0, 0, 0 }, 512, -536, 4896, 2048 },
};

/* 0x800F4E1C */
EntitySpawn g_stage1CEventPart4Cue3Sera[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x5D, 0, 0, 0, { 0, 0, 0, 0 }, 512, -800, 4976, 2048 },
};

/* 0x800F4E30 */
EntitySpawn g_stage1CEventPart4Cue4Sera[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_ACTOR, 0x08, 0x5D, 0, 0, 0, { 0, 0, 0, 0 }, 512, -704, 4976, 2048 },
};

/* 0x800F4E44 */
EntitySpawn g_stage1CEventPart4Cue7Sera[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x08, 0x5D, 0, 0, 0, { 0, 0, 0, 0 }, 512, -914, 4976, 2048 },
};

/* 0x800F4E58 */
EntitySpawn g_stage1CEventPart5WeatherParticles[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0C, 0x02, 0, 1, 0, { 6, 4, 3, 8 }, 0, 0, 0, 0 },
};

/* 0x800F4E6C */
EntitySpawn g_stage1CEventPart5Cue0Yuna[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 1984, -2202, 3208, 2048 },
};

/* 0x800F4E80 */
EntitySpawn g_stage1CEventPart5Cue0GatzHumanForm[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x08, 0x59, 0, 0, 0, { 0, 0, 0, 0 }, 1600, -2202, 3208, 1024 },
};

/* 0x800F4E94 */
EntitySpawn g_stage1CEventPart5Cue0YunaBody[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, 1648, -2269, 3232, 3072 },
};

/* 0x800F4EA8 */
EntitySpawn g_stage1CEventPart5Gatz[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x3F, 0, 0, 0, { 0, 0, 0, 0 }, 726, -1793, 2915, 2048 },
};

/* 0x800F4EBC */
EntitySpawn g_stage1CEventPart5Cue1Yuna[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 1552, -2367, 2952, 2048 },
};

/* 0x800F4ED0 */
EntitySpawn g_stage1CEventPart5Cue1GatzHumanForm[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_ACTOR, 0x08, 0x59, 0, 0, 0, { 0, 0, 0, 0 }, 1328, -2368, 2816, 2336 },
};

/* 0x800F4EE4 */
EntitySpawn g_stage1CEventPart5Cue1YunaBody[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x08, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, 1328, -2368, 2816, 2336 },
};

/* 0x800F4EF8 */
EntitySpawn g_stage1CEventPart5Cue2Yuna[1] = {
    { ENTITY_ACTIVE, 8, SPAWN_ACTOR, 0x08, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 1600, -2202, 3208, 1024 },
};

/* 0x800F4F0C */
EntitySpawn g_stage1CEventPart5Cue2GatzHumanForm[1] = {
    { ENTITY_ACTIVE, 9, SPAWN_ACTOR, 0x08, 0x59, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -2269, 3232, 1024 },
};

/* 0x800F4F20 */
EntitySpawn g_stage1CEventPart5Cue2YunaBody[1] = {
    { ENTITY_ACTIVE, 10, SPAWN_ACTOR, 0x08, 0x68, 0, 0, 0, { 0, 0, 0, 0 }, 1536, -2269, 3232, 1024 },
};

/* 0x800F4F34 */
EntitySpawn g_stage1CEventPart5Cue3Yuna[1] = {
    { ENTITY_ACTIVE, 11, SPAWN_ACTOR, 0x08, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, 726, -1793, 2915, 2048 },
};

/* 0x800F4F48 */
EntitySpawn g_stage1CEventPart6WeatherParticles[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, 0x0C, 0x02, 0, 1, 0, { 6, 4, 3, 8 }, 0, 0, 0, 0 },
};

/* 0x800F4F5C */
EntitySpawn g_stage1CEventPart6Cue0Sera[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x5D, 0, 1, 0, { 0, 0, 0, 0 }, 512, -704, 5000, 2048 },
};

/* 0x800F4F70 */
EntitySpawn g_stage1CEventPart6Cue0GeetzHumanForm[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x08, 0x5A, 0, 1, 0, { 0, 0, 0, 0 }, 440, -466, 4784, 2144 },
};

/* 0x800F4F84 */
EntitySpawn g_stage1CEventPart6Cue1Sera[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x5D, 0, 1, 0, { 0, 0, 0, 0 }, 512, -704, 5000, 2048 },
};

/* 0x800F4F98 */
EntitySpawn g_stage1CEventPart6Cue1GeetzHumanForm[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x5A, 0, 1, 0, { 0, 0, 0, 0 }, 496, -437, 4944, 2048 },
};

/* 0x800F4FAC */
EntitySpawn g_stage1CEventPart6Cue1SulphurBottomShip[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x27, 0, 1, 0, { 0, 0, 0, 0 }, 8736, -9718, 14594, 1064 },
};

/* 0x800F4FC0 */
EntitySpawn g_stage1CEventPart6Cue3SulphurBottomShip = { ENTITY_ACTIVE,  6, SPAWN_ACTOR, 0x08, 0x27, 0, 1, 0,
                                                         { 0, 0, 0, 0 }, 0, 0,           0,    0 };

/* 0x800F5010 */
EntitySpawn g_stage1CEventPart7SeraOnSulphurBottom[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x6B, 0, 0, 0, { 0, 0, 0, 0 }, -552, 0, -56, 1024 },
};

/* 0x800F5024 */
EntitySpawn g_stage1CEventPart7SeraRoomChair[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_MODEL, 0x08, 0x4D, 0, 0, 0, { 0, 0, 0, 0 }, -579, 0, -56, 3072 },
};

/* 0x800F5038 */
EntitySpawn g_stage1CEventPart7GeetzHumanForm[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x5A, 0, 2, 0, { 0, 0, 0, 0 }, -560, 16, 16, 3168 },
};

/* 0x800F504C */
EntitySpawn g_stage1CEventPart7Cue2Barrell[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_ACTOR, 0x08, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, -320, 0, -80, 2784 },
};

/* 0x800F5060 */
EntitySpawn g_stage1CEventPart7Cue2Bluecher[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x08, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, -320, 0, 24, 3200 },
};

/* 0x800F5074 */
EntitySpawn g_stage1CEventPart7Cue4Barrell[1] = {
    { ENTITY_ACTIVE, 8, SPAWN_ACTOR, 0x08, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, -320, 0, -80, 1536 },
};

/* 0x800F5088 */
EntitySpawn g_stage1CEventPart7Cue4Bluecher[1] = {
    { ENTITY_ACTIVE, 9, SPAWN_ACTOR, 0x08, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, -320, -16, 24, 792 },
};

/* 0x800F509C */
EntitySpawn g_stage1CEventPart7Cue6Barrell[1] = {
    { ENTITY_ACTIVE, 10, SPAWN_ACTOR, 0x08, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, -320, 0, -64, 2824 },
};

/* 0x800F50B0 */
EntitySpawn g_stage1CEventPart7Cue6Bluecher[1] = {
    { ENTITY_ACTIVE, 11, SPAWN_ACTOR, 0x08, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, -304, -16, 24, 3984 },
};

/* 0x800F50C4 */
EntitySpawn g_stage1CEventPart7Cue7Barrell[1] = {
    { ENTITY_ACTIVE, 12, SPAWN_ACTOR, 0x08, 0x1A, 0, 1, 0, { 0, 0, 0, 0 }, 151, 0, -232, 3072 },
};

/* 0x800F50D8 */
EntitySpawn g_stage1CEventPart7Cue7Bluecher[1] = {
    { ENTITY_ACTIVE, 13, SPAWN_ACTOR, 0x08, 0x16, 0, 1, 0, { 0, 0, 0, 0 }, 16, 0, -136, 3072 },
};

/* 0x800F50EC */
EntitySpawn g_stage1CEventPart7Cue7SulphurBottomSailor1[1] = {
    { ENTITY_ACTIVE, 14, SPAWN_ACTOR, 0x08, 0x1D, 0, 0, 0, { 0, 0, 0, 0 }, 568, 0, 0, 1024 },
};

/* 0x800F5100 */
EntitySpawn g_stage1CEventPart7Cue7SulphurBottomSailor2[1] = {
    { ENTITY_ACTIVE, 15, SPAWN_ACTOR, 0x08, 0x1D, 0, 1, 0, { 0, 0, 0, 0 }, 504, 0, -376, 1024 },
};

/* clang-format off */
/* 0x800F5114 */
EntitySpawn g_stage1CEventPart7CutsceneLightEffect = {
    ENTITY_ACTIVE, 16, SPAWN_UNIT, 0x08, 0x19, 6, 0, 0, { 0, 0, 0, 0 }, 465, -140, -376, 16
};
/* clang-format on */

/* 0x800F5128 */
EntitySpawn g_stage1CEventPart8Cue0Tron[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x08, 0x28, 0, 2, 0, { 0, 0, 0, 0 }, -312, 0, -56, 3072 },
};

/* 0x800F513C */
EntitySpawn g_stage1CEventPart8Cue0Teisel[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x21, 0, 2, 0, { 0, 0, 0, 0 }, -240, 0, 24, 3072 },
};

/* 0x800F5150 */
EntitySpawn g_stage1CEventPart8SulphurBottomVent[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, 0x0C, 0x41, 0, 0, 0, { 0, 0, 0, 0 }, -248, -56, -56, 3072 },
};

/* 0x800F5164 */
EntitySpawn g_stage1CEventPart8Cue0Glyde[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x1E, 0, 1, 0, { 0, 0, 0, 0 }, -240, 0, 160, 3072 },
};

/* 0x800F5178 */
EntitySpawn g_stage1CEventPart8Cue0Klaymoor[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x3C, 0, 1, 0, { 0, 0, 0, 0 }, -344, 0, 184, 3072 },
};

/* 0x800F518C */
EntitySpawn g_stage1CEventPart8Cue1Teisel[1] = {
    { ENTITY_ACTIVE, 5, SPAWN_ACTOR, 0x08, 0x21, 0, 2, 0, { 0, 0, 0, 0 }, -240, 0, 48, 3360 },
};

/* 0x800F51A0 */
EntitySpawn g_stage1CEventPart8Cue1Glyde[1] = {
    { ENTITY_ACTIVE, 6, SPAWN_ACTOR, 0x08, 0x1E, 0, 1, 0, { 0, 0, 0, 0 }, -152, -2, -24, 656 },
};

/* 0x800F51B4 */
EntitySpawn g_stage1CEventPart8Cue1Klaymoor[1] = {
    { ENTITY_ACTIVE, 7, SPAWN_ACTOR, 0x08, 0x3C, 0, 1, 0, { 0, 0, 0, 0 }, -56, 0, -128, 1408 },
};

/* 0x800F51C8 */
EntitySpawn g_stage1CEventPart8Cue2Tron[1] = {
    { ENTITY_ACTIVE, 8, SPAWN_ACTOR, 0x08, 0x28, 0, 2, 0, { 0, 0, 0, 0 }, -270, 0, -56, 3072 },
};

/* 0x800F51DC */
EntitySpawn g_stage1CEventPart8Cue2Teisel[1] = {
    { ENTITY_ACTIVE, 9, SPAWN_ACTOR, 0x08, 0x21, 0, 2, 0, { 0, 0, 0, 0 }, -240, 0, 24, 3072 },
};

/* 0x800F51F0 */
EntitySpawn g_stage1CEventPart8Cue4Glyde[1] = {
    { ENTITY_ACTIVE, 10, SPAWN_ACTOR, 0x08, 0x1E, 0, 1, 0, { 0, 0, 0, 0 }, 292, 0, 56, 3072 },
};

/* 0x800F5204 */
EntitySpawn g_stage1CEventPart8Cue4Klaymoor[1] = {
    { ENTITY_ACTIVE, 11, SPAWN_ACTOR, 0x08, 0x3C, 0, 1, 0, { 0, 0, 0, 0 }, 364, -24, -112, 3072 },
};

/* 0x800F5218 */
EntitySpawn g_stage1CEventPart8Cue4Tron[1] = {
    { ENTITY_ACTIVE, 12, SPAWN_ACTOR, 0x08, 0x28, 0, 2, 0, { 0, 0, 0, 0 }, -248, 0, -56, 3072 },
};

/* 0x800F522C */
EntitySpawn g_stage1CEventPart8Cue4Teisel[1] = {
    { ENTITY_ACTIVE, 13, SPAWN_ACTOR, 0x08, 0x21, 0, 2, 0, { 0, 0, 0, 0 }, -240, 0, 24, 3128 },
};

/* 0x800F5240 */
EntitySpawn g_stage1CEventPart9Barrell[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x08, 0x1A, 0, 2, 0, { 0, 0, 0, 0 }, 40, 0, 72, 512 },
};

/* 0x800F5254 */
EntitySpawn g_stage1CEventPart9Cue0Bluecher[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x08, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 40, 0, -8, 1408 },
};

/* 0x800F5268 */
EntitySpawn g_stage1CEventPart9Cue1Bluecher[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x08, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 40, 0, 0, 1024 },
};

/* 0x800F527C */
EntitySpawn g_stage1CEventPart9SulphurBottomSailor[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_ACTOR, 0x08, 0x1D, 0, 2, 0, { 0, 0, 0, 0 }, 336, -8, -104, 1232 },
};

/* 0x800F5290 */
EntitySpawn g_stage1CEventPart9Cue2Bluecher[1] = {
    { ENTITY_ACTIVE, 4, SPAWN_ACTOR, 0x08, 0x16, 0, 2, 0, { 0, 0, 0, 0 }, 40, 0, -8, 1408 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_stage_1c_data[] = {
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectFadingScreenOverlayStates, sizeof(g_cutsceneLightEffectFadingScreenOverlayStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectGrowingPulseGlowStates, sizeof(g_cutsceneLightEffectGrowingPulseGlowStates)},
    {"DAT/ST1CT.BIN", (void *)&g_cutsceneLightEffectStates, sizeof(g_cutsceneLightEffectStates)},
    {"DAT/ST1CT.BIN", (void *)&g_stage1CEmptyEventScenes, sizeof(g_stage1CEmptyEventScenes)},
    {"DAT/ST1CT.BIN", (void *)&g_stage1CEmptyVoiceClipsHigh, sizeof(g_stage1CEmptyVoiceClipsHigh)},
    {"DAT/ST1CT.BIN", (void *)&g_stage1CStageVoiceClipList, sizeof(g_stage1CStageVoiceClipList)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectFadingScreenOverlayStates, sizeof(g_cutsceneLightEffectFadingScreenOverlayStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectGrowingPulseGlowStates, sizeof(g_cutsceneLightEffectGrowingPulseGlowStates)},
    {"DAT/ST54T.BIN", (void *)&g_cutsceneLightEffectStates, sizeof(g_cutsceneLightEffectStates)},
    {0},
};
