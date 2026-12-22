#include "area_camera.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "callback_adapters.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "saul_kada_group_triggers.h"
#include "saul_kada_ruins_map.h"
#include "scalar_types.h"
#include "staff_roll_steps.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateWojigaironShot(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateEnergyBallShot(SceneObject *self);
void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateNakel(Actor *self);
void UpdateShoebafun(Actor *self);
void UpdateKoni(Actor *self);
void UpdateBalKacche_SaulKada(Actor *self);
void UpdateFlameTrail(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateEnergyBallBurst(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateShoebafunSparkle(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateSaulKadaRuinsEGroupTrigger(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self);

/* 0x800F97B8 */
ActorFunc g_saulKadaRuinsEGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x800F97BC */
ActorFunc g_saulKadaRuinsETreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x800F97C4 */
ActorFunc g_saulKadaRuinsENakelSubtypes[] = {
    UpdateNakel,
};

/* 0x800F97C8 */
ActorFunc g_saulKadaRuinsEShoebafunSubtypes[] = {
    UpdateShoebafun,
};

/* 0x800F97CC */
ActorFunc g_saulKadaRuinsEKoniSubtypes[] = {
    UpdateKoni,
};

/* 0x800F9ABC */
SceneObjectFunc g_saulKadaRuinsEObjectTypes[] = {
    UpdateEnergyBallShot, 0, 0, 0, 0, UpdateFlameSpray, 0, UpdateLobbedShot, 0, 0, 0, 0, 0, 0, 0, UpdateWojigaironShot,
};

/* 0x800F9AFC */
UnitFunc g_saulKadaRuinsEUnitTypes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, UpdateEnergyBallBurst,  0, UpdateScreenWave, 0,
    0, 0, 0, 0, 0, 0, 0, 0, UpdateShoebafunSparkle,
};

/* 0x800F9B50 */
SmallEntityFunc g_saulKadaRuinsESmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    0,
    UpdateSaulKadaRuinsEGroupTrigger,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
};

void RunDoorScene6(EventScene *scene);

/* 0x800FA450 */
EventSceneStepFunc g_saulKadaRuinsEEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6,
};

void UpdateBalKacche_Patroller(Actor *self);
void UpdateMothSporeCloud(Model *self);

/* 0x800F97D0 */
ActorFunc g_saulKadaRuinsEBalKaccheSubtypes[] = {
    UpdateBalKacche_SaulKada,
    UpdateBalKacche_Patroller,
};

/* 0x800F9980 */
ModelFunc g_saulKadaRuinsEModelType32Subtypes[] = {
    UpdateFlameTrail,
};

/* 0x800F9984 */
ModelFunc g_saulKadaRuinsEModelType4CSubtypes[] = {
    UpdateMothSporeCloud,
};

/* 0x800F97D8 */
ActorFunc *g_saulKadaRuinsEActorTypes[104] = {
    /* 0x00 */ 0,
    0,
    0,
    0,
    g_saulKadaRuinsEGolbeshSubtypes,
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
    g_saulKadaRuinsETreasureChestSubtypes,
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
    g_saulKadaRuinsENakelSubtypes,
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
    g_saulKadaRuinsEShoebafunSubtypes,
    0,
    0,
    g_saulKadaRuinsEKoniSubtypes,
    0,
    0,
    g_saulKadaRuinsEBalKaccheSubtypes
};

/* clang-format off */
/* 0x800F9E10 */
GroupSpawn g_saulKadaRuinsESpawnGroup0[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, 1024, 3072, 1 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, -1024, 3072, 2 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, 1024, 3072, 3 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, -1024, 3072, 4 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0, -192, 1024, 3072, 5 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9EA0 */
GroupSpawn g_saulKadaRuinsESpawnGroup1[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, 1024, 1024, 1 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, 1024, -512, -1024, 1024, 2 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, 1024, 1024, 3 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x67, 1, 2, 0, { 0, 0, 0, 0 }, -1024, -512, -1024, 1024, 4 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0, -192, 1024, 1024, 5 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9F30 */
GroupSpawn g_saulKadaRuinsESpawnGroup2[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 4, 0, 4 }, 768, 0, 2048, 0, 7 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 4, 0, 251 }, 1280, 0, -2048, 2048, 8 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 252, 0, 4 }, -768, 0, 2048, 0, 9 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 252, 0, 251 }, -1280, 0, -2048, 2048, 10 }, /* Nakel */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0, -192, 1024, 3072, 11 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800F9FC0 */
GroupSpawn g_saulKadaRuinsESpawnGroup3[6] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 4, 0, 4 }, 768, 0, 2048, 0, 7 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 4, 0, 251 }, 1280, 0, -2048, 2048, 8 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 0, 0, { 0, 252, 0, 4 }, -768, 0, 2048, 0, 9 }, /* Nakel */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x35, 0, 1, 0, { 0, 252, 0, 251 }, -1280, 0, -2048, 2048, 10 }, /* Nakel */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, 0, -192, 1024, 1024, 11 }, /* Golbesh */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA050 */
GroupSpawn g_saulKadaRuinsESpawnGroup4[4] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 768, 0, -1024, 3072, 13 }, /* Shoebafun */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -256, 0, -1024, 3072, 14 }, /* Shoebafun */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -2048, 0, -768, 3072, 15 }, /* Shoebafun */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA0B0 */
GroupSpawn g_saulKadaRuinsESpawnGroup5[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 1, 2, 0, { 0, 0, 0, 0 }, 0, 16, -768, 2048, 19 }, /* Mimic */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA0E0 */
GroupSpawn g_saulKadaRuinsESpawnGroup6[9] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -384, 0, 1280, 0, 20 }, /* Golbesh */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 0, 2, { 0, 0, 0, 0 }, -640, 0, 1280, 0, 21 }, /* Golbesh */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, -1280, 16, 512, 3072, 22 }, /* Koni */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, -1280, 16, 0, 3072, 23 }, /* Koni */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, -1280, 16, -512, 3072, 24 }, /* Koni */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, 1280, 16, 512, 1024, 25 }, /* Koni */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, 1280, 16, 0, 1024, 26 }, /* Koni */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x64, 0, 0, 0, { 0, 0, 0, 0 }, 1280, 16, -512, 1024, 27 }, /* Koni */
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x800FA1B8 */
GroupSpawn g_saulKadaRuinsESpawnGroup7[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 0, 0, { 0, 0, 0, 0 }, -672, -736, -387, 0, 28 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 0, 0, { 0, 0, 0, 0 }, 512, -736, -256, 1280, 29 }, /* Bal Kacche */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x67, 0, 0, 0, { 0, 0, 0, 0 }, 1280, -736, -512, 1024, 30 }, /* Bal Kacche */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 84, 0, -265, 1830, 31 }, /* Shoebafun */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, -262, 16, 733, 1830, 32 }, /* Shoebafun */
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x61, 0, 0, 0, { 0, 0, 0, 0 }, 284, 16, -839, 1830, 33 }, /* Shoebafun */
    { LIST_END },
};
/* clang-format on */

/* 0x800FA260 */
GroupSpawn *g_saulKadaRuinsESpawnGroups[8] = { g_saulKadaRuinsESpawnGroup0, g_saulKadaRuinsESpawnGroup1,
                                               g_saulKadaRuinsESpawnGroup2, g_saulKadaRuinsESpawnGroup3,
                                               g_saulKadaRuinsESpawnGroup4, g_saulKadaRuinsESpawnGroup5,
                                               g_saulKadaRuinsESpawnGroup6, g_saulKadaRuinsESpawnGroup7 };

/* 0x800FA280 */
SpawnTrigger g_saulKadaRuinsEArea0SpawnTriggers[1] = {
    { LIST_END },
};

/* 0x800FA288 */
SpawnTrigger *g_saulKadaRuinsESpawnTriggers[6] = {
    g_saulKadaRuinsEArea0SpawnTriggers, g_saulKadaRuinsEArea0SpawnTriggers, g_saulKadaRuinsEArea0SpawnTriggers,
    g_saulKadaRuinsEArea0SpawnTriggers, g_saulKadaRuinsEArea0SpawnTriggers, g_saulKadaRuinsEArea0SpawnTriggers
};

extern PaletteFadeKey g_saulKadaRuinsEPaletteFade14Steps[];
extern PaletteFadeKey g_saulKadaRuinsEPaletteFade15Steps[];
extern PaletteFadeKey g_saulKadaRuinsEPaletteFade16Steps[];
extern PaletteFadeKey g_saulKadaRuinsEPaletteFade17Steps[];
extern PaletteFadeKey g_saulKadaRuinsEPaletteFade18Steps[];

/* 0x800FA78C */
PaletteFadeKey g_saulKadaRuinsEPaletteFade0Steps[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0x88, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA794 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade1Steps[2] = {
    { 0xA8, 0x02, 30, 0 },
    { 0xB8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA79C */
PaletteFadeKey g_saulKadaRuinsEPaletteFade2Steps[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7A4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade3Steps[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7AC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade4Steps[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7B4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade5Steps[2] = {
    { 0xC8, 0x02, 30, 0 },
    { 0xD8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7BC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade6Steps[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7C4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade7Steps[2] = {
    { 0xA0, 0x00, 15, 0 },
    { 0xA1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7CC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade8Steps[2] = {
    { 0xB4, 0x00, 15, 0 },
    { 0xB5, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7D4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade9Steps[2] = {
    { 0xB0, 0x00, 15, 0 },
    { 0xB1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7DC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade10Steps[2] = {
    { 0xD4, 0x00, 15, 0 },
    { 0xE4, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7E4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade11Steps[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC0, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7EC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade12Steps[2] = {
    { 0xA2, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA7F4 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade13Steps[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xE0, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA834 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade19Steps[2] = {
    { 0xE8, 0x02, 30, 0 },
    { 0xF8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x800FA83C */
StagePaletteFade g_saulKadaRuinsEPaletteFades[21] = {
    { g_saulKadaRuinsEPaletteFade0Steps, 0 },
    { g_saulKadaRuinsEPaletteFade1Steps, 0 },
    { g_saulKadaRuinsEPaletteFade2Steps, 0 },
    { g_saulKadaRuinsEPaletteFade3Steps, 0 },
    { g_saulKadaRuinsEPaletteFade4Steps, 0 },
    { g_saulKadaRuinsEPaletteFade5Steps, 0 },
    { g_saulKadaRuinsEPaletteFade6Steps, 0 },
    { g_saulKadaRuinsEPaletteFade7Steps, 0 },
    { g_saulKadaRuinsEPaletteFade8Steps, 0 },
    { g_saulKadaRuinsEPaletteFade9Steps, 0 },
    { g_saulKadaRuinsEPaletteFade10Steps, 0 },
    { g_saulKadaRuinsEPaletteFade11Steps, 0 },
    { g_saulKadaRuinsEPaletteFade12Steps, 0 },
    { g_saulKadaRuinsEPaletteFade13Steps, 0 },
    { g_saulKadaRuinsEPaletteFade14Steps, 0 },
    { g_saulKadaRuinsEPaletteFade15Steps, 0 },
    { g_saulKadaRuinsEPaletteFade16Steps, 0 },
    { g_saulKadaRuinsEPaletteFade17Steps, 0 },
    { g_saulKadaRuinsEPaletteFade18Steps, 0 },
    { g_saulKadaRuinsEPaletteFade19Steps, 0 },
    { 0, 0 },
};

/* 0x800FA2A0 */
AreaDoor g_saulKadaRuinsEArea0Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 1, { -1512, 0, 0, 1024 }, { 2536, -384, 0, 1024 } },
    { 0x00, 2, 0, 0, MESSAGE_DOOR_LOCKED, 0x33, 0, { 1512, 0, 0, 3072 }, { -4584, 0, -2560, 3072 } },
    { LIST_END },
};

/* 0x800FA2E8 */
AreaDoor g_saulKadaRuinsEArea1Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 0, { 2536, -384, 0, 3072 }, { -1512, 0, 0, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 2, { -2536, -192, -1028, 1024 }, { 1512, 0, -1024, 1024 } },
    { LIST_END },
};

/* 0x800FA330 */
AreaDoor g_saulKadaRuinsEArea2Doors[4] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 1, { 1512, 0, -1024, 3072 }, { -2536, -192, -1028, 3072 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 3, { 0, 0, -1512, 0 }, { 0, 0, 488, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 4, { -2048, 0, 1512, 2048 }, { 512, 0, -1512, 2048 } },
    { LIST_END },
};

/* 0x800FA390 */
AreaDoor g_saulKadaRuinsEArea3Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 2, { 0, 0, 488, 2048 }, { 0, 0, -1512, 2048 } },
    { LIST_END },
};

/* 0x800FA3C0 */
AreaDoor g_saulKadaRuinsEArea4Doors[3] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 2, { 512, 0, -1512, 0 }, { -2048, 0, 1512, 0 } },
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 5, { -512, 0, 1512, 2048 }, { 0, 0, -488, 2048 } },
    { LIST_END },
};

/* 0x800FA408 */
AreaDoor g_saulKadaRuinsEArea5Doors[2] = {
    { 0x00, 0, 0, 0, MESSAGE_DOOR_LOCKED, 0x34, 4, { 0, 0, -488, 0 }, { -512, 0, 1512, 0 } },
    { LIST_END },
};

/* 0x800FA438 */
AreaDoor *g_saulKadaRuinsEAreaDoors[6] = { g_saulKadaRuinsEArea0Doors, g_saulKadaRuinsEArea1Doors,
                                           g_saulKadaRuinsEArea2Doors, g_saulKadaRuinsEArea3Doors,
                                           g_saulKadaRuinsEArea4Doors, g_saulKadaRuinsEArea5Doors };

void UpdateBouncingDebris(Model *self);

/* 0x800F9978 */
ModelFunc g_saulKadaRuinsEBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

void UpdateRisingSmokePuffs(Model *self);

/* 0x800F997C */
ModelFunc g_saulKadaRuinsEModelType2ESubtypes[] = {
    UpdateRisingSmokePuffs,
};

/* 0x800F9988 */
ModelFunc *g_saulKadaRuinsEModelTypes[] = {
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsEBouncingDebrisSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsEModelType2ESubtypes,
    0,
    0,
    0,
    g_saulKadaRuinsEModelType32Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsEModelType4CSubtypes,
};

extern EntitySpawn g_saulKadaRuinsEArea0Entities[];
extern EntitySpawn g_saulKadaRuinsEArea1Entities[];
extern EntitySpawn g_saulKadaRuinsEArea2Entities[];
extern EntitySpawn g_saulKadaRuinsEArea3Entities[];
extern EntitySpawn g_saulKadaRuinsEArea4Entities[];
extern EntitySpawn g_saulKadaRuinsEArea5Entities[];

/* 0x800F9DF8 */
EntitySpawn *g_saulKadaRuinsEAreaEntities[] = {
    g_saulKadaRuinsEArea0Entities, g_saulKadaRuinsEArea1Entities, g_saulKadaRuinsEArea2Entities,
    g_saulKadaRuinsEArea3Entities, g_saulKadaRuinsEArea4Entities, g_saulKadaRuinsEArea5Entities,
};

extern StageAreaUpdate g_saulKadaRuinsEarlyStoryAreaUpdates[];
extern StageAreaUpdate g_saulKadaRuinsEAreaUpdatesStory13[];
extern StageAreaUpdate g_saulKadaRuinsEAreaUpdatesStory14To20[];

/* 0x800FAB14 */
StageAreaUpdate *g_saulKadaRuinsEStageAreaUpdates[] = {
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEAreaUpdatesStory13,
    g_saulKadaRuinsEAreaUpdatesStory14To20, g_saulKadaRuinsEAreaUpdatesStory14To20,
    g_saulKadaRuinsEAreaUpdatesStory14To20, g_saulKadaRuinsEAreaUpdatesStory14To20,
    g_saulKadaRuinsEAreaUpdatesStory14To20, g_saulKadaRuinsEAreaUpdatesStory14To20,
    g_saulKadaRuinsEAreaUpdatesStory14To20,
};

extern TreasureChestContents g_treasureChestContents0[];

/* 0x800FAE80 */
extern const TreasureChestContents *g_treasureChestContents[1];

void RisingSmokePuffs_Init(Model *self);
void RisingSmokePuffs_RiseAndDraw(Model *self);

/* 0x800FB320 */
extern ModelFunc g_risingSmokePuffsStates[3];

/* JP 0x800FB32C; US 0x800FB354 */
/* The start timers, heights and frame counts of the rising puffs (g_risingPuffStartTimers and the two tables after
   it), then eight halfwords. The smoke puffs start from fixed values and read none of this. */
extern uint32_t g_unusedRisingSmokePuffData[7];

extern uint8_t g_noLavaSmokeMapPieces[];
extern uint8_t g_saulKadaRuinsBNoLavaSmokeMapPieces[];
extern uint8_t g_lavaSmokeMapPieces1Copy[];
extern uint8_t g_lavaSmokeMapPieces2[];
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces2[];
extern uint8_t g_lavaSmokeMapPieces3[];
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces3[];

/* 0x800FB4E0 */
extern uint8_t *g_saulKadaRuinsBLavaSmokeMapPieceLists[4];

extern MapItemMarker g_saulKadaRuinsNoMapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[];

/* 0x800FB6D0 */
extern MapItemMarker *g_saulKadaRuinsMapMarkers[];

/* 0x800F9BC0 */
BackgroundLayerSettings **g_saulKadaRuinsEBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F9BD8 */
uint32_t *g_saulKadaRuinsEBackdrops[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x800F9BF0 */
EntitySpawn g_saulKadaRuinsEArea0Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, 0, 1024 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F9C2C */
EntitySpawn g_saulKadaRuinsEArea1Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2048, -385, 0, 1024 },
    { ENTITY_ACTIVE, 0, SPAWN_UNIT, 0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x16, 0, 3, 0, { 3, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 9, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F9CA4 */
EntitySpawn g_saulKadaRuinsEArea2Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1, -1024, 1024 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F9CF4 */
EntitySpawn g_saulKadaRuinsEArea3Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 17, 0, { 0, 0, 0, 0 }, -512, 16, -896, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 0, 18, 0, { 0, 0, 0, 0 }, 512, 16, -896, 2048 },
    { LIST_END },
};

/* 0x800F9D6C */
EntitySpawn g_saulKadaRuinsEArea4Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 512, -1, -1024, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800F9DBC */
EntitySpawn g_saulKadaRuinsEArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, 0, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x800FA46C */
AreaCamera g_saulKadaRuinsEAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x800FA4B4 */
MapTileTextures g_saulKadaRuinsEMapTileTextures = {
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

/* 0x800FA5B4 */
uint32_t g_saulKadaRuinsESaulKadaRuinsArea0FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x800FA634 */
uint32_t g_saulKadaRuinsEFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x800FA6B4 */
MapRenderSettings g_saulKadaRuinsEAreaDrawSettings[6] = {
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x800FA7FC */
PaletteFadeKey g_saulKadaRuinsEPaletteFade14Steps[4] = {
    { 0xA2, 0x00, 0, 0 },
    { 0xA3, 0x00, 1, 0 },
    { 0xB3, 0x00, 30, 0 },
    { 0xA3, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FA80C */
PaletteFadeKey g_saulKadaRuinsEPaletteFade15Steps[2] = {
    { 0xA4, 0x00, 0, 0 },
    { 0xA5, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FA814 */
PaletteFadeKey g_saulKadaRuinsEPaletteFade16Steps[2] = {
    { 0xA6, 0x00, 0, 0 },
    { 0xA7, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x800FA81C */
PaletteFadeKey g_saulKadaRuinsEPaletteFade17Steps[4] = {
    { 0xD0, 0x00, 0, 0 },
    { 0xD1, 0x00, 1, 0 },
    { 0xE1, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x800FA82C */
PaletteFadeKey g_saulKadaRuinsEPaletteFade18Steps[2] = {
    { 0xD2, 0x00, 0, 0 },
    { 0xD3, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x800FA8E4 */
MainDiscSegment g_saulKadaRuinsEVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 2464 } } },
    { 13, 0, 0, { { 0x81, 0, 1281 } } }, { 13, 0, 1280, { { 0x81, 0, 2913 } } },
    { 13, 0, 0, { { 0x82, 0, 1378 } } }, { 13, 0, 1376, { { 0x82, 0, 2210 } } },
    { 13, 0, 0, { { 0x83, 0, 707 } } },  { 13, 0, 704, { { 0x83, 0, 1635 } } },
    { 13, 0, 0, { { 0x84, 0, 1284 } } }, { 13, 0, 1280, { { 0x84, 0, 1636 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1829 } } },
    { 13, 0, 0, { { 0x86, 0, 1126 } } }, { 13, 0, 1120, { { 0x86, 0, 3238 } } },
    { 13, 0, 0, { { 0x87, 0, 871 } } },  { 13, 0, 864, { { 0x87, 0, 2823 } } },
    { 13, 0, 0, { { 0x88, 0, 2088 } } }, { 13, 0, 2080, { { 0x88, 0, 3240 } } },
    { 13, 0, 0, { { 0x89, 0, 681 } } },  { 13, 0, 672, { { 0x89, 0, 1097 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 1290 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 364 } } },  { 13, 0, 352, { { 0x8C, 0, 556 } } },
    { 13, 0, 0, { { 0x8D, 0, 365 } } },  { 13, 0, 352, { { 0x8D, 0, 845 } } },
    { 13, 0, 0, { { 0x8E, 0, 974 } } },  { 13, 0, 960, { { 0x8E, 0, 1454 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 911 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 624 } } },
    { 13, 0, 0, { { 0x91, 0, 625 } } },  { 13, 0, 608, { { 0x91, 0, 1201 } } },
    { 13, 0, 0, { { 0x92, 0, 2002 } } }, { 13, 0, 1984, { { 0x92, 0, 2930 } } },
    { 13, 0, 0, { { 0x93, 0, 947 } } },  { 13, 0, 928, { { 0x93, 0, 1523 } } },
    { 13, 0, 0, { { 0x94, 0, 628 } } },  { 13, 0, 608, { { 0x94, 0, 1428 } } },
    { 13, 0, 0, { { 0x95, 0, 725 } } },  { 13, 0, 704, { { 0x95, 0, 1685 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 918 } } },
    { 13, 0, 0, { { 0x97, 0, 631 } } },  { 13, 0, 608, { { 0x97, 0, 1655 } } },
    { 13, 0, 0, { { 0x98, 0, 888 } } },  { 13, 0, 864, { { 0x98, 0, 1720 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1850 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 955 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1244 } } },
    { 13, 0, 0, { { 0x9D, 0, 701 } } },
};
#else
/* 0x800FA8E4 */
MainDiscSegment g_saulKadaRuinsEVoiceClipsHigh[59] = {
    { 13, 0, 0, { { 0x80, 0, 352 } } },  { 13, 0, 352, { { 0x80, 0, 1792 } } },
    { 13, 0, 0, { { 0x81, 0, 1185 } } }, { 13, 0, 1184, { { 0x81, 0, 2785 } } },
    { 13, 0, 0, { { 0x82, 0, 1282 } } }, { 13, 0, 1280, { { 0x82, 0, 1794 } } },
    { 13, 0, 0, { { 0x83, 0, 643 } } },  { 13, 0, 640, { { 0x83, 0, 1251 } } },
    { 13, 0, 0, { { 0x84, 0, 1124 } } }, { 13, 0, 1120, { { 0x84, 0, 1412 } } },
    { 13, 0, 0, { { 0x85, 0, 773 } } },  { 13, 0, 768, { { 0x85, 0, 1477 } } },
    { 13, 0, 0, { { 0x86, 0, 838 } } },  { 13, 0, 832, { { 0x86, 0, 2630 } } },
    { 13, 0, 0, { { 0x87, 0, 519 } } },  { 13, 0, 512, { { 0x87, 0, 1959 } } },
    { 13, 0, 0, { { 0x88, 0, 1992 } } }, { 13, 0, 1984, { { 0x88, 0, 2760 } } },
    { 13, 0, 0, { { 0x89, 0, 489 } } },  { 13, 0, 480, { { 0x89, 0, 937 } } },
    { 13, 0, 0, { { 0x8A, 0, 298 } } },  { 13, 0, 288, { { 0x8A, 0, 970 } } },
    { 13, 0, 0, { { 0x8B, 0, 299 } } },  { 13, 0, 288, { { 0x8B, 0, 555 } } },
    { 13, 0, 0, { { 0x8C, 0, 300 } } },  { 13, 0, 288, { { 0x8C, 0, 492 } } },
    { 13, 0, 0, { { 0x8D, 0, 301 } } },  { 13, 0, 288, { { 0x8D, 0, 653 } } },
    { 13, 0, 0, { { 0x8E, 0, 942 } } },  { 13, 0, 928, { { 0x8E, 0, 1326 } } },
    { 13, 0, 0, { { 0x8F, 0, 463 } } },  { 13, 0, 448, { { 0x8F, 0, 815 } } },
    { 13, 0, 0, { { 0x90, 0, 368 } } },  { 13, 0, 352, { { 0x90, 0, 592 } } },
    { 13, 0, 0, { { 0x91, 0, 497 } } },  { 13, 0, 480, { { 0x91, 0, 945 } } },
    { 13, 0, 0, { { 0x92, 0, 1938 } } }, { 13, 0, 1920, { { 0x92, 0, 2674 } } },
    { 13, 0, 0, { { 0x93, 0, 755 } } },  { 13, 0, 736, { { 0x93, 0, 1299 } } },
    { 13, 0, 0, { { 0x94, 0, 596 } } },  { 13, 0, 576, { { 0x94, 0, 1236 } } },
    { 13, 0, 0, { { 0x95, 0, 693 } } },  { 13, 0, 672, { { 0x95, 0, 1653 } } },
    { 13, 0, 0, { { 0x96, 0, 534 } } },  { 13, 0, 512, { { 0x96, 0, 790 } } },
    { 13, 0, 0, { { 0x97, 0, 599 } } },  { 13, 0, 576, { { 0x97, 0, 1623 } } },
    { 13, 0, 0, { { 0x98, 0, 856 } } },  { 13, 0, 832, { { 0x98, 0, 1656 } } },
    { 13, 0, 0, { { 0x99, 0, 537 } } },  { 13, 0, 512, { { 0x99, 0, 825 } } },
    { 13, 0, 0, { { 0x9A, 0, 602 } } },  { 13, 0, 576, { { 0x9A, 0, 1658 } } },
    { 13, 0, 0, { { 0x9B, 0, 283 } } },  { 13, 0, 256, { { 0x9B, 0, 795 } } },
    { 13, 0, 0, { { 0x9C, 0, 476 } } },  { 13, 0, 448, { { 0x9C, 0, 1116 } } },
    { 13, 0, 0, { { 0x9D, 0, 605 } } },
};
#endif

/* 0x800FAABC */
AreaSignal g_saulKadaRuinsEAreaSignals[2] = {
    { 0x350020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x800FAB68 */
EntitySpawn g_saulKadaRuinsESaulKadaRuinsMessageTrigger[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_SAUL_KADA_RUINS_E_SECOND_LOCK, 0, 13, 0 }, 69, -1, -1, 0x58B },
};
/* clang-format on */

/* 0x800FAC20 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x800FAF00 */
extern uint8_t g_mimicWakeSteps[8];

/* 0x800FB1E8 */
extern uint8_t g_lavaSmokeMapPieces1[24];

/* 0x800FB408 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x800FB4A8 */
extern uint8_t g_saulKadaRuinsBNoLavaSmokeMapPieces[4];

/* 0x800FB4AC */
extern uint8_t g_lavaSmokeMapPieces1Copy[24];

/* 0x800FB4C4 */
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces2[16];

/* 0x800FB4D4 */
extern uint8_t g_saulKadaRuinsBLavaSmokeMapPieces3[12];

/* 0x800FB678 */
extern MapItemMarker g_saulKadaRuinsNoMapMarkers[1];

/* 0x800FB680 */
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[3];

/* 0x800FB698 */
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[4];

/* 0x800FB6B8 */
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[3];

void RunSaulKadaRuinsEGroupTrigger(SmallEntity *self);
void InitializeSaulKadaRuinsEGroupTrigger(SmallEntity *trigger);
void SaulKadaRuinsE_RunSpawnerKind(SmallEntity *self);

/* 0x800FB44C in DAT/ST34T.BIN */
SmallEntityFunc g_saulKadaRuinsEGroupTriggerStates[] = {
    InitializeSaulKadaRuinsEGroupTrigger,
    RunSaulKadaRuinsEGroupTrigger,
    SaulKadaRuinsE_RunSpawnerKind,
};

/* 0x800FB458 */
SmallEntityFunc g_saulKadaRuinsEGroupTriggerVariants[] = {
    SaulKadaRuinsE_StartGroupsByX,
    SaulKadaRuinsE_SpawnGroup4Once,
    SpawnTriggerGroup5Once,
    SaulKadaRuinsE_StartGroup6Or7,
};

/* 0x800FB468 */
SmallEntityFunc g_saulKadaRuinsESpawnerVariants[] = {
    SaulKadaRuinsE_StartGroup0Or1ByX,
    SaulKadaRuinsE_SpawnGroup4Once,
    SpawnTriggerGroup5Once,
    SpawnTriggerGroup6Once,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_e_data[] = {
    {"DAT/ST34T.BIN", &g_saulKadaRuinsEAreaSignals, sizeof(g_saulKadaRuinsEAreaSignals)},
    {0},
};
