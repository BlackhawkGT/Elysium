#include "background_layer_data.h"
#include "area_camera.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "state_tables.h"
#include "stage_tables.h"
#include "scalar_types.h"
#include "handler_tables.h"
#include "stage_palette_fades.h"

#include "callback_adapters.h"
#include "game_globals.h"
#include "game_functions.h"
#include "entity.h"
#include "area_signal.h"
#include "entity_spawn.h"
#include "player.h"
#include "effect_functions.h"
#include "treasure_chest_contents.h"
#include "map_render_settings.h"
#include "scene_script.h"
#include "main_disc.h"
#include "saul_kada_ruins_map.h"
void UpdateHoverGustaff_SaulKadaRuinsB_Variant1(Actor *self);
void UpdateHoverGustaff_SaulKadaRuinsB_Variant2(Actor *self);
void UpdateBalKacche_SaulKada(Actor *self);
void UpdateBalKacche_Patroller(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRisingSmokePuffs(Model *self);
void UpdateStalactite(Model *self);
void UpdateMothSporeCloud(Model *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateShoebafunSparkle(Unit *self);
void UpdateSaulKadaRuinsBFlame(Unit *state);
void UpdateSaulKadaRuinsBGroupTrigger(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self);
void UpdateDrillBonBattleSetup(SmallEntity *self);
void AnimateSaulKadaRuinsBTexture(SmallEntity *animator);

/* 0x800FED18 */
ActorFunc g_saulKadaRuinsBHoverGustaffSubtypes[] = {
    0,
    UpdateHoverGustaff_SaulKadaRuinsB_Variant1,
    UpdateHoverGustaff_SaulKadaRuinsB_Variant2,
};

/* 0x800FED34 */
ActorFunc g_saulKadaRuinsBBalKaccheSubtypes[] = {
    UpdateBalKacche_SaulKada,
    UpdateBalKacche_Patroller,
};

/* 0x800FEEDC */
ModelFunc g_saulKadaRuinsBRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x800FEEE4 */
ModelFunc g_saulKadaRuinsBModelType2ESubtypes[] = {
    UpdateRisingSmokePuffs,
};

/* 0x800FEEEC */
ModelFunc g_saulKadaRuinsBStalactiteSubtypes[] = {
    UpdateStalactite,
};

/* 0x800FEEF0 */
ModelFunc g_saulKadaRuinsBModelType4CSubtypes[] = {
    UpdateMothSporeCloud,
};

/* 0x800FF0CC */
SmallEntityFunc g_saulKadaRuinsBSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSaulKadaRuinsBGroupTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateLockedDoorPaletteFades,
    UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB,
    UpdateDrillBonBattleSetup,
    0,
    0,
    AnimateSaulKadaRuinsBTexture,
    UpdateMessageTrigger,
};

/* 0x800FF068 */
UnitFunc g_saulKadaRuinsBUnitTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateEnergyBallBurst,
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
    UpdateShoebafunSparkle,
    0,
    0,
    0,
    UpdateSaulKadaRuinsBFlame,
};

extern ActorFunc g_saulKadaRuinsBTreasureChestSubtypes[];
extern ActorFunc g_saulKadaRuinsBNakelSubtypes[];
extern ActorFunc g_saulKadaRuinsBDrillBonSubtypes[];
extern ActorFunc g_saulKadaRuinsBSharukurusuSubtypes[];
extern ActorFunc g_saulKadaRuinsAShoebafunSubtypes[];
extern ActorFunc g_saulKadaRuinsAKoniSubtypes[];
extern ModelFunc g_saulKadaRuinsBModelType27Subtypes[];
extern ModelFunc g_saulKadaRuinsBModelType32Subtypes[];
extern GroupSpawn g_saulKadaRuinsBSpawnGroup0[];
extern GroupSpawn g_saulKadaRuinsBSpawnGroup1[];
extern GroupSpawn g_saulKadaRuinsBSpawnGroup2[];
extern GroupSpawn g_saulKadaRuinsBSpawnGroup3[];
extern GroupSpawn g_saulKadaRuinsBSpawnGroup4[];

/* 0x800FF71C */
SpawnTrigger g_saulKadaRuinsBNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FED3C */
ActorFunc *g_saulKadaRuinsBActorTypes[104] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBTreasureChestSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBNakelSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBDrillBonSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBHoverGustaffSubtypes,
    0,
    g_saulKadaRuinsBSharukurusuSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsAShoebafunSubtypes,
    0,
    0,
    g_saulKadaRuinsAKoniSubtypes,
    0,
    0,
    g_saulKadaRuinsBBalKaccheSubtypes,
};

/* 0x800FEEF4 */
ModelFunc *g_saulKadaRuinsBModelTypes[77] = {
    0,
    0,
    0,
    g_saulKadaRuinsBRisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBModelType27Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBModelType2ESubtypes,
    0,
    0,
    0,
    g_saulKadaRuinsBModelType32Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBStalactiteSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsBModelType4CSubtypes,
};

/* 0x800FF708 */
GroupSpawn *g_saulKadaRuinsBSpawnGroups[5] = {
    g_saulKadaRuinsBSpawnGroup0, g_saulKadaRuinsBSpawnGroup1, g_saulKadaRuinsBSpawnGroup2,
    g_saulKadaRuinsBSpawnGroup3, g_saulKadaRuinsBSpawnGroup4,
};

/* 0x800FF724 */
SpawnTrigger *g_saulKadaRuinsBSpawnTriggers[9] = {
    g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers,
    g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers,
    g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers, g_saulKadaRuinsBNoSpawnTriggers,
};

void UpdateFlameTrail(Model *self);

/* 0x800FEEE8 */
ModelFunc g_saulKadaRuinsBModelType32Subtypes[] = {
    UpdateFlameTrail,
};

extern PaletteFadeKey g_saulKadaRuinsBPaletteFade14Keys[];
extern PaletteFadeKey g_saulKadaRuinsBPaletteFade15Keys[];
extern PaletteFadeKey g_saulKadaRuinsBPaletteFade16Keys[];
extern PaletteFadeKey g_saulKadaRuinsBPaletteFade17Keys[];
extern PaletteFadeKey g_saulKadaRuinsBPaletteFade18Keys[];

/* 0x800FFDB0 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade0Keys[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0x88, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDB8 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade1Keys[2] = {
    { 0xA8, 0x02, 30, 0 },
    { 0xB8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDC0 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade2Keys[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDC8 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade3Keys[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDD0 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade4Keys[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDD8 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade5Keys[2] = {
    { 0xC8, 0x02, 30, 0 },
    { 0xD8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDE0 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade6Keys[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDE8 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade7Keys[2] = {
    { 0xA0, 0x00, 15, 0 },
    { 0xA1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDF0 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade8Keys[2] = {
    { 0xB4, 0x00, 15, 0 },
    { 0xB5, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFDF8 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade9Keys[2] = {
    { 0xB0, 0x00, 15, 0 },
    { 0xB1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE00 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade10Keys[2] = {
    { 0xD4, 0x00, 15, 0 },
    { 0xE4, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE08 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade11Keys[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC0, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE10 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade12Keys[2] = {
    { 0xA2, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE18 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade13Keys[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xE0, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE58 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade19Keys[2] = {
    { 0xE8, 0x02, 30, 0 },
    { 0xF8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FFE60 */
StagePaletteFade g_saulKadaRuinsBPaletteFades[20] = {
    { g_saulKadaRuinsBPaletteFade0Keys, 0 },  { g_saulKadaRuinsBPaletteFade1Keys, 0 },
    { g_saulKadaRuinsBPaletteFade2Keys, 0 },  { g_saulKadaRuinsBPaletteFade3Keys, 0 },
    { g_saulKadaRuinsBPaletteFade4Keys, 0 },  { g_saulKadaRuinsBPaletteFade5Keys, 0 },
    { g_saulKadaRuinsBPaletteFade6Keys, 0 },  { g_saulKadaRuinsBPaletteFade7Keys, 0 },
    { g_saulKadaRuinsBPaletteFade8Keys, 0 },  { g_saulKadaRuinsBPaletteFade9Keys, 0 },
    { g_saulKadaRuinsBPaletteFade10Keys, 0 }, { g_saulKadaRuinsBPaletteFade11Keys, 0 },
    { g_saulKadaRuinsBPaletteFade12Keys, 0 }, { g_saulKadaRuinsBPaletteFade13Keys, 0 },
    { g_saulKadaRuinsBPaletteFade14Keys, 0 }, { g_saulKadaRuinsBPaletteFade15Keys, 0 },
    { g_saulKadaRuinsBPaletteFade16Keys, 0 }, { g_saulKadaRuinsBPaletteFade17Keys, 0 },
    { g_saulKadaRuinsBPaletteFade18Keys, 0 }, { g_saulKadaRuinsBPaletteFade19Keys, 0 },
};

void UpdateEnergyBallShot(SceneObject *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateWojigaironShot(SceneObject *self);

/* 0x800FF028 */
SceneObjectFunc g_saulKadaRuinsBObjectTypes[] = {
    UpdateEnergyBallShot, 0, 0, 0, 0, UpdateFlameSpray, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateWojigaironShot,
};

/* clang-format off */
/* 0x800FF184 */
EntitySpawn g_saulKadaRuinsBArea0Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     512, -1, -6400, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x16, 0, 0, 0, { 0, 0, 0, 0 },       0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,     0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 },      0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF1E8 */
EntitySpawn g_saulKadaRuinsBArea1StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF224 */
EntitySpawn g_saulKadaRuinsBArea2Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2048, -1, 512, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,   0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,   0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,   0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF288 */
EntitySpawn g_saulKadaRuinsBArea3Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   -2048, -385, -512, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 },       0,    0,    0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x16, 0, 3, 0, { 1, 0, 0, 0 },       0,    0,    0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 9, 0, 0, 0 },       0,    0,    0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,     0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0,    0,    0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF300 */
EntitySpawn g_saulKadaRuinsBArea4StartEntities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1, -1024, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x00, 0x15, 0, 12, 0, { 0, 0, 0, 0 }, -768, 16,  1792, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x00, 0x15, 0, 13, 0, { 0, 0, 0, 0 },  768, 16,  1792, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0,  0, 0, { 7, 0, 0, 0 },    0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0,  0, 0, { 8, 0, 0, 0 },    0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF378 */
EntitySpawn g_saulKadaRuinsBArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -1, 1536, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },    0,  0,    0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF3B4 */
EntitySpawn g_saulKadaRuinsBArea6Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },       0, -1, 1536, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 },       0,  0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,     0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0,  0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x16, 0, 2, 0, { 1, 0, 0, 0 },       0,  0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 10, 0, 0, 0 },      0,  0,    0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF42C */
EntitySpawn g_saulKadaRuinsBArea7StartEntities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0, 0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF468 */
EntitySpawn g_saulKadaRuinsBArea8Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -1, 2560, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,    0, 0 },
    { LIST_END },
};
/* clang-format on */

/* 0x800FF4A4 */
EntitySpawn *g_saulKadaRuinsBAreaEntities[9] = { g_saulKadaRuinsBArea0Entities,      g_saulKadaRuinsBArea1StartEntities,
                                                 g_saulKadaRuinsBArea2Entities,      g_saulKadaRuinsBArea3Entities,
                                                 g_saulKadaRuinsBArea4StartEntities, g_saulKadaRuinsBArea5Entities,
                                                 g_saulKadaRuinsBArea6Entities,      g_saulKadaRuinsBArea7StartEntities,
                                                 g_saulKadaRuinsBArea8Entities };

/* clang-format off */
/* 0x800FF748 */
AreaDoor g_saulKadaRuinsBArea0Doors[3] = {
    { 0x06, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 1, { -4608, -64, -3048, 0 }, { 0, 0, 488, 0 } },
    { 0x06, 2, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x33, 0, { 512, -64, -7144, 0 },   { 0, 0, 4072, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FF790 */
AreaDoor g_saulKadaRuinsBArea1Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 0, { 0, 0, 488, 2048 }, { -4608, -64, -3048, 2048 } },
    { LIST_END },
};

/* clang-format off */
/* 0x800FF7C0 */
AreaDoor g_saulKadaRuinsBArea2Doors[4] = {
    { 0x04, 0, 0x00, 0, MESSAGE_SAUL_KADA_RUINS_B_SECURITY_B_AND_C_LOCK, 0x27, 8, { 0, 0, 24, 0 },      { -1024, 0, 3048, 0 } },
    { 0x00, 0, 0x00, 0,  MESSAGE_DOOR_LOCKED, 0x27, 3, { 2536, 0, 512, 3072 },  { -2536, -384, -512, 3072 } },
    { 0x00, 0, 0x00, 0,  MESSAGE_DOOR_LOCKED, 0x33, 0, { -2536, 0, 512, 1024 }, { 4584, 0, -2560, 1024 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FF820 */
AreaDoor g_saulKadaRuinsBArea3Doors[4] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 2, { -2536, -384, -512, 1024 }, { 2536, 0, 512, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 4, { -4, -192, 2024, 2048 },    { 0, 0, -1512, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 5, { 2536, -384, 512, 3072 },   { -1000, 0, 1536, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FF880 */
AreaDoor g_saulKadaRuinsBArea4Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 3, { 0, 0, -1512, 0 }, { -4, -192, 2024, 0 } },
    { LIST_END },
};

/* 0x800FF8B0 */
AreaDoor g_saulKadaRuinsBArea5Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 3, { -1000, 0, 1536, 1024 }, { 2536, -384, 512, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 6, { 1536, 0, -1000, 0 }, { 0, 0, 2024, 0 } },
    { LIST_END },
};

/* clang-format off */
/* 0x800FF8F8 */
AreaDoor g_saulKadaRuinsBArea6Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 5, { 0, 0, 2024, 2048 },  { 1536, 0, -1000, 2048 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 7, { 0, 0, -2024, 0 }, { 0, 0, 488, 0 } },
    { LIST_END },
};
/* clang-format on */

/* 0x800FF940 */
AreaDoor g_saulKadaRuinsBArea7Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 6, { 0, 0, 488, 2048 }, { 0, 0, -2024, 2048 } },
    { LIST_END },
};

/* 0x800FF970 */
AreaDoor g_saulKadaRuinsBArea8Doors[2] = {
    { 0x09, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x27, 2, { -1024, 0, 3048, 2048 }, { 0, 0, 24, 2048 } },
    { LIST_END },
};

/* 0x800FF9A0 */
AreaDoor *g_saulKadaRuinsBAreaDoors[9] = { g_saulKadaRuinsBArea0Doors, g_saulKadaRuinsBArea1Doors,
                                           g_saulKadaRuinsBArea2Doors, g_saulKadaRuinsBArea3Doors,
                                           g_saulKadaRuinsBArea4Doors, g_saulKadaRuinsBArea5Doors,
                                           g_saulKadaRuinsBArea6Doors, g_saulKadaRuinsBArea7Doors,
                                           g_saulKadaRuinsBArea8Doors };

extern StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory0To12[];
extern StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory13[];
extern StageAreaUpdate g_saulKadaRuinsBAreaUpdatesStory14To20[];

/* 0x8010022C */
StageAreaUpdate *g_saulKadaRuinsBStageAreaUpdates[] = {
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory0To12,
    g_saulKadaRuinsBAreaUpdatesStory0To12,  g_saulKadaRuinsBAreaUpdatesStory13,
    g_saulKadaRuinsBAreaUpdatesStory14To20, g_saulKadaRuinsBAreaUpdatesStory14To20,
    g_saulKadaRuinsBAreaUpdatesStory14To20, g_saulKadaRuinsBAreaUpdatesStory14To20,
    g_saulKadaRuinsBAreaUpdatesStory14To20, g_saulKadaRuinsBAreaUpdatesStory14To20,
    g_saulKadaRuinsBAreaUpdatesStory14To20,
};

extern const TreasureChestContents g_treasureChestContents0[];

/* 0x801006AC */
extern const TreasureChestContents *g_treasureChestContents[1];

void RisingSmokePuffs_Init(Model *self);
void RisingSmokePuffs_RiseAndDraw(Model *self);

/* 0x80100E5C */
extern ModelFunc g_risingSmokePuffsStates[3];

/* 0x80100E68 */
/* The start timers, heights and frame counts of the rising puffs (g_risingPuffStartTimers and the two tables after
   it), then eight halfwords. The smoke puffs start from fixed values and read none of this. */
extern uint32_t g_unusedRisingSmokePuffData[7];

extern uint8_t g_saulKadaRuinsBNoLavaSmokeMapPieces[];
extern uint8_t g_lavaSmokeMapPieces1Copy[];
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces2[];
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces3[];

/* 0x80101004 */
uint8_t *g_saulKadaRuinsBLavaSmokeMapPieceLists[4] = {
    g_saulKadaRuinsBNoLavaSmokeMapPieces,
    g_lavaSmokeMapPieces1Copy,
    g_saulKadaRuinsBLavaSmokeMapPieces2,
    g_saulKadaRuinsBLavaSmokeMapPieces3,
};

extern MapItemMarker g_saulKadaRuinsNoMapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[];

/* 0x80101C64 */
extern MapItemMarker *g_saulKadaRuinsMapMarkers[];

/* 0x800FF13C */
BackgroundLayerSettings **g_saulKadaRuinsBBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF160 */
uint32_t *g_saulKadaRuinsBBackdrops[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x800FF4C8 */
GroupSpawn g_saulKadaRuinsBSpawnGroup0[2] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 1280, 0, 512, 1024, 40 },
    { LIST_END },
};

/* 0x800FF4F8 */
GroupSpawn g_saulKadaRuinsBSpawnGroup1[5] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, 512, 1024, 43 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, -1536, 1024, 44 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, -1536, 1024, 45 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, 512, 1024, 46 },
    { LIST_END },
};

/* 0x800FF570 */
GroupSpawn g_saulKadaRuinsBSpawnGroup2[7] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, 512, 3072, 47 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, -1536, 3072, 48 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, -1536, 3072, 49 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, 512, 3072, 50 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 251, 0, 251 }, -1280, 16, -512, 0, 51 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 253, 0, 249 }, -768, 16, -2560, 2048, 52 },
    { LIST_END },
};

/* 0x800FF618 */
GroupSpawn g_saulKadaRuinsBSpawnGroup3[7] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 6, 0, 6 }, 2048, 16, 768, 1024, 53 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 252, 0, 6 }, -2048, 16, 1600, 3072, 54 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 249, 0, 255 }, -2048, 16, 512, 3072, 55 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 249, 0, 250 }, -1024, 16, -1408, 3072, 56 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 7, 0, 1 }, 2304, 16, -512, 1280, 57 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 4, 0, 250 }, 2048, 16, -1792, 1024, 58 },
    { LIST_END },
};

/* 0x800FF6C0 */
GroupSpawn g_saulKadaRuinsBSpawnGroup4[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 0, 0, { 0, 0, 0, 0 }, -256, -640, 1536, 0, 59 },
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 0, 0, { 0, 0, 0, 0 }, 256, -640, 1536, 0, 60 },
    { LIST_END },
};

/* 0x800FFA00 */
AreaCamera g_saulKadaRuinsBAreaCameras[9] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FFA6C */
MapTileTextures g_saulKadaRuinsBMapTileTextures = {
    { { 64, 0, 95, 0 },     { 64, 32, 95, 32 },  { 64, 64, 95, 64 },    { 224, 32, 255, 32 },  { 160, 64, 191, 64 },
      { 224, 0, 255, 0 },   { 0, 224, 31, 224 }, { 64, 192, 95, 192 },  { 64, 224, 95, 224 },  { 64, 160, 95, 160 },
      { 64, 128, 95, 128 }, { 64, 96, 95, 96 },  { 96, 160, 127, 160 }, { 96, 128, 127, 128 }, { 128, 128, 159, 128 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 },     { 0, 0, 31, 0 },       { 0, 0, 31, 0 },       { 0, 0, 31, 0 },
      { 0, 0, 31, 0 },      { 0, 0, 31, 0 } },
    { { 0, 1, 8, 9 },      { 16, 17, 24, 25 }, { 32, 33, 40, 41 }, { 3, 4, 11, 12 },   { 19, 20, 27, 28 },
      { 5, 6, 13, 14 },    { 48, 49, 13, 14 }, { 48, 51, 13, 59 }, { 57, 6, 13, 14 },  { 60, 233, 40, 61 },
      { 52, 217, 24, 53 }, { 44, 201, 8, 45 }, { 32, 63, 62, 97 }, { 16, 55, 54, 81 }, { 0, 47, 46, 65 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },     { 0, 0, 0, 0 },
      { 0, 0, 0, 0 },      { 0, 0, 0, 0 } },
};

/* 0x800FFB6C */
uint32_t g_saulKadaRuinsArea0FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800FFBEC */
uint32_t g_saulKadaRuinsBFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FFC6C */
MapRenderSettings g_saulKadaRuinsBAreaDrawSettings[9] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800FFE20 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade14Keys[4] = {
    { 0xA2, 0x00, 0, 0 },
    { 0xA3, 0x00, 1, 0 },
    { 0xB3, 0x00, 30, 0 },
    { 0xA3, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FFE30 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade15Keys[2] = {
    { 0xA4, 0x00, 0, 0 },
    { 0xA5, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FFE38 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade16Keys[2] = {
    { 0xA6, 0x00, 0, 0 },
    { 0xA7, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FFE40 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade17Keys[4] = {
    { 0xD0, 0x00, 0, 0 },
    { 0xD1, 0x00, 1, 0 },
    { 0xE1, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FFE50 */
PaletteFadeKey g_saulKadaRuinsBPaletteFade18Keys[2] = {
    { 0xD2, 0x00, 0, 0 },
    { 0xD3, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x800FFF00 */
extern MainDiscSegment g_saulKadaRuinsVoiceClips[26];
#else
/* 0x800FFF00 */
extern MainDiscSegment g_saulKadaRuinsVoiceClips[26];
#endif

#if MML2_REGION_JP
/* 0x800FFFD0 */
extern MainDiscSegment g_saulKadaRuinsVoiceClipsHigh[59];
#else
/* 0x800FFFD0 */
extern MainDiscSegment g_saulKadaRuinsVoiceClipsHigh[59];
#endif

/* 0x801001A8 */
AreaSignal g_saulKadaRuinsBSaulKadaRuinsAreaSignals[3] = {
    { 0x350020, 0, 0 },
    { 0x640020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80100280 */
EntitySpawn g_saulKadaRuinsBArea0RuinsDSideRespawners[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 0, 0, { 4, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 1, 0, { 3, 0, 5, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 2, 0, { 3, 0, 8, 0 }, 0, -1, 0, 0 },
};

/* 0x801002BC */
EntitySpawn g_saulKadaRuinsBArea0Area1SideRespawners[3] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 3, 0, { 2, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 4, 0, { 3, 0, 2, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x27, 0, 5, 0, { 6, 0, 5, 0 }, 0, -1, 0, 0 },
};

/* 0x801002F8 */
EntitySpawn g_saulKadaRuinsBArea8BossFight[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 0 },
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x51, 2, 2, 0, { 0, 0, 0, 0 }, -1280, -256, 0, 3840 },
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x48, 2, 2, 0, { 0, 0, 0, 0 }, -768, -224, 0, 256 },
    { ENTITY_ACTIVE, 3, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL, 0x00, 0x1A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 5, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 12, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x80100370 */
EntitySpawn g_saulKadaRuinsBArea2Flames[2] = {
    { ENTITY_ACTIVE, 1, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x18, 0, 0, 0, { 0, 0, 0, 0 }, -272, -192, 192, 0 },
    { ENTITY_ACTIVE, 2, SPAWN_UNIT, SPAWN_STAGE_TYPE, 0x18, 0, 0, 0, { 0, 0, 0, 0 }, 272, -192, 192, 0 },
};

/* 0x80100398 */
EntitySpawn g_saulKadaRuinsBArea8Units[3] = {
    { ENTITY_ACTIVE, 6, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 14, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 7, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 15, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 8, SPAWN_UNIT, 0x00, 0x02, 0, 0, 0, { 16, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* clang-format off */
/* 0x801003D4 */
EntitySpawn g_saulKadaRuinsBArea2MessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 3, 0, { MESSAGE_SAUL_KADA_RUINS_B_ODD_DOOR, 0, 13, 0 }, -1280, -1, -1, 0x586 },
};
/* clang-format on */

/* clang-format off */
/* 0x80100410 */
EntitySpawn g_saulKadaRuinsBArea4Entities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_SAUL_KADA_RUINS_B_FIND_CONTROL_PANEL, 0, 13, 0 }, 0, 0, 0, 0x58A },
};
/* clang-format on */

/* clang-format off */
/* 0x80100424 */
EntitySpawn g_saulKadaRuinsBArea2SecondMessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 3, 0, { MESSAGE_SAUL_KADA_RUINS_B_SOMETHING_INSIDE, 0, 13, 0 }, -1280, -1, -1, 0x592 },
};
/* clang-format on */

/* 0x80100438 */
int16_t g_saulKadaRuinsBArea4FlameSpots[2][4] = {
    { 480, -384, 512, 1024 },
    { -480, -128, 512, 3072 },
};

/* 0x80100448 */
signed char g_saulKadaRuinsBArea4Spreads[4] = {
    0,
    -16,
    0,
    16,
};

/* 0x8010044C */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x80100AD8 */
extern uint8_t g_lavaSmokeMapPieces1[24];

/* 0x80100FCC */
uint8_t g_saulKadaRuinsBNoLavaSmokeMapPieces[4] = {
    0,
    0,
    0,
    0,
};

/* 0x80100FD0 */
uint8_t g_lavaSmokeMapPieces1Copy[24] = {
    22, 16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31, 32, 33, 34, 35, 40, 48, 58, 59, 64, 65, 66, 0,
};

/* 0x80100FE8 */
uint8_t g_saulKadaRuinsBLavaSmokeMapPieces2[16] = {
    14, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 17, 18, 0,
};

/* 0x80100FF8 */
uint8_t g_saulKadaRuinsBLavaSmokeMapPieces3[12] = {
    8, 21, 22, 23, 24, 25, 26, 27, 31, 0, 0, 0,
};

/* 0x801010B4 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x801010D4 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x801010FC */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80101124 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x8010114C */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80101278 */
EntitySpawn g_saulKadaRuinsEvent2EStalactite[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x3B, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -384, -1536, 2048 },
};

/* 0x8010128C */
EntitySpawn g_saulKadaRuinsEvent2EHoverGustaff[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x51, 2, 3, 0, { 0, 0, 0, 0 }, -1280, -256, 0, 3840 },
};

/* 0x801012A0 */
EntitySpawn g_saulKadaRuinsEvent2ESpawn3[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x48, 2, 3, 0, { 0, 0, 0, 0 }, -768, -224, 0, 256 },
};

/* 0x80101C0C */
extern MapItemMarker g_saulKadaRuinsNoMapMarkers[1];

/* 0x80101C14 */
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[3];

/* 0x80101C2C */
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[4];

/* 0x80101C4C */
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[3];

/* clang-format off */
/* 0x801003E8 */
EntitySpawn g_saulKadaRuinsBArea7Entities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_B_LOCK_RELEASED, 0, 13, 0 }, 67, -1, -1, 0x587 },
};
/* clang-format on */

/* clang-format off */
/* 0x801003FC */
EntitySpawn g_saulKadaRuinsBArea1Entities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_B_SECOND_LOCK, 0, 13, 0 }, 68, -1, -1, 0x588 },
};
/* clang-format on */

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_b_data[] = {
    {"DAT/ST27T.BIN", (void *)&g_lavaSmokeMapPieces1Copy, sizeof(g_lavaSmokeMapPieces1Copy)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsArea0FogLevels, sizeof(g_saulKadaRuinsArea0FogLevels)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieceLists, sizeof(g_saulKadaRuinsBLavaSmokeMapPieceLists)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieces2, sizeof(g_saulKadaRuinsBLavaSmokeMapPieces2)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieces3, sizeof(g_saulKadaRuinsBLavaSmokeMapPieces3)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBNoLavaSmokeMapPieces, sizeof(g_saulKadaRuinsBNoLavaSmokeMapPieces)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBSaulKadaRuinsAreaSignals, sizeof(g_saulKadaRuinsBSaulKadaRuinsAreaSignals)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBStageAreaUpdates, sizeof(g_saulKadaRuinsBStageAreaUpdates)},
    {"DAT/ST34T.BIN", (void *)&g_lavaSmokeMapPieces1Copy, sizeof(g_lavaSmokeMapPieces1Copy)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieceLists, sizeof(g_saulKadaRuinsBLavaSmokeMapPieceLists)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieces2, sizeof(g_saulKadaRuinsBLavaSmokeMapPieces2)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsBLavaSmokeMapPieces3, sizeof(g_saulKadaRuinsBLavaSmokeMapPieces3)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsBNoLavaSmokeMapPieces, sizeof(g_saulKadaRuinsBNoLavaSmokeMapPieces)},
    {0},
};
