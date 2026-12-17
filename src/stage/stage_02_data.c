#include "background_layer_data.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_pool_updates.h"
#include "entity_spawn.h"
#include "forbidden_island_storm_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "microphone.h"
#include "stage_02.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "storm_lightning_states.h"
#include "scalar_types.h"

#include "player.h"
#include "area_camera.h"
#include "map_render_settings.h"
void UpdateBluecher_OpeningPart1(Actor *self);
void UpdateBarrell_OpeningPart1(Actor *self);
void UpdateSulphurBottomSailor_OpeningPart1(Actor *self);
void UpdateGlyde_OpeningPart1(Actor *self);
void UpdateTeisel_OpeningPart1(Actor *self);
void UpdateTron_OpeningPart1(Actor *self);
void UpdateCamerawoman_Stage02(Actor *self);
void UpdateSulphurBottomShip_OpeningPart1(Actor *self);
void UpdateKlaymoor_OpeningPart1(Actor *self);
void UpdateBarrellPhoto(Model *self);
void UpdateOpeningCrowd_Stage02(Model *self);
void UpdateKtoxAirship_Stage02(Model *self);
void UpdateSnowstormOverlay(Unit *self);
void UpdateWhiteFlash(SmallEntity *self);

/* 0x800F053C */
ActorFunc g_stage02BluecherOpeningPart1Subtypes[] = {
    UpdateBluecher_OpeningPart1,
};

/* 0x800F0540 */
ActorFunc g_stage02BarrellOpeningPart1Subtypes[] = {
    UpdateBarrell_OpeningPart1,
};

/* 0x800F0544 */
ActorFunc g_stage02SulphurBottomSailorOpeningPart1Subtypes[] = {
    UpdateSulphurBottomSailor_OpeningPart1,
};

/* 0x800F0548 */
ActorFunc g_stage02GlydeOpeningPart1Subtypes[] = {
    UpdateGlyde_OpeningPart1,
};

/* 0x800F054C */
ActorFunc g_stage02TeiselOpeningPart1Subtypes[] = {
    UpdateTeisel_OpeningPart1,
};

/* 0x800F0554 */
ActorFunc g_stage02CamerawomanSubtypes[] = {
    UpdateCamerawoman_Stage02,
};

/* 0x800F0558 */
ActorFunc g_stage02SulphurBottomShipOpeningPart1Subtypes[] = {
    UpdateSulphurBottomShip_OpeningPart1,
};

/* 0x800F055C */
ActorFunc g_stage02TronOpeningPart1Subtypes[] = {
    UpdateTron_OpeningPart1,
};

/* 0x800F0560 */
ActorFunc g_stage02KlaymoorOpeningPart1Subtypes[] = {
    UpdateKlaymoor_OpeningPart1,
};

/* 0x800F0658 */
ModelFunc g_stage02ModelType12Subtypes[] = {
    UpdateForbiddenIslandStorm,
};

/* 0x800F065C */
ModelFunc g_stage02ModelType14Subtypes[] = {
    UpdateBarrellPhoto,
};

/* 0x800F0660 */
ModelFunc g_stage02ModelType15Subtypes[] = {
    UpdateStormLightning,
};

/* 0x800F0664 */
ModelFunc g_stage02ModelType16Subtypes[] = {
    UpdateOpeningCrowd_Stage02,
};

/* 0x800F0668 */
ModelFunc g_stage02KtoxAirshipSubtypes[] = {
    UpdateKtoxAirship_Stage02,
};

/* 0x800F066C */
ModelFunc g_stage02ModelType34Subtypes[] = {
    UpdateMicrophone_Stage02,
};

/* 0x800F0748 */
UnitFunc g_stage02UnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateSnowstormOverlay,
};

/* 0x800F0770 */
SmallEntityFunc g_stage02SmallTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateWhiteFlash,
};

extern ModelFunc g_stage02ModelType12Subtypes[];
extern ModelFunc g_stage02ModelType14Subtypes[];
extern ModelFunc g_stage02ModelType15Subtypes[];
extern ModelFunc g_stage02ModelType16Subtypes[];
extern ModelFunc g_stage02KtoxAirshipSubtypes[];
extern ModelFunc g_stage02ModelType34Subtypes[];

/* 0x800F0670 */
ModelFunc *g_stage02ModelTypes[53] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                            /* 0x00..0x11 */
    g_stage02ModelType12Subtypes, /* 0x12 */
    0,                            /* 0x13 */
    g_stage02ModelType14Subtypes, /* 0x14 */
    g_stage02ModelType15Subtypes, /* 0x15 */
    g_stage02ModelType16Subtypes, /* 0x16 */
    0,
    0,
    0,                            /* 0x17..0x19 */
    g_stage02KtoxAirshipSubtypes, /* 0x1A */
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,                           /* 0x1B..0x33 */
    g_stage02ModelType34Subtypes /* 0x34 */
};

/* 0x800F0B50 */
GroupSpawn g_stage02SpawnGroup0[1] = {
    { LIST_END },
};

/* 0x800F0B68 */
GroupSpawn *g_stage02SpawnGroups[1] = { g_stage02SpawnGroup0 };

/* 0x800F0B6C */
SpawnTrigger g_stage02Areas0To2SpawnTriggers[2] = {
    { 0, 0, 0, 0, -1, 1, 5, 4 },
    { LIST_END },
};

/* 0x800F0B7C */
SpawnTrigger *g_stage02SpawnTriggers[3] = { g_stage02Areas0To2SpawnTriggers, g_stage02Areas0To2SpawnTriggers,
                                            g_stage02Areas0To2SpawnTriggers };

/* 0x800F0B88 */
EventSceneStepFunc g_stage02EventScenes[1] = { 0 };

/* 0x800F0D9C */
PaletteFadeKey g_stage02PaletteFade0Keys[2] = {
    { 0xF0, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE0, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DA4 */
PaletteFadeKey g_stage02PaletteFade1Keys[2] = {
    { 0xF1, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE1, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DAC */
PaletteFadeKey g_stage02PaletteFade2Keys[2] = {
    { 0xF2, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE2, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DB4 */
PaletteFadeKey g_stage02PaletteFade3Keys[2] = {
    { 0xF3, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE3, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DBC */
PaletteFadeKey g_stage02PaletteFade4Keys[2] = {
    { 0xF4, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE4, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DC4 */
PaletteFadeKey g_stage02PaletteFade5Keys[2] = {
    { 0xF5, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE5, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* 0x800F0DCC */
PaletteFadeKey g_stage02PaletteFade6Keys[2] = {
    { 0xF6, 0x00, 8, PALETTE_FADE_STOP },
    { 0xE6, 0x00, 1, PALETTE_FADE_JUMP | 0 },
};

/* clang-format off */
/* 0x800F0DD4 */
StagePaletteFade g_stage02PaletteFades[7] = {
    { g_stage02PaletteFade0Keys, 0 },
    { g_stage02PaletteFade1Keys, 0 },
    { g_stage02PaletteFade2Keys, 0 },
    { g_stage02PaletteFade3Keys, 0 },
    { g_stage02PaletteFade4Keys, 0 },
    { g_stage02PaletteFade5Keys, 0 },
    { g_stage02PaletteFade6Keys, 0 },
};
/* clang-format on */

void UpdateReporter_Stage02(Actor *self);

/* 0x800F0550 */
ActorFunc g_stage02ReporterSubtypes[1] = {
    UpdateReporter_Stage02,
};

/* 0x800F0564 */
ActorFunc *g_stage02ActorTypes[61] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage02BluecherOpeningPart1Subtypes,
    0,
    0,
    0,
    g_stage02BarrellOpeningPart1Subtypes,
    0,
    0,
    g_stage02SulphurBottomSailorOpeningPart1Subtypes,
    g_stage02GlydeOpeningPart1Subtypes,
    0,
    0,
    g_stage02TeiselOpeningPart1Subtypes,
    0,
    g_stage02ReporterSubtypes,
    0,
    g_stage02CamerawomanSubtypes,
    0,
    g_stage02SulphurBottomShipOpeningPart1Subtypes,
    g_stage02TronOpeningPart1Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_stage02KlaymoorOpeningPart1Subtypes,
};

/* 0x800F07B8 */
uint32_t g_stage02Areas0And2Sky[97] = {
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880,
    0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0x00B09880, 0xFFFFFFFF
};

/* 0x800F093C */
uint32_t g_stage02Area1Sky[97] = {
    0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860,
    0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860,
    0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860,
    0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860, 0x00A08860,
    0x00A08860, 0x00A68E66, 0x00A68E66, 0x00AC946C, 0x00AC946C, 0x00B29A72, 0x00B29A72, 0x00B8A078, 0x00B8A078,
    0x00C2A880, 0x00C2A880, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088,
    0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088,
    0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088,
    0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088,
    0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088,
    0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0x00C8B088, 0xFFFFFFFF
};

/* 0x800F0AC0 */
uint32_t *g_stage02Backdrops[3] = { g_stage02Areas0And2Sky, g_stage02Area1Sky, g_stage02Areas0And2Sky };

/* 0x800F0ACC */
EntitySpawn g_stage02Area0Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END },
};

/* 0x800F0AF4 */
EntitySpawn g_stage02Area1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END },
};

/* 0x800F0B1C */
EntitySpawn g_stage02Area2Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { LIST_END },
};

/* 0x800F0B44 */
EntitySpawn *g_stage02AreaEntities[3] = {
    g_stage02Area0Entities,
    g_stage02Area1Entities,
    g_stage02Area2Entities,
};

void UpdateStage02Area0(StageEventState *state);

/* 0x800F0F04 */
StageAreaUpdate g_stage02AreaUpdates[] = {
    UpdateStage02Area0,
    DoNothing,
    DoNothing,
};

/* 0x800F0744 */
SceneObjectFunc g_stage02ObjectTypes[1] = { 0 };

/* 0x800F07AC */
BackgroundLayerSettings **g_stage02BackgroundLayers[] = {
    0,
    0,
    0,
};

/* 0x800F0B8C */
AreaCamera g_stage02AreaCameras[3] = {
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800F0BB0 */
MapTileTextures g_stage02MapTileTextures = {
    { { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x800F0CB0 */
uint32_t g_stage02FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800F0D30 */
MapRenderSettings g_stage02AreaDrawSettings[3] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1536, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 2, { 3584, 3584, 896 }, 1, { 3584, 3584, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 0, 2, { 3584, 3584, 896 }, 1, { 3584, 3584, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
};
/* clang-format on */

#if MML2_REGION_JP
/* 0x800F0E0C */
MainDiscSegment g_stage02VoiceClips[30] = {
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
/* 0x800F0E0C */
MainDiscSegment g_stage02VoiceClips[30] = {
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

/* 0x800F0EFC */
MainDiscSegment g_stage02VoiceClipsHigh[1] = {
    { 0, 0, 0, { { 0, 0, 0 } } },
};
