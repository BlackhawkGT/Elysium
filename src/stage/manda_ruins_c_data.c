#include "background_layer_data.h"
#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "callbacks.h"
#include "collision_shape.h"
#include "entity_spawn.h"
#include "flag_names.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "map_render_settings.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "spawn_group_triggers.h"
#include "stage_palette_fades.h"
#include "stage_spawner_data.h"
#include "stage_data.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void UpdateAttachedGlow(Unit *state);
void UpdateBolaShot(SceneObject *self);
void UpdateLobbedShot(SceneObject *self);
void UpdateExplosionBlast_MandaRuinsC(SceneObject *self);
void UpdateTownsperson_FixedMessageNpc(Actor *self);
void UpdateJakko_MandaRuins(Actor *self);
void UpdateGolbesh(Actor *self);
void UpdateTreasureChest(Actor *self);
void UpdateTreasureChest_Tutorial(Actor *self);
void UpdateMimic(Actor *self);
void UpdateMimic_AbandonedMine(Actor *self);
void UpdateTarble(Actor *self);
void UpdatePuurian(Actor *self);
void UpdateGalgalfummi(Actor *self);
void UpdateGalgalfummi_Variant1(Actor *self);
void UpdateGalgalfummi_Variant2(Actor *self);
void UpdateFrongel_Variant1(Actor *self);
void UpdateBalfura(Actor *self);
void UpdateRisingSmoke(Model *self);
void UpdateRaceHourglass(Model *self);
void UpdateGroundShockwave(Model *self);
void UpdateSpinningBladeTrap(Model *self);
void UpdateRuinsElevator(Model *self);
void UpdateGalgalfummiTongue(Model *self);
void UpdateOtomarn(Model *self);
void UpdateRuinsItemPickup(Model *self);
void UpdateFlyingRuinsItem(Model *self);
void MandaRuinsC_UpdateBazookaRocket(SceneObject *self);
void MandaRuinsC_UpdateBazookaRocket2(SceneObject *self);
void UpdateGasCloud(SceneObject *self);
void UpdateMatrixBatteryShell(SceneObject *self);
void UpdateGalgalfummiBubble(SceneObject *self);
void UpdateGolbeshStatusSpray(SceneObject *self);
void UpdateBlastRing(Unit *self);
void UpdateAnimatedSpriteUnit(Unit *state);
void UpdateAnimatedSpriteUnit_Stage00(Unit *state);
void UpdateAnimatedSpriteUnit_KitoVillage(Unit *state);
void UpdateAttachedFlame(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateMandaRuinsCSpawner(SmallEntity *self);
void UpdateGalgalfummiArenaController(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void RunEventScene14(EventScene *scene);

/* 0x801050EC */
ActorFunc g_mandaRuinsCTownspersonSubtypes[] = {
    UpdateTownsperson_FixedMessageNpc,
};

/* 0x801050F0 */
ActorFunc g_mandaRuinsCJakkoSubtypes[] = {
    UpdateJakko_MandaRuins,
};

/* 0x801050F4 */
ActorFunc g_mandaRuinsCGolbeshSubtypes[] = {
    UpdateGolbesh,
};

/* 0x801050F8 */
ActorFunc g_mandaRuinsCTreasureChestSubtypes[] = {
    UpdateTreasureChest,
    UpdateMimic,
};

/* 0x80105100 */
ActorFunc g_mandaRuinsCTarbleSubtypes[] = {
    UpdateTarble,
};

void UpdateBola_MandaRuinsC_Variant1(Actor *self);

/* 0x80105104 */
ActorFunc g_mandaRuinsCBolaSubtypes[] = {
    0,
    UpdateBola_MandaRuinsC_Variant1,
};

/* 0x8010510C */
ActorFunc g_mandaRuinsCGalgalfummiSubtypes[] = {
    UpdateGalgalfummi,
    UpdateGalgalfummi_Variant1,
    UpdateGalgalfummi_Variant2,
};

/* 0x80105118 */
ActorFunc g_mandaRuinsCFrongelSubtypes[] = {
    UpdateFrongel_Variant1,
};

/* 0x8010511C */
ActorFunc g_mandaRuinsCBalfuraSubtypes[] = {
    UpdateBalfura,
};

/* 0x8010522C */
ModelFunc g_mandaRuinsCGroundShockwaveSubtypes[] = {
    UpdateGroundShockwave,
};

/* 0x80105234 */
ModelFunc g_mandaRuinsCSpinningBladeTrapSubtypes[] = {
    UpdateSpinningBladeTrap,
};

/* 0x80105238 */
ModelFunc g_mandaRuinsCRuinsElevatorSubtypes[] = {
    UpdateRuinsElevator,
};

/* 0x8010523C */
ModelFunc g_mandaRuinsCGalgalfummiTongueSubtypes[] = {
    UpdateGalgalfummiTongue,
};

/* 0x80105240 */
ModelFunc g_mandaRuinsCOtomarnSubtypes[] = {
    UpdateOtomarn,
};

/* 0x80105244 */
ModelFunc g_mandaRuinsCItemPickupSubtypes[] = {
    UpdateRuinsItemPickup,
    UpdateFlyingRuinsItem,
};

/* 0x80105350 */
SceneObjectFunc g_mandaRuinsCObjectTypes[] = {
    0,
    0,
    0,
    UpdateExplosionBlast_MandaRuinsC,
    0,
    0,
    0,
    UpdateLobbedShot,
    0,
    0,
    0,
    UpdateGasCloud,
    0,
    0,
    UpdateBolaShot,
    0,
    0,
    0,
    UpdateGalgalfummiBubble,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateGolbeshStatusSpray,
};

/* 0x801053DC */
UnitFunc g_mandaRuinsCUnitTypes[] = {
    0, 0, 0, UpdateBlastRing, 0, 0, UpdateAttachedGlow, 0, 0, 0, 0, 0, 0, 0, 0, 0, UpdateAttachedFlame,
};

/* 0x80105420 */
SmallEntityFunc g_mandaRuinsCSmallTypes[] = {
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
    UpdateMandaRuinsCSpawner,
    0,
    UpdateGalgalfummiArenaController,
    0,
    0,
    0,
    0,
    0,
    0,
    TriggerSpawnGroupWhenPlayerCrosses,
    0,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
};

/* 0x80105984 */
EventSceneStepFunc g_mandaRuinsCEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

void UpdateBola_MandaRuinsC_Variant1(Actor *self);
void UpdateGalgalfummi_Variant1(Actor *self);
void UpdateGalgalfummi_Variant2(Actor *self);
void MandaRuinsCSpawner_Init(SmallEntity *self);
void MandaRuinsCSpawner_RunVariant(SmallEntity *self);
void MandaRuinsCSpawner_SpawnJakkosOnFlags(SmallEntity *self);

/* 0x80106EE8 */
SmallEntityFunc g_mandaRuinsCSpawnerStates[] = {
    MandaRuinsCSpawner_Init,
    MandaRuinsCSpawner_RunVariant,
};

void MandaRuinsCSpawner_SpawnJakkosOnFlags(SmallEntity *self);

/* 0x80106EF0 */
SmallEntityFunc g_mandaRuinsCSpawnerVariants[] = {
    MandaRuinsCSpawner_SpawnJakkosOnFlags,
    DoNothing,
};

void UpdateBouncingDebris(Model *self);
void UpdateSpinningPlatform_Variant1(Model *self);

/* 0x80105228 */
ModelFunc g_mandaRuinsCBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x80105230 */
ModelFunc g_mandaRuinsCSpinningPlatformSubtypes[] = {
    UpdateSpinningPlatform_Variant1,
};

/* 0x801057D4 */
SpawnTrigger g_mandaRuinsCNoSpawnTriggers[1] = {
    { LIST_END },
};

/* clang-format off */
/* 0x801057DC */
SpawnTrigger g_mandaRuinsCArea0SpawnTriggers[3] = {
    { 0, 0, 0, 0,                     8, 1, 1, 2 },
    { 1, 0, 0, SPAWN_TRIGGER_MIRROR, -9, 1, 1, 2 },
    { LIST_END },
};

/* 0x801057F4 */
SpawnTrigger g_mandaRuinsCArea2SpawnTriggers[3] = {
    { 0, 0, 2, 0,  1,  0, 1, 2 },
    { 1, 0, 2, 0, -4, -2, 2, 1 },
    { LIST_END },
};
/* clang-format on */

/* 0x8010580C */
SpawnTrigger *g_mandaRuinsCSpawnTriggers[5] = {
    g_mandaRuinsCArea0SpawnTriggers, g_mandaRuinsCNoSpawnTriggers, g_mandaRuinsCArea2SpawnTriggers,
    g_mandaRuinsCNoSpawnTriggers,    g_mandaRuinsCNoSpawnTriggers,
};

/* 0x801050E8 */
ActorFunc g_mandaRuinsCEmptyActorSubtypes[1] = { 0 };

/* 0x80105120 */
ActorFunc *g_mandaRuinsCActorTypes[] = {
    g_mandaRuinsCEmptyActorSubtypes,
    g_mandaRuinsCTownspersonSubtypes,
    0,
    g_mandaRuinsCJakkoSubtypes,
    g_mandaRuinsCGolbeshSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCTreasureChestSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCTarbleSubtypes,
    0,
    g_mandaRuinsCBolaSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCGalgalfummiSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCFrongelSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCBalfuraSubtypes,
    0,
};

/* 0x80105220 */
ModelFunc g_mandaRuinsCEmptyModelSubtypes[1] = { 0 };

/* 0x80105224 */
ModelFunc g_mandaRuinsCRisingSmokeSubtypes[] = {
    UpdateRisingSmoke,
};

/* 0x8010524C */
ModelFunc *g_mandaRuinsCModelTypes[] = {
    g_mandaRuinsCEmptyModelSubtypes,
    0,
    0,
    g_mandaRuinsCRisingSmokeSubtypes,
    0,
    g_mandaRuinsCBouncingDebrisSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCGroundShockwaveSubtypes,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCSpinningPlatformSubtypes,
    g_mandaRuinsCSpinningBladeTrapSubtypes,
    g_mandaRuinsCRuinsElevatorSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCGalgalfummiTongueSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCOtomarnSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsCItemPickupSubtypes,
};

/* clang-format off */
/* 0x801054B8 */
EntitySpawn g_mandaRuinsCArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 5120, -193,  1024, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,  0x00, 0x19, 0, 0, 0, { 7, 1, 0, 0 }, 5120, -192,  1024, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x00, 0x13, 0, 3, 0, { 1, 3, 0, 0 },    0,    0, -1792,    0 },
    { LIST_END }
};

/* 0x80105508 */
EntitySpawn g_mandaRuinsCArea1Entities[] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER,   0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  1536,  -193,    0, 1024 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,    0x02, 0x0A, 0, 0, 0, { 0, 0, 0, 0 },     0,     0,    0,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x18, 0, 0, 0, { 0, 1, 0, 0 },  -384, -1024, -256,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL,    0x00, 0x18, 0, 0, 0, { 0, 255, 0, 0 }, 960, -1024,  256,    0 },
#if MML2_REGION_JP
    { ENTITY_ACTIVE,                  0, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 4, 0, 0, 0 },     0,     0,    0,    0 },
#endif
    { LIST_END }
};

/* 0x80105580 */
EntitySpawn g_mandaRuinsCArea2Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 },  1536, -193,  512, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 1, 0, { 0, 0, 0, 0 }, -1792, -192,  512,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR,  0x00, 0x15, 0, 2, 0, { 0, 0, 0, 0 }, -1024, -192, 1024,    0 },
    { LIST_END }
};

/* 0x801055D0 */
EntitySpawn g_mandaRuinsCArea3Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -193, 1024,     0 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 3, 0, { MESSAGE_MANDA_RUINS_C_ARE_YOU_READY, 0, 4, 0 }, -768,   -1,    0, 0x59C },
    { LIST_END }
};

/* 0x8010560C */
EntitySpawn g_mandaRuinsCArea4Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -193, 0,  3072 },
    { ENTITY_ACTIVE,                  0, SPAWN_SMALL,  0x02, 0x1B, 0, 0, 0, { MESSAGE_MANDA_RUINS_C_KEY_IN_THIS_ROOM, 0, 4, 0 },    0,    0, 0, 0x59D },
    { LIST_END }
};
/* clang-format on */

/* 0x80105648 */
EntitySpawn *g_mandaRuinsCAreaEntities[] = {
    g_mandaRuinsCArea0Entities, g_mandaRuinsCArea1Entities, g_mandaRuinsCArea2Entities,
    g_mandaRuinsCArea3Entities, g_mandaRuinsCArea4Entities,
};

/* clang-format off */
/* 0x8010565C */
GroupSpawn g_mandaRuinsCSpawnGroup0[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -2560, 64,  1024, 3072, 1 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE,                         0, SPAWN_ACTOR, 0x02, 0x15, 1, 4, 1, { 0, 0, 0, 0 }, -2048, 64, -3200, 2048, 3 },
    { LIST_END }
};

/* 0x801056A4 */
GroupSpawn g_mandaRuinsCSpawnGroup1[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0,  0, 0, { 0, 0, 1, 0 }, 384, -512,  512,    0, STAGE_FLAG_MANDA_RUINS_C_JAKKO_1_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x03, 0,  0, 0, { 0, 1, 1, 0 }, 512, -512, -512,    0, STAGE_FLAG_MANDA_RUINS_C_JAKKO_2_DEFEATED },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x31, 0, 16, 0, { 0, 0, 0, 0 }, 896,   64, -896, 1616, 10 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x31, 0, 16, 0, { 0, 0, 0, 0 }, 896,   64,  896, 3680, 11 },
    { LIST_END }
};

/* 0x8010571C */
GroupSpawn g_mandaRuinsCSpawnGroup2[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -1664, -192, -512, 2048, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -1408, -192, -512, 2048, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 1, 1, 0, { 0, 0, 0, 0 }, -1024, -192,  512,    0, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x15, 1, 1, 0, { 0, 0, 0, 0 }, -1792, -192, 1024,    0, 19 },
    { LIST_END }
};

/* 0x80105794 */
GroupSpawn g_mandaRuinsCSpawnGroup3[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -1536, 64, 1024, 1024, 1 },
    { LIST_END }
};
/* clang-format on */

/* 0x801057C4 */
GroupSpawn *g_mandaRuinsCSpawnGroups[] = {
    g_mandaRuinsCSpawnGroup0,
    g_mandaRuinsCSpawnGroup1,
    g_mandaRuinsCSpawnGroup2,
    g_mandaRuinsCSpawnGroup3,
};

/* clang-format off */
/* 0x80105820 */
AreaDoor g_mandaRuinsCArea0Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x13, 10, { 5120, -192, 1024, 1024 },  { 2560, -193, -1024, 1024 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14,  1, { -4560, -192, 1024, 1024 }, { 2000, -192, 0, 1024 } },
    { LIST_END }
};

/* 0x80105868 */
AreaDoor g_mandaRuinsCArea1Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 0, { 2000, -192, 0, 3072 },  { -4560, -192, 1024, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 2, { -2000, -192, 0, 1024 }, { 2000, -192, 512, 1024 } },
    { LIST_END }
};

/* 0x801058B0 */
AreaDoor g_mandaRuinsCArea2Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 1, { 2000, -192, 512, 3072 },   { -2000, -192, 0, 3072 } },
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 3, { -1536, -192, -816, 0 }, { -2560, -192, 1488, 0 } },
    { LIST_END }
};

/* 0x801058F8 */
AreaDoor g_mandaRuinsCArea3Doors[3] = {
    { 0x00, 0, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 2, { -2560, -192, 1488, 2048 }, { -1536, -192, -816, 2048 } },
    { 0x03, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 4, { 2000, -192, -2048, 3072 }, { -2000, -192, 0, 3072 } },
    { LIST_END }
};

/* 0x80105940 */
AreaDoor g_mandaRuinsCArea4Doors[2] = {
    { 0x03, 3, 0x00, 0, MESSAGE_DOOR_LOCKED, 0x14, 3, { -2000, -192, 0, 1024 }, { 2000, -192, -2048, 1024 } },
    { LIST_END }
};
/* clang-format on */

/* 0x80105970 */
AreaDoor *g_mandaRuinsCAreaDoors[] = {
    g_mandaRuinsCArea0Doors, g_mandaRuinsCArea1Doors, g_mandaRuinsCArea2Doors,
    g_mandaRuinsCArea3Doors, g_mandaRuinsCArea4Doors,
};

/* 0x80105C30 */
PaletteFadeKey g_mandaRuinsCPaletteFade0Keys[3] = {
    { 0xB1, 0x00, 1, 0x00 },
    { 0xFB, 0x00, 30, 0x00 },
    { 0xFC, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80105C3C */
PaletteFadeKey g_mandaRuinsCPaletteFade1Keys[3] = {
    { 0xF2, 0x00, 1, 0x00 },
    { 0xF3, 0x00, 30, 0x00 },
    { 0xF4, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80105C48 */
PaletteFadeKey g_mandaRuinsCPaletteFade2Keys[3] = {
    { 0xF5, 0x00, 1, 0x00 },
    { 0xF6, 0x00, 30, 0x00 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80105C54 */
PaletteFadeKey g_mandaRuinsCPaletteFade3Keys[3] = {
    { 0xF8, 0x00, 1, 0x00 },
    { 0xF9, 0x00, 30, 0x00 },
    { 0xFA, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80105C60 */
PaletteFadeKey g_mandaRuinsCPaletteFade4Keys[3] = {
    { 0x80, 0x00, 1, 0x00 },
    { 0x81, 0x00, 30, 0x00 },
    { 0x82, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80105C6C */
StagePaletteFade g_mandaRuinsCPaletteFades[5] = {
    { g_mandaRuinsCPaletteFade0Keys, 0 }, { g_mandaRuinsCPaletteFade1Keys, 0 }, { g_mandaRuinsCPaletteFade2Keys, 0 },
    { g_mandaRuinsCPaletteFade3Keys, 0 }, { g_mandaRuinsCPaletteFade4Keys, 0 },
};

void MandaRuinsC_UnlockAllDoors(StageEventState *state);
void MandaRuinsC_UnlockAllDoors2(StageEventState *state);
void MandaRuinsC_UnlockAllDoors3(StageEventState *state);
void MandaRuinsC_UnlockAllDoors4(StageEventState *state);
void MandaRuinsC_UnlockAllDoors5(StageEventState *state);

/* 0x80105E78 */
StageAreaUpdate g_mandaRuinsCAreaUpdatesStory5To20[] = {
    MandaRuinsC_UnlockAllDoors,  MandaRuinsC_UnlockAllDoors2, MandaRuinsC_UnlockAllDoors3,
    MandaRuinsC_UnlockAllDoors4, MandaRuinsC_UnlockAllDoors5,
};

extern StageAreaUpdate g_emptyFiveAreaUpdates[];
extern StageAreaUpdate g_mandaRuinsCAreaUpdatesStory4[];

/* 0x80105EA0 */
StageAreaUpdate *g_mandaRuinsCStageAreaEvents[] = {
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_emptyFiveAreaUpdates,
    g_mandaRuinsCAreaUpdatesStory4,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
    g_mandaRuinsCAreaUpdatesStory5To20,
};

/* clang-format off */
/* 0x80105EF4 */
EntitySpawn g_unusedMandaRuinsCSpawn =
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x08, 0x40, 0, 0, 0, { 0, 0, 128, 6 }, 1536, -736, 1024, 512 };
/* clang-format on */

/* 0x8010653C */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x8010679C */
extern const TreasureChestContents *g_treasureChestContents[1];

/* 0x80105490 */
BackgroundLayerSettings **g_mandaRuinsCBackgroundLayers[] = {
    0, 0, 0, 0, 0,
};

/* 0x801054A4 */
uint32_t *g_mandaRuinsCBackdrops[] = {
    0, 0, 0, 0, 0,
};

/* 0x801059C0 */
AreaCamera g_mandaRuinsCAreaCameras[5] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x801059FC */
MapTileTextures g_mandaRuinsCMapTileTextures = {
    { { 0x20, 0x00, 0x3F, 0x00 }, { 0x40, 0x20, 0x5F, 0x20 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 },
      { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 }, { 0x00, 0x00, 0x1F, 0x00 } },
    { { 0x00, 0x00, 0x00, 0x00 }, { 0x08, 0x09, 0x10, 0x11 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 },
      { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x00 } }
};

/* 0x80105AFC */
uint32_t g_mandaRuinsCFogLevels[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7,
};

/* 0x80105B7C */
MapRenderSettings g_mandaRuinsCAreaDrawSettings[5] = {
    { { 0x00, 0x00, 0x00 },
      0,
      1280,
      4,
      1,
      { 1536, 1024, 512 },
      1,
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
      1,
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
      1,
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
      1,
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
      1,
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

#if MML2_REGION_JP
/* 0x80105C94 */
MainDiscSegment g_mandaRuinsCVoiceClips[23] = {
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
/* 0x80105C94 */
MainDiscSegment g_mandaRuinsCVoiceClips[23] = {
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
/* 0x80105D4C */
MainDiscSegment g_mandaRuinsCVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1216 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 738 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 612 } } },  { 15, 0, 0, { { 0x85, 0, 805 } } },
    { 15, 0, 0, { { 0x86, 0, 1158 } } }, { 15, 0, 0, { { 0x87, 0, 519 } } },  { 15, 0, 0, { { 0x88, 0, 200 } } },
    { 15, 0, 0, { { 0x89, 0, 2217 } } }, { 15, 0, 0, { { 0x8A, 0, 618 } } },  { 15, 0, 0, { { 0x8B, 0, 1707 } } },
    { 15, 0, 0, { { 0x8C, 0, 620 } } },  { 15, 0, 0, { { 0x8D, 0, 1485 } } }, { 15, 0, 0, { { 0x8E, 0, 302 } } },
    { 15, 0, 0, { { 0x8F, 0, 623 } } },  { 15, 0, 0, { { 0x90, 0, 816 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 562 } } },  { 15, 0, 0, { { 0x93, 0, 755 } } },  { 15, 0, 0, { { 0x94, 0, 1268 } } },
    { 15, 0, 0, { { 0x95, 0, 213 } } },  { 15, 0, 0, { { 0x96, 0, 534 } } },  { 15, 0, 0, { { 0x97, 0, 631 } } },
    { 15, 0, 0, { { 0x98, 0, 376 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 474 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 444 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 543 } } },
};
#else
/* 0x80105D4C */
MainDiscSegment g_mandaRuinsCVoiceClipsHigh[32] = {
    { 15, 0, 0, { { 0x80, 0, 1248 } } }, { 15, 0, 0, { { 0x81, 0, 513 } } },  { 15, 0, 0, { { 0x82, 0, 642 } } },
    { 15, 0, 0, { { 0x83, 0, 771 } } },  { 15, 0, 0, { { 0x84, 0, 292 } } },  { 15, 0, 0, { { 0x85, 0, 581 } } },
    { 15, 0, 0, { { 0x86, 0, 1062 } } }, { 15, 0, 0, { { 0x87, 0, 487 } } },  { 15, 0, 0, { { 0x88, 0, 168 } } },
    { 15, 0, 0, { { 0x89, 0, 1801 } } }, { 15, 0, 0, { { 0x8A, 0, 586 } } },  { 15, 0, 0, { { 0x8B, 0, 1483 } } },
    { 15, 0, 0, { { 0x8C, 0, 524 } } },  { 15, 0, 0, { { 0x8D, 0, 1197 } } }, { 15, 0, 0, { { 0x8E, 0, 270 } } },
    { 15, 0, 0, { { 0x8F, 0, 367 } } },  { 15, 0, 0, { { 0x90, 0, 784 } } },  { 15, 0, 0, { { 0x91, 0, 273 } } },
    { 15, 0, 0, { { 0x92, 0, 466 } } },  { 15, 0, 0, { { 0x93, 0, 691 } } },  { 15, 0, 0, { { 0x94, 0, 1044 } } },
    { 15, 0, 0, { { 0x95, 0, 277 } } },  { 15, 0, 0, { { 0x96, 0, 406 } } },  { 15, 0, 0, { { 0x97, 0, 407 } } },
    { 15, 0, 0, { { 0x98, 0, 344 } } },  { 15, 0, 0, { { 0x99, 0, 281 } } },  { 15, 0, 0, { { 0x9A, 0, 346 } } },
    { 15, 0, 0, { { 0x9B, 0, 347 } } },  { 15, 0, 0, { { 0x9C, 0, 316 } } },  { 15, 0, 0, { { 0x9D, 0, 317 } } },
    { 15, 0, 0, { { 0x9E, 0, 382 } } },  { 15, 0, 0, { { 0x9F, 0, 447 } } },
};
#endif

/* 0x80105E4C */
AreaSignal g_mandaRuinsCAreaSignals[3] = {
    { 0x3150020, 0, 0 },
    { 0x4150020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* clang-format off */
/* 0x80105F08 */
EntitySpawn g_mandaRuinsCArea3Npc[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x01, 0, 0, 0, { 0, 0, 0, MESSAGE_DATA_MENU }, -2688, -384, -2304, 2048 },
};
/* clang-format on */

/* 0x8010681C */
extern uint8_t g_mimicWakeSteps[8];

/* 0x80106C40 */
extern CollisionCylinder g_doorKeyExtraCollisionShapes[1];

/* 0x80106FD4 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80106FF4 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x8010701C */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x80107044 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x8010706C */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x80106EF8 - where the spawner places Jakkos; row 3 is also read, as the first of B */
SpawnSpot g_mandaRuinsCJakko1Spots[3] = {
    { 384, 0, 512, 0 },
    { 0, 512, 256, 0 },
    { 768, 256, 0, 512 },
};

/* 0x80106F10 */
SpawnSpot g_mandaRuinsCJakko2Spots[3] = {
    { 512, 0, -512, 896 },
    { 0, -896, 512, 0 },
    { -896, 896, 0, -512 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_manda_ruins_c_data[] = {
    {"DAT/ST14T.BIN", (void *)&g_mandaRuinsCStageAreaEvents, sizeof(g_mandaRuinsCStageAreaEvents)},
    {0},
};
