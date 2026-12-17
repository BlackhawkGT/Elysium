#include "background_layer_data.h"
#include "area_camera.h"
#include "area_signal.h"
#include "callback_adapters.h"
#include "collision_shape.h"
#include "effect_functions.h"
#include "encounter_geometry.h"
#include "entity.h"
#include "entity_spawn.h"
#include "formation_spawn.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "position_spot.h"
#include "scalar_types.h"
#include "servbot_cutscene.h"
#include "staff_roll_steps.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"
#include "saul_kada_ruins_map.h"

void UpdateHomingTorpedo(SceneObject *self);
void UpdateDrillBonBomb(SceneObject *self);
void UpdateJanfodenBomb(SceneObject *self);
void UpdateHoverGustaffMissile_SaulKadaRuins(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void RunDoorScene6(EventScene *scene);
void UpdateJumpingHorokko(Actor *self);
void UpdateServbot_Shooter(Actor *self);
void UpdateEngurbot(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateDrillBon(Actor *self);
void UpdateDrillBon_Variant1(Actor *self);
void UpdateDrillBon_Variant2(Actor *self);
void UpdateDrillBon_Variant3(Actor *self);
void UpdateHoverGustaff(Actor *self);
void UpdateHoverGustaff_Variant1(Actor *self);
void UpdateBalKacche_Sleeper(Actor *self);
void UpdateJanfoden(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateGroundShockwave(Model *self);
void SaulKadaRuinsC_UpdateRisingSmoke(Model *self);
void SaulKadaRuinsC_UpdateRisingSmoke3(Model *self);
void UpdateRaceHourglass(Model *self);
void SaulKadaRuinsC_UpdateRisingSmoke2(Model *self);
void UpdateSaulKadaRuinsFlameJet(Model *self);
void UpdateFlameSpray(SceneObject *self);
void UpdateBazookaRocket(SceneObject *self);
void UpdateStraightBullet(SceneObject *self);
void UpdateDrillBonChasingBomb_SaulKadaRuins(SceneObject *self);
void SaulKadaRuinsC_UpdateExplosivePod(SceneObject *self);
void UpdateHoverGustaffLockOn_SaulKadaRuins(SceneObject *self);
void SaulKadaRuinsC_UpdateExplosivePod2(SceneObject *self);
void SaulKadaRuinsC_UpdateExplosivePod3(SceneObject *self);
void SaulKadaRuinsC_UpdateExplosivePod4(SceneObject *self);
void UpdateAttachedGlow(Unit *state);
void UpdateExplosionFlash(Unit *self);
void UpdateScreenWave(Unit *self);
void UpdateAttachedFlame(Unit *self);
void UpdateRisingSpriteStream(Unit *self);
void UpdateDrillBonBombTether_SaulKadaRuinsC(Unit *state);
void UpdateSightCheck(SmallEntity *self);
void UpdateSaulKadaRuinsCGroupTrigger(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke(SmallEntity *self);
void UpdateSaulKadaRuinsLavaSmoke_SaulKadaRuinsB(SmallEntity *self);
void UpdateSaulKadaRuinsFlameJetPair_SaulKadaRuinsC(SmallEntity *self);
void UpdateSaulKadaRuinsKeyMover_SaulKadaRuinsC(SmallEntity *self);
void UpdateBalKaccheAreaTrigger(SmallEntity *self);
void UpdateBalKaccheAreaTrigger_KimotomaCaverns(SmallEntity *self);

/* 0x80105354 */
ActorFunc g_saulKadaRuinsCJumpingHorokkoSubtypes[] = {
    UpdateJumpingHorokko,
};

/* 0x80105358 */
ActorFunc g_saulKadaRuinsCServbotSubtypes[] = {
    0,
    UpdateServbot_Shooter,
    UpdateServbot_Cutscene,
};

/* 0x80105368 */
ActorFunc g_saulKadaRuinsCTreasureChestSubtypes[] = {
    UpdateTreasureChest,
};

/* 0x8010536C */
ActorFunc g_saulKadaRuinsCDrillBonSubtypes[] = {
    UpdateDrillBon,
    UpdateDrillBon_Variant1,
    UpdateDrillBon_Variant2,
    UpdateDrillBon_Variant3,
};

/* 0x8010537C */
ActorFunc g_saulKadaRuinsCHoverGustaffSubtypes[] = {
    UpdateHoverGustaff,
    UpdateHoverGustaff_Variant1,
};

/* 0x80105384 */
ActorFunc g_saulKadaRuinsCBalKaccheSubtypes[] = {
    0,
    UpdateBalKacche_Sleeper,
};

/* 0x8010538C */
ActorFunc g_saulKadaRuinsCJanfodenSubtypes[] = {
    UpdateJanfoden,
};

/* 0x80105554 */
ModelFunc g_saulKadaRuinsCModelType11Subtypes[] = {
    UpdateGroundShockwave,
};

/* 0x80105570 */
ModelFunc g_saulKadaRuinsCModelType44Subtypes[] = {
    UpdateSaulKadaRuinsFlameJet,
};

/* 0x801056AC */
SceneObjectFunc g_saulKadaRuinsCObjectTypes[] = {
    0,
    0,
    0,
    0,
    0,
    UpdateFlameSpray,
    0,
    UpdateLobbedShot,
    0,
    UpdateStraightBullet,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateDrillBonChasingBomb_SaulKadaRuins,
    UpdateHoverGustaffMissile_SaulKadaRuins,
    UpdateHoverGustaffLockOn_SaulKadaRuins,
    0,
    UpdateJanfodenBomb,
    UpdateDrillBonBomb,
    0,
    UpdateHomingTorpedo,
    0,
};

/* 0x8010572C */
UnitFunc g_saulKadaRuinsCUnitTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateAttachedGlow,
    UpdateExplosionFlash,
    0,
    0,
    UpdateScreenWave,
    0,
    0,
    0,
    0,
    0,
    UpdateAttachedFlame,
    0,
    0,
    UpdateRisingSpriteStream,
    0,
    UpdateDrillBonBombTether_SaulKadaRuinsC,
};

/* 0x80105784 */
SmallEntityFunc g_saulKadaRuinsCSmallTypes[] = {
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
    UpdateSaulKadaRuinsCGroupTrigger,
    0,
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
    UpdateSaulKadaRuinsLavaSmoke,
    0,
    0,
    0,
    0,
    UpdateMessageTrigger,
    0,
    0,
    UpdateSaulKadaRuinsFlameJetPair_SaulKadaRuinsC,
    UpdateSaulKadaRuinsKeyMover_SaulKadaRuinsC,
    0,
    UpdateBalKaccheAreaTrigger,
};

/* 0x80105D78 */
EventSceneStepFunc g_saulKadaRuinsCEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, 0,
};

void UpdateRisingSmokePuffs(Model *self);
void UpdateMothSporeCloud(Model *self);

/* 0x80105558 */
ModelFunc g_saulKadaRuinsCModelType2ESubtypes[] = {
    UpdateRisingSmokePuffs,
};

/* 0x80105574 */
ModelFunc g_saulKadaRuinsCModelType4CSubtypes[] = {
    UpdateMothSporeCloud,
};

/* clang-format off */
/* 0x8010583C */
EntitySpawn g_saulKadaRuinsCArea0Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },   -5120, -64, 6912, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 },       0,   0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,     0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0,   0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 },      0,   0,    0, 0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },       0,   0,    0, 0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801058B4 */
EntitySpawn g_saulKadaRuinsCArea1Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0,  0, 0, { 0, 0, 0, 0 },    0, -1,   0, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0,  0, 0, { 7, 0, 0, 0 },    0,  0,   0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x00, 0x15, 0, 14, 0, { 0, 0, 0, 0 }, -512, 16, 768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x00, 0x15, 0, 15, 0, { 0, 0, 0, 0 },  512, 16, 768,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,    0x00, 0x15, 0, 16, 0, { 0, 0, 0, 0 },    0, 16, 896,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x8010592C */
EntitySpawn g_saulKadaRuinsCArea2Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -1, -1024, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80105968 */
EntitySpawn g_saulKadaRuinsCArea3Entities[7] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },     512, -1, -2560, 2048 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x16, 0, 1, 0, { 0, 0, 0, 0 },       0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x1E, 0, 0, 0, { 0, 0, 0, 0 },       0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 19, 0, 0, 0 },      0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_UNIT,     0x00, 0x0A, 0, 0, 0, { 192, 112, 112, 0 }, 0,  0,     0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 11, 0, 0, 0 },      0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x801059F4 */
EntitySpawn g_saulKadaRuinsCArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -1, -3584, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },    0,  0,     0,    0 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80105A30 */
EntitySpawn g_saulKadaRuinsCArea5Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -1, 512, 3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 },     0,  0,   0,    0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 },     0,  0,   0,    0 },
    { LIST_END },
};
/* clang-format on */

/* 0x80105A80 */
EntitySpawn *g_saulKadaRuinsCAreaEntities[6] = { g_saulKadaRuinsCArea0Entities, g_saulKadaRuinsCArea1Entities,
                                                 g_saulKadaRuinsCArea2Entities, g_saulKadaRuinsCArea3Entities,
                                                 g_saulKadaRuinsCArea4Entities, g_saulKadaRuinsCArea5Entities };

/* 0x80105AE4 */
SpawnTrigger g_saulKadaRuinsCNoSpawnTriggers[1] = {
    { LIST_END },
};

/* 0x80105AEC */
SpawnTrigger *g_saulKadaRuinsCSpawnTriggers[6] = { g_saulKadaRuinsCNoSpawnTriggers, g_saulKadaRuinsCNoSpawnTriggers,
                                                   g_saulKadaRuinsCNoSpawnTriggers, g_saulKadaRuinsCNoSpawnTriggers,
                                                   g_saulKadaRuinsCNoSpawnTriggers, g_saulKadaRuinsCNoSpawnTriggers };

/* clang-format off */
/* 0x80105B98 */
AreaDoor g_saulKadaRuinsCArea0Doors[4] = {
    { 0x08, 1, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x26, 0, { 1024, -576, -8168, 0 }, { 0, 0, 3560, 0 } },
    { 0x08, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 1, { 6144, -512, 8168, 2048 },  { 0, 0, -488, 2048 } },
    { 0x08, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 2, { -5120, -64, 7144, 2048 },  { 0, 0, -1512, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* 0x80105BF8 */
AreaDoor g_saulKadaRuinsCArea1Doors[2] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 0, { 0, 0, -488, 0 }, { 6144, -512, 8168, 0 } },
    { LIST_END },
};

/* clang-format off */
/* 0x80105C28 */
AreaDoor g_saulKadaRuinsCArea2Doors[3] = {
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 3, { 0, 0, 1512, 2048 },  { 512, -64, -4072, 2048 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 0, { 0, 0, -1512, 0 }, { -5120, -64, 7144, 0 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80105C70 */
AreaDoor g_saulKadaRuinsCArea3Doors[4] = {
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 2, { 512, -64, -4072, 0 },  { 0, 0, 1512, 0 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 4, { -3048, -64, -512, 1024 }, { -24, 0, -3584, 1024 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 5, { 512, -768, 4072, 2048 },  { 512, 0, -1000, 2048 } },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80105CD0 */
AreaDoor g_saulKadaRuinsCArea4Doors[3] = {
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 3, { -24, 0, -3584, 3072 },    { -3048, -64, -512, 3072 } },
    { 0x00, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 5, { 1000, -768, 3584, 3072 }, { -2024, 0, 512, 3072 } },
    { LIST_END },
};
/* clang-format on */

/* 0x80105D18 */
AreaDoor g_saulKadaRuinsCArea5Doors[3] = {
    { 0x07, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 4, { -2024, 0, 512, 1024 }, { 1000, -768, 3584, 1024 } },
    { 0x08, 5, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x28, 3, { 512, 0, -1000, 0 }, { 512, -768, 4072, 0 } },
    { LIST_END },
};

/* 0x80105D60 */
AreaDoor *g_saulKadaRuinsCAreaDoors[6] = { g_saulKadaRuinsCArea0Doors, g_saulKadaRuinsCArea1Doors,
                                           g_saulKadaRuinsCArea2Doors, g_saulKadaRuinsCArea3Doors,
                                           g_saulKadaRuinsCArea4Doors, g_saulKadaRuinsCArea5Doors };

extern GroupSpawn g_saulKadaRuinsCSpawnGroup0[];

/* 0x80105AE0 */
GroupSpawn *g_saulKadaRuinsCSpawnGroups[1] = {
    g_saulKadaRuinsCSpawnGroup0,
};

void UpdateFlameTrail(Model *self);
void UpdateRuinsItemPickup(Model *self);
void UpdateSaulKadaRuinsKey_Variant1(Model *self);
void UpdateSaulKadaRuinsKey_Variant2(Model *self);
void UpdateSaulKadaRuinsKey_Variant3(Model *self);

/* 0x8010555C */
ModelFunc g_saulKadaRuinsCModelType32Subtypes[] = {
    UpdateFlameTrail,
};

/* 0x80105560 */
ModelFunc g_saulKadaRuinsCModelType40Subtypes[] = {
    UpdateRuinsItemPickup,
    UpdateSaulKadaRuinsKey_Variant1,
    UpdateSaulKadaRuinsKey_Variant2,
    UpdateSaulKadaRuinsKey_Variant3,
};

extern PaletteFadeKey g_saulKadaRuinsCPaletteFade14Keys[];
extern PaletteFadeKey g_saulKadaRuinsCPaletteFade15Keys[];
extern PaletteFadeKey g_saulKadaRuinsCPaletteFade16Keys[];
extern PaletteFadeKey g_saulKadaRuinsCPaletteFade17Keys[];
extern PaletteFadeKey g_saulKadaRuinsCPaletteFade18Keys[];

/* 0x801060D4 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade0Keys[2] = {
    { 0x98, 0x02, 30, 0 },
    { 0x88, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x801060DC */
PaletteFadeKey g_saulKadaRuinsCPaletteFade1Keys[2] = {
    { 0xA8, 0x02, 30, 0 },
    { 0xB8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x801060E4 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade2Keys[2] = {
    { 0xF0, 0x00, 30, 0 },
    { 0xF1, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x801060EC */
PaletteFadeKey g_saulKadaRuinsCPaletteFade3Keys[2] = {
    { 0xF2, 0x00, 30, 0 },
    { 0xF3, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x801060F4 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade4Keys[2] = {
    { 0xF4, 0x00, 30, 0 },
    { 0xF5, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x801060FC */
PaletteFadeKey g_saulKadaRuinsCPaletteFade5Keys[2] = {
    { 0xC8, 0x02, 30, 0 },
    { 0xD8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80106104 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade6Keys[2] = {
    { 0xF6, 0x00, 30, 0 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010610C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade7Keys[2] = {
    { 0xA0, 0x00, 15, 0 },
    { 0xA1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x80106114 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade8Keys[2] = {
    { 0xB4, 0x00, 15, 0 },
    { 0xB5, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010611C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade9Keys[2] = {
    { 0xB0, 0x00, 15, 0 },
    { 0xB1, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x80106124 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade10Keys[2] = {
    { 0xD4, 0x00, 15, 0 },
    { 0xE4, 0x00, 15, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010612C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade11Keys[2] = {
    { 0x90, 0x02, 30, 0 },
    { 0xC0, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x80106134 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade12Keys[2] = {
    { 0xA2, 0x00, 30, 0 },
    { 0xB2, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010613C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade13Keys[2] = {
    { 0xD0, 0x00, 30, 0 },
    { 0xE0, 0x00, 30, PALETTE_FADE_JUMP | 0 },
};

/* 0x8010617C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade19Keys[2] = {
    { 0xE8, 0x02, 30, 0 },
    { 0xF8, 0x02, 30, PALETTE_FADE_JUMP | 0 },
};

/* clang-format off */
/* 0x80106184 */
StagePaletteFade g_saulKadaRuinsCPaletteFades[20] = {
    { g_saulKadaRuinsCPaletteFade0Keys, 0 },
    { g_saulKadaRuinsCPaletteFade1Keys, 0 },
    { g_saulKadaRuinsCPaletteFade2Keys, 0 },
    { g_saulKadaRuinsCPaletteFade3Keys, 0 },
    { g_saulKadaRuinsCPaletteFade4Keys, 0 },
    { g_saulKadaRuinsCPaletteFade5Keys, 0 },
    { g_saulKadaRuinsCPaletteFade6Keys, 0 },
    { g_saulKadaRuinsCPaletteFade7Keys, 0 },
    { g_saulKadaRuinsCPaletteFade8Keys, 0 },
    { g_saulKadaRuinsCPaletteFade9Keys, 0 },
    { g_saulKadaRuinsCPaletteFade10Keys, 0 },
    { g_saulKadaRuinsCPaletteFade11Keys, 0 },
    { g_saulKadaRuinsCPaletteFade12Keys, 0 },
    { g_saulKadaRuinsCPaletteFade13Keys, 0 },
    { g_saulKadaRuinsCPaletteFade14Keys, 0 },
    { g_saulKadaRuinsCPaletteFade15Keys, 0 },
    { g_saulKadaRuinsCPaletteFade16Keys, 0 },
    { g_saulKadaRuinsCPaletteFade17Keys, 0 },
    { g_saulKadaRuinsCPaletteFade18Keys, 0 },
    { g_saulKadaRuinsCPaletteFade19Keys, 0 },
};
/* clang-format on */

/* 0x80105B04 */
EncounterEnemy g_saulKadaRuinsCEncounterEnemies[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x02, 0x10, 0, 0, 0, { 0, 0, 0, 0 } },
};

/* 0x80105B10 */
signed char g_saulKadaRuinsCEncounter0Members[4] = { 0, -1, -1, -1 };

/* 0x80105B14 */
Encounter g_saulKadaRuinsCEncounterList[1] = {
    { g_saulKadaRuinsCEncounter0Members, 0x0001, 2000, 1600, 150 },
};

/* 0x80105B20 */
uint8_t g_saulKadaRuinsCEncounterPicks[32] = { 0 };

/* 0x80105B40 */
FormationSpot g_saulKadaRuinsCFormation0Spots[1] = {
    { 0, 0, -1024, FORMATION_LAST | 0x0000 },
};

/* 0x80105B48 */
FormationSpot g_saulKadaRuinsCFormation1Spots[1] = {
    { -896, 0, -256, FORMATION_LAST | 0x0000 },
};

/* 0x80105B50 */
FormationSpot g_saulKadaRuinsCFormation2Spots[1] = {
    { -192, 0, -480, FORMATION_LAST | 0x0000 },
};

/* 0x80105B58 */
FormationSpot g_saulKadaRuinsCFormation3Spots[1] = {
    { 896, 0, -256, FORMATION_LAST | 0x0000 },
};

/* 0x80105B60 */
Formation g_saulKadaRuinsCFormations[4] = {
    { g_saulKadaRuinsCFormation0Spots, 2, 0x0F, 0 },
    { g_saulKadaRuinsCFormation1Spots, 1, 0x14, 0 },
    { g_saulKadaRuinsCFormation2Spots, 3, 0x0F, 0 },
    { g_saulKadaRuinsCFormation3Spots, 1, 0x14, 0 },
};

/* 0x80105B80 */
FormationRange g_saulKadaRuinsCFormationRanges[2] = { { 0, 1 }, { 0, 0 } };

/* 0x80105B84 */
StageEncounters g_saulKadaRuinsCEncounters = { g_saulKadaRuinsCEncounterEnemies, g_saulKadaRuinsCEncounterList,
                                               g_saulKadaRuinsCEncounterPicks, g_saulKadaRuinsCFormations,
                                               g_saulKadaRuinsCFormationRanges };

void UpdateDarkEngurbot(Actor *self);

/* 0x80105364 */
ActorFunc g_saulKadaRuinsCDarkEngurbotSubtypes[] = {
    UpdateDarkEngurbot,
};

/* 0x80105390 */
ActorFunc *g_saulKadaRuinsCActorTypes[] = {
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCJumpingHorokkoSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCServbotSubtypes,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCDarkEngurbotSubtypes,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCTreasureChestSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCDrillBonSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCHoverGustaffSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCBalKaccheSubtypes,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCJanfodenSubtypes,
    0,
    0,
    0,
};

void UpdateRisingSmoke(Model *self);

/* 0x80105550 */
ModelFunc g_saulKadaRuinsCRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x80105578 */
ModelFunc *g_saulKadaRuinsCModelTypes[] = {
    0,
    0,
    0,
    g_saulKadaRuinsCRisingSmokeSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType11Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType2ESubtypes,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType32Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType40Subtypes,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType44Subtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_saulKadaRuinsCModelType4CSubtypes,
};

extern StageAreaUpdate g_saulKadaRuinsEarlyStoryAreaUpdates[];
extern StageAreaUpdate g_saulKadaRuinsCAreaUpdatesStory13[];
extern StageAreaUpdate g_saulKadaRuinsCAreaUpdatesStory14To20[];

/* 0x8010654C */
StageAreaUpdate *g_saulKadaRuinsCStageAreaUpdates[] = {
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsEarlyStoryAreaUpdates,
    g_saulKadaRuinsEarlyStoryAreaUpdates,   g_saulKadaRuinsCAreaUpdatesStory13,
    g_saulKadaRuinsCAreaUpdatesStory14To20, g_saulKadaRuinsCAreaUpdatesStory14To20,
    g_saulKadaRuinsCAreaUpdatesStory14To20, g_saulKadaRuinsCAreaUpdatesStory14To20,
    g_saulKadaRuinsCAreaUpdatesStory14To20, g_saulKadaRuinsCAreaUpdatesStory14To20,
    g_saulKadaRuinsCAreaUpdatesStory14To20,
};

/* 0x801065A0 */
EntitySpawn g_saulKadaRuinsCArea3DrillBon[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, SPAWN_STAGE_TYPE, 0x48, 1, 0, 0, { 0, 0, 0, 0 }, 512, -1024, 2816, 0 },
};

/* 0x80106878 */
extern const TreasureChestContents g_treasureChestContents0[76];

/* 0x80106AD8 */
extern const TreasureChestContents *g_treasureChestContents[1];

void HoverGustaff_Variant1_Init(Actor *self);
void HoverGustaff_Variant1_RunVariant(Actor *self, EventScene *scene);
void RemoveActorState(struct Actor *self);

/* 0x80106C3C */
Handler g_hoverGustaffVariant1States[] = {
    HoverGustaff_Variant1_Init,
    HoverGustaff_Variant1_RunVariant,
    RemoveActorState,
};

void RisingSmokePuffs_Init(Model *self);
void RisingSmokePuffs_RiseAndDraw(Model *self);

/* 0x80106DE4 */
extern ModelFunc g_risingSmokePuffsStates[3];

/* 0x80106DF0 */
/* The start timers, heights and frame counts of the rising puffs (g_risingPuffStartTimers and the two tables after
   it), then eight halfwords. The smoke puffs start from fixed values and read none of this. */
extern uint32_t g_unusedRisingSmokePuffData[7];

/* 0x80106E28 */
extern CollisionCylinder g_doorKeyExtraCollisionShapes[1];

void BalKaccheAreaTrigger_Init(SmallEntity *self);
void BalKaccheAreaTrigger_WatchCellArea(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);

/* 0x8010736C */
extern SmallEntityFunc g_stageSmallEntityStates[];

extern MapItemMarker g_saulKadaRuinsNoMapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[];
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[];

/* 0x801081E8 */
extern MapItemMarker *g_saulKadaRuinsMapMarkers[];

/* 0x8010580C */
BackgroundLayerSettings **g_saulKadaRuinsCBackgroundLayers[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x80105824 */
uint32_t *g_saulKadaRuinsCBackdrops[] = {
    0, 0, 0, 0, 0, 0,
};

/* 0x80105A98 */
GroupSpawn g_saulKadaRuinsCSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6C, 0, 1, 0, { 0, 0, 0, 0 }, -4803, -363, 2178, 3072, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x6C, 0, 1, 0, { 0, 0, 0, 0 }, 3799, -366, 1560, 0, 2 },
    { LIST_END },
};

/* 0x80105DB4 */
AreaCamera g_saulKadaRuinsCAreaCameras[6] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x80105DFC */
MapTileTextures g_saulKadaRuinsCMapTileTextures = {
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

/* 0x80105EFC */
uint32_t g_saulKadaRuinsCArea0FogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x80105F7C */
uint32_t g_saulKadaRuinsCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* clang-format off */
/* 0x80105FFC */
MapRenderSettings g_saulKadaRuinsCAreaDrawSettings[6] = {
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x40, 0x40, 0x40 }, 0, 13107, 8, 0, { 3584, 1792, 896 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 2560, 2816, 5632, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0x00, 0x00, 0x00 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 64, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};
/* clang-format on */

/* 0x80106144 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade14Keys[4] = {
    { 0xA2, 0x00, 0, 0 },
    { 0xA3, 0x00, 1, 0 },
    { 0xB3, 0x00, 30, 0 },
    { 0xA3, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x80106154 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade15Keys[2] = {
    { 0xA4, 0x00, 0, 0 },
    { 0xA5, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x8010615C */
PaletteFadeKey g_saulKadaRuinsCPaletteFade16Keys[2] = {
    { 0xA6, 0x00, 0, 0 },
    { 0xA7, 0x00, 1, PALETTE_FADE_STOP },
};

/* 0x80106164 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade17Keys[4] = {
    { 0xD0, 0x00, 0, 0 },
    { 0xD1, 0x00, 1, 0 },
    { 0xE1, 0x00, 30, 0 },
    { 0xD1, 0x00, 30, PALETTE_FADE_JUMP | 2 },
};

/* 0x80106174 */
PaletteFadeKey g_saulKadaRuinsCPaletteFade18Keys[2] = {
    { 0xD2, 0x00, 0, 0 },
    { 0xD3, 0x00, 1, PALETTE_FADE_STOP },
};

#if MML2_REGION_JP
/* 0x80106224 */
MainDiscSegment g_saulKadaRuinsCVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5720 } } },        { 4, 0, 5720, { { 0, 0, 16864 } } },
    { 4, 0, 0, { { 0x1, 0, 2129 } } },      { 4, 0, 2128, { { 0x1, 0, 4297 } } },
    { 4, 0, 4296, { { 0x1, 0, 5937 } } },   { 4, 0, 5936, { { 0x1, 0, 10713 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4178 } } },
    { 4, 0, 4176, { { 0x2, 0, 8346 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#else
/* 0x80106224 */
MainDiscSegment g_saulKadaRuinsCVoiceClips[26] = {
    { 4, 0, 0, { { 0, 0, 5920 } } },        { 4, 0, 5920, { { 0, 0, 17064 } } },
    { 4, 0, 0, { { 0x1, 0, 2209 } } },      { 4, 0, 2208, { { 0x1, 0, 4417 } } },
    { 4, 0, 4416, { { 0x1, 0, 6057 } } },   { 4, 0, 6056, { { 0x1, 0, 10833 } } },
    { 4, 0, 0, { { 0x2, 0, 2946 } } },      { 4, 0, 2944, { { 0x2, 0, 4010 } } },
    { 4, 0, 4008, { { 0x2, 0, 8178 } } },   { 4, 0, 0, { { 0x3, 0, 4411 } } },
    { 4, 0, 4408, { { 0x3, 0, 14779 } } },  { 4, 0, 0, { { 0x4, 0, 1316 } } },
    { 4, 0, 1312, { { 0x4, 0, 3892 } } },   { 4, 0, 3888, { { 0x4, 0, 5652 } } },
    { 4, 0, 5648, { { 0x4, 0, 7612 } } },   { 4, 0, 0, { { 0x5, 0, 3925 } } },
    { 4, 0, 3920, { { 0x5, 0, 4909 } } },   { 4, 0, 4904, { { 0x5, 0, 5933 } } },
    { 4, 0, 5928, { { 0x5, 0, 9205 } } },   { 4, 0, 9200, { { 0x5, 0, 13125 } } },
    { 4, 0, 0, { { 0x6, 0, 990 } } },       { 4, 0, 984, { { 0x6, 0, 12750 } } },
    { 4, 0, 0, { { 0x7, 0, 15927 } } },     { 4, 0, 15920, { { 0x7, 0, 16703 } } },
    { 4, 0, 16696, { { 0x7, 0, 19031 } } }, { 4, 0, 19024, { { 0x7, 0, 19807 } } },
};
#endif

#if MML2_REGION_JP
/* 0x801062F4 */
MainDiscSegment g_saulKadaRuinsCVoiceClipsHigh[59] = {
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
/* 0x801062F4 */
MainDiscSegment g_saulKadaRuinsCVoiceClipsHigh[59] = {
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

/* 0x801064CC */
uint8_t g_saulKadaRuinsCCellZones[32] = {
    0, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 3, 1, 1, 3, 3, 1, 1, 3, 1,
};

/* clang-format off */
/* 0x801065C8 */
EntitySpawn g_saulKadaRuinsMessageTrigger[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x1B, 0, 5, 0, { MESSAGE_SAUL_KADA_RUINS_C_KEY_IN_NEXT_ROOM, 0, 13, 0 }, -1, -1, 0, 0x58C },
};
/* clang-format on */

/* clang-format off */
/* 0x801065DC */
EntitySpawn g_saulKadaRuinsCArea4MessageTrigger[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_SMALL, 0x02, 0x1B, 0, 3, 0, { MESSAGE_SAUL_KADA_RUINS_C_BONNES_INSIDE, 0, 13, 0 }, -768, -1, -1, 0x591 },
};
/* clang-format on */

/* 0x801065F0 */
EntitySpawn g_saulKadaRuinsCArea0Spawner[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_SMALL, 0x00, 0x0A, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* 0x801067D8 */
extern CollisionShape g_engurbotCollisionShape[2];

/* 0x801072B8 */
uint8_t g_saulKadaRuinsCSpotOrder[8] = {
    0, 1, 2, 3, 4, 3, 1, 2,
};

/* 0x801072C0 */
PositionSpot g_saulKadaRuinsCSpots[5] = {
    { -3328, 128, -1024, 0 }, { -6400, 128, -1024, 0 }, { -4352, 128, 4352, 0 },
    { 4352, 128, 5632, 0 },   { 6912, 128, 5632, 0 },
};

/* 0x801073EC */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80107644 */
EntitySpawn g_saulKadaRuinsEvent43HoverGustaff[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x51, 1, 1, 0, { 0, 0, 0, 0 }, 1024, -128, 512, 1024 },
};

/* 0x80107658 */
EntitySpawn g_saulKadaRuinsEvent43Slot1Servbot[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_ACTOR, 0x00, 0x0B, 2, 1, 0, { 0, 0, 0, 0 }, -256, 16, -256, 2560 },
};

/* 0x8010766C */
EntitySpawn g_saulKadaRuinsEvent43Slot2Servbot[1] = {
    { ENTITY_ACTIVE, 2, SPAWN_ACTOR, 0x00, 0x0B, 2, 1, 0, { 1, 0, 0, 0 }, -288, 16, 1408, 3584 },
};

/* 0x80107E78 */
EntitySpawn g_saulKadaRuinsEvent47Slot0Spawn[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_ACTOR, 0x00, 0x48, 2, 2, 0, { 0, 0, 0, 0 }, 1024, -832, -3072, 2048 },
};

/* 0x80108190 */
extern MapItemMarker g_saulKadaRuinsNoMapMarkers[1];

/* 0x80108198 */
extern MapItemMarker g_saulKadaRuinsRoom11MapMarkers[3];

/* 0x801081B0 */
extern MapItemMarker g_saulKadaRuinsRoom17MapMarkers[4];

/* 0x801081D0 */
extern MapItemMarker g_saulKadaRuinsRoom26MapMarkers[3];

/* 0x801064EC */
AreaSignal g_saulKadaRuinsCAreaSignals[3] = {
    { 0x1670020, 0, 0 },
    { 0x50020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x80106604 */
EntitySpawn g_saulKadaRuinsCArea4BalKaccheAreaTrigger[1] = {
    { ENTITY_ACTIVE, 3, SPAWN_SMALL, 0x00, 0x21, 0, 0, 0, { 3, 0, 0, 0 }, 0, 0, 0, 0 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_c_data[] = {
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCStageAreaUpdates, sizeof(g_saulKadaRuinsCStageAreaUpdates)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsMessageTrigger, sizeof(g_saulKadaRuinsMessageTrigger)},
    {0},
};
