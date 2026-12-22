#include "area_camera.h"
#include "area_door.h"
#include "area_signal.h"
#include "background_layer_data.h"
#include "entity_spawn.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "main_disc.h"
#include "manda_ruins_b_spawns.h"
#include "manda_ruins_b_steps.h"
#include "manda_ruins_map.h"
#include "manda_ruins_stage.h"
#include "map_render_settings.h"
#include "map_rooms.h"
#include "message_ids.h"
#include "message_trigger_controllers.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_script.h"
#include "stage_data.h"
#include "stage_palette_fades.h"
#include "stage_spawner_data.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "treasure_chest_contents.h"

void DoNothingForSmallEntity(SmallEntity *self);
void RunEventScene14(EventScene *scene);
void MandaRuinsBSpawner_Init(SmallEntity *self);
void MandaRuinsBSpawner_RunVariant(SmallEntity *self);
void MandaRuinsBSpawner_RespawnFrongels(SmallEntity *self);
void MandaRuinsBSpawner_Variant2(SmallEntity *self);

/* 0x80105430 */
SmallEntityFunc g_mandaRuinsBSpawnerStates[] = {
    MandaRuinsBSpawner_Init,
    MandaRuinsBSpawner_RunVariant,
};

/* 0x80105438 */
SmallEntityFunc g_mandaRuinsBSpawnerVariants[] = {
    MandaRuinsBSpawner_RespawnFrongels,
    MandaRuinsBSpawner_Variant1,
    MandaRuinsBSpawner_Variant2,
    DoNothingForSmallEntity,
};

void WaitForPlayerInTriggerAreas(SmallEntity *context);
void MandaRuinsBSpawner_StartTriggerGroup(SmallEntity *self);
void MandaRuinsBSpawner_WaitForPlayerPastX(SmallEntity *self);

/* 0x80105458 */
SmallEntityFunc g_mandaRuinsBSpawnerVariant2Steps[] = {
    WaitForPlayerInTriggerAreas,
    MandaRuinsBSpawner_StartTriggerGroup,
    MandaRuinsBSpawner_WaitForPlayerPastX,
    MandaRuinsBSpawner_SpawnFrongelsAroundPlayer,
    DoNothing,
};

void UpdateBouncingDebris(Model *self);
void UpdateEnergyBallShot(SceneObject *self);
void UpdateExplosivePod(SceneObject *self);
void UpdateBolaShot(SceneObject *self);
void UpdateGolbeshStatusSpray(SceneObject *self);
void UpdateAttachedGlow(Unit *state);
void UpdateEnergyBallBurst(Unit *self);
void UpdateMandaRuinsUnit(Unit *self);
void UpdateAttachedFlame(Unit *self);
void UpdateSightCheck(SmallEntity *self);
void UpdateCrumbleDust_MandaRuinsB(SmallEntity *self);
void UpdateMandaRuinsBSpawner(SmallEntity *self);
void UpdateBolaShotSpinTrail(SmallEntity *self);
void UpdateLockedDoorPaletteFades(SmallEntity *self);
void UpdateHitGroupMuteTimer(SmallEntity *self);
void RunDoorScene6(EventScene *scene);
void UpdateMandaRuinsB_Area0(StageEventState *state);
void UpdateMandaRuinsB_Area1_Story5To20(StageEventState *state);
void UpdateMandaRuinsB_Area2(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest2(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest3(StageEventState *state);
void UpdateMandaRuinsB_Area6(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest4(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest5(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest6(StageEventState *state);
void MandaRuinsB_CheckEventSceneRequest7(StageEventState *state);

/* 0x801035B8 */
ModelFunc g_mandaRuinsBBouncingDebrisSubtypes[] = {
    UpdateBouncingDebris,
};

/* 0x80103630 */
SceneObjectFunc g_mandaRuinsBObjectTypes[] = {
    UpdateEnergyBallShot,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateExplosivePod,
    UpdateBolaShot,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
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

/* 0x801036BC */
UnitFunc g_mandaRuinsBUnitTypes[17] = {
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateAttachedGlow,
    0,
    UpdateEnergyBallBurst,
    0,
    0,
    0,
    UpdateMandaRuinsUnit,
    0,
    0,
    0,
    UpdateAttachedFlame,
};

/* 0x80103700 */
SmallEntityFunc g_mandaRuinsBSmallTypes[] = {
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    UpdateSightCheck,
    0,
    UpdateCrumbleDust_MandaRuinsB,
    UpdateMandaRuinsBSpawner,
    0,
    0,
    0,
    0,
    0,
    UpdateBolaShotSpinTrail,
    0,
    0,
    0,
    0,
    UpdateLockedDoorPaletteFades,
    0,
    0,
    UpdateHitGroupMuteTimer,
    0,
    0,
    UpdateMessageTrigger,
};

/* 0x80104424 */
EventSceneStepFunc g_mandaRuinsBEventScenes[] = {
    0, 0, 0, 0, 0, 0, RunDoorScene6, 0, 0, 0, 0, 0, 0, 0, RunEventScene14,
};

/* 0x80104A50 */
StageAreaUpdate g_mandaRuinsBAreaUpdatesStory5To20[] = {
    UpdateMandaRuinsB_Area0,
    UpdateMandaRuinsB_Area1_Story5To20,
    UpdateMandaRuinsB_Area2,
    MandaRuinsB_CheckEventSceneRequest,
    MandaRuinsB_CheckEventSceneRequest2,
    MandaRuinsB_CheckEventSceneRequest3,
    UpdateMandaRuinsB_Area6,
    MandaRuinsB_CheckEventSceneRequest4,
    MandaRuinsB_CheckEventSceneRequest5,
    MandaRuinsB_CheckEventSceneRequest6,
    MandaRuinsB_CheckEventSceneRequest7,
};

/* clang-format off */
/* 0x8010400C */
SpawnTrigger g_mandaRuinsBArea0SpawnTriggers[4] = {
    { LIST_END },
    { 0, 0, 0, 0, -4, -4, 2, 1 },
    { 1, 0, 0, 0,  2,  2, 2, 1 },
    { LIST_END },
};

/* 0x8010402C */
SpawnTrigger g_mandaRuinsBArea2SpawnTriggers[7] = {
    { 0, 0, 5, 0,                    -7,  0, 1, 2 },
    { 1, 0, 5, 0,                     6,  0, 1, 2 },
    { 2, 0, 5, 0,                    -2, -1, 2, 1 },
    { LIST_END },
    { 0, 0, 1, 0,                     4, -3, 2, 1 },
    { 1, 0, 1, SPAWN_TRIGGER_MIRROR, -4,  3, 1, 2 },
    { LIST_END },
};

/* 0x80104064 */
SpawnTrigger g_mandaRuinsBArea6SpawnTriggers[4] = {
    { 0, 0, 2, 0,  2, -7, 1, 2 },
    { 1, 0, 2, 0,  2,  5, 1, 2 },
    { 2, 0, 2, 0, -3, -1, 1, 2 },
    { LIST_END },
};

/* 0x80104084 */
SpawnTrigger g_mandaRuinsBArea8SpawnTriggers[6] = {
    { 0, 0, 8, 0,                    -4, -1, 1, 2 },
    { 1, 0, 8, SPAWN_TRIGGER_MIRROR,  3, -1, 1, 2 },
    { LIST_END },
    { 0, 0, 5, 0,                    -4, -1, 1, 2 },
    { 1, 0, 5, 0,                     1, -1, 1, 2 },
    { LIST_END },
};
/* clang-format on */

/* 0x801040B4 */
SpawnTrigger *g_mandaRuinsBSpawnTriggers[11] = {
    g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea2SpawnTriggers,
    g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea0SpawnTriggers,
    g_mandaRuinsBArea6SpawnTriggers, g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea8SpawnTriggers,
    g_mandaRuinsBArea0SpawnTriggers, g_mandaRuinsBArea0SpawnTriggers,
};

/* 0x801034BC */
ActorFunc g_mandaRuinsBEmptyActorSubtypes[1] = { 0 };

extern ActorFunc g_mandaRuinsAGolbeshSubtypes[];
extern ActorFunc g_mandaRuinsBTreasureChestSubtypes[];
extern ActorFunc g_mandaRuinsAKuruguruSubtypes[];
extern ActorFunc g_mandaRuinsBSpinningArmTrapSubtypes[];
extern ActorFunc g_mandaRuinsATarbleSubtypes[];
extern ActorFunc g_mandaRuinsBBolaSubtypes[];
extern ActorFunc g_mandaRuinsBPuurianSubtypes[];
extern ActorFunc g_mandaRuinsBFrongelSubtypes[];

/* 0x801034EC */
ActorFunc *g_mandaRuinsBActorTypes[] = {
    g_mandaRuinsBEmptyActorSubtypes,
    0,
    0,
    0,
    g_mandaRuinsAGolbeshSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsBTreasureChestSubtypes,
    0,
    0,
    0,
    g_mandaRuinsAKuruguruSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsBSpinningArmTrapSubtypes,
    0,
    g_mandaRuinsATarbleSubtypes,
    0,
    g_mandaRuinsBBolaSubtypes,
    0,
    g_mandaRuinsBPuurianSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsBFrongelSubtypes,
};

/* 0x801035B4 */
ModelFunc g_mandaRuinsBEmptyModelSubtypes[1] = { 0 };

extern ModelFunc g_mandaRuinsBSpinningPlatformSubtypes[];
extern ModelFunc g_mandaRuinsBModelType18Subtypes[];
extern ModelFunc g_mandaRuinsAModelType19Subtypes[];

/* 0x801035C8 */
ModelFunc *g_mandaRuinsBModelTypes[] = {
    g_mandaRuinsBEmptyModelSubtypes,
    0,
    0,
    0,
    0,
    g_mandaRuinsBBouncingDebrisSubtypes,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    g_mandaRuinsBSpinningPlatformSubtypes,
    g_mandaRuinsBModelType18Subtypes,
    g_mandaRuinsAModelType19Subtypes,
};

/* 0x801037C8 */
EntitySpawn g_mandaRuinsBArea0Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -2560, -193, -4608, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 8, 1, 0, 0 }, -2560, -192, -4608, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 1, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80103818 */
EntitySpawn g_mandaRuinsBArea1Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -512, -193, 512, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 3, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* clang-format off */
/* 0x80103854 */
EntitySpawn g_mandaRuinsBArea2Entities[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -3072, -193, 512, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, -1024, -384, 960, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, -1024, -384, 128, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, 1024, -384, 960, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 0, 0, 0, 0 }, 1664, -384, 128, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, 2304, -384, 880, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 8, 0, { MESSAGE_MANDA_RUINS_B_HIDDEN_PASSAGE, 0, 4, 0 }, -512, 17, 0, 0x592 },
    { LIST_END },
};
/* clang-format on */

/* 0x801038F4 */
EntitySpawn g_mandaRuinsBArea3Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -193, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 25, 0, { 0, 0, 0, 0 }, 1152, -193, -384, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 26, 0, { 0, 0, 0, 0 }, -1152, -193, -384, 64512 },
    { LIST_END },
};

/* clang-format off */
/* 0x80103944 */
EntitySpawn g_mandaRuinsBArea4Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1280, -193, -512, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x20, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -1024, -512, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 4, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 0, 0, { MESSAGE_MANDA_RUINS_B_TRAP_UNBREAKABLE, 0, 4, 0 }, 0, 0, 0, 0x593 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x02, 0x1B, 0, 7, 0, { MESSAGE_MANDA_RUINS_B_ROOM_FULL_OF_ENERGY, 0, 4, 0 }, 1462, -1, -1, 0x59A },
    { LIST_END },
};
/* clang-format on */

/* 0x801039BC */
EntitySpawn g_mandaRuinsBArea5Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -193, -1024, 2048 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 5, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x801039F8 */
EntitySpawn g_mandaRuinsBArea6Entities[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 1024, -193, -3072, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 0, 0, 0, 0 }, -384, -384, -1024, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, 384, -384, -1344, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 0, 0, 0, 0 }, -384, -384, 1344, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x26, 0, 0, 0, { 1, 0, 0, 0 }, 384, -384, 2240, 1024 },
    { LIST_END },
};

/* 0x80103A70 */
EntitySpawn g_mandaRuinsBArea7Entities[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 0, -193, 0, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 28, 0, { 0, 0, 0, 0 }, -896, -193, -640, 64512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 27, 0, { 0, 0, 0, 0 }, -896, -193, 0, 64512 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 29, 0, { 0, 0, 0, 0 }, -896, -193, 640, 64512 },
    { LIST_END },
};

/* 0x80103AD4 */
EntitySpawn g_mandaRuinsBArea8Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1536, -193, 0, 3072 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 30, 0, { 0, 0, 0, 0 }, -512, -193, -896, 2048 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 31, 0, { 0, 0, 0, 0 }, -512, -193, 1024, 0 },
    { LIST_END },
};

/* 0x80103B24 */
EntitySpawn g_mandaRuinsBArea9Entities[3] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, -1024, -193, 0, 3072 },
    { ENTITY_ACTIVE, 0, SPAWN_SMALL, 0x00, 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
    { LIST_END },
};

/* 0x80103B60 */
EntitySpawn g_mandaRuinsBArea10Entities[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_PLAYER, 0x01, 0x00, 0, 0, 0, { 0, 0, 0, 0 }, 2560, -193, -1024, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x00, 0x19, 0, 0, 0, { 6, 0, 0, 0 }, 2560, -192, -1024, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x15, 0, 32, 0, { 0, 0, 0, 0 }, 512, 64, 896, 0 },
    { LIST_END },
};

/* 0x80103BB0 */
EntitySpawn *g_mandaRuinsBAreaEntities[] = {
    g_mandaRuinsBArea0Entities, g_mandaRuinsBArea1Entities, g_mandaRuinsBArea2Entities,  g_mandaRuinsBArea3Entities,
    g_mandaRuinsBArea4Entities, g_mandaRuinsBArea5Entities, g_mandaRuinsBArea6Entities,  g_mandaRuinsBArea7Entities,
    g_mandaRuinsBArea8Entities, g_mandaRuinsBArea9Entities, g_mandaRuinsBArea10Entities,
};

/* clang-format off */
/* 0x80103BDC */
GroupSpawn g_mandaRuinsBSpawnGroup0[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, -512, -192, -768, 2064, 16 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 128, -192, -1536, 2000, 17 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, -256, -192, -1280, 1760, 18 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 256, -192, -896, 2064, 19 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 640, -192, -1280, 1536, 20 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80103C6C */
GroupSpawn g_mandaRuinsBSpawnGroup1[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, 2944, -320, -256, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 32, 0 }, 2176, -320, 768, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, 1952, -320, 1792, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 33, 0 }, 64, -320, 2304, 3072, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 2, 0, 0, 0 }, 768, -192, 1792, 1024, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -384, -192, 1920, 3072, 34 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, -384, -192, 2432, 3072, 35 },
    { LIST_END },
};
/* clang-format on */

/* 0x80103D2C */
GroupSpawn g_mandaRuinsBSpawnGroup2[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 98, 0, { 0, 0, 0, 0 }, -128, 64, 2432, 0, 41 },
    { LIST_END },
};

/* clang-format off */
/* 0x80103D5C */
GroupSpawn g_mandaRuinsBSpawnGroup3[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, 1280, -192, 0, 1024, 56 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80103D8C */
GroupSpawn g_mandaRuinsBSpawnGroup4[8] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x04, 0, 1, 0, { 0, 0, 0, 0 }, 1280, -192, 0, 1024, 56 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, 768, -192, 512, 384, 57 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, 256, -192, -896, 63168, 58 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, -384, -192, 896, 65280, 59 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, 1152, -192, -640, 1360, 60 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, 384, -192, 896, 1232, 61 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 16, 0, { 0, 0, 0, 0 }, 640, -192, -256, 1872, 62 },
    { LIST_END },
};
/* clang-format on */

/* 0x80103E4C */
GroupSpawn g_mandaRuinsBSpawnGroup5[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x31, 1, 65, 0, { 18, 0, 0, 0 }, 2304, 64, 512, 1024, 40 },
    { LIST_END },
};

/* 0x80103E7C */
GroupSpawn g_mandaRuinsBSpawnGroup7[6] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_MODEL, 0x02, 0x17, 0, 2, 0, { 4, 0, 0, 0 }, 768, -192, -512, 1024, 25 },
    { ENTITY_ACTIVE, 0, SPAWN_COMMON_UNIT, 0x02, 0x02, 0, 0, 0, { 4, 0, 0, 0 }, 0, 0, 0, 0, 0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -640, 64, -1408, 2464, 26 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 256, 64, -1280, 1616, 27 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -256, 64, 384, 65168, 28 },
    { LIST_END },
};

/* clang-format off */
/* 0x80103F0C */
GroupSpawn g_mandaRuinsBSpawnGroup8[5] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, -896, 1024, 48 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, -256, 1024, 49 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, 384, 1024, 50 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x22, 0, 0, 0, { 0, 0, 0, 0 }, 0, -192, 1024, 1024, 51 },
    { LIST_END },
};
/* clang-format on */

/* clang-format off */
/* 0x80103F84 */
GroupSpawn g_mandaRuinsBSpawnGroup9[4] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 2304, -192, 256, 0, 36 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, 2432, -192, 2304, 16, 37 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, SPAWN_TURNS_WHEN_MIRRORED, SPAWN_ACTOR, 0x02, 0x19, 0, 0, 0, { 0, 0, 0, 0 }, -512, -192, 2048, 64512, 38 },
    { LIST_END },
};
/* clang-format on */

/* 0x80103FE4 */
GroupSpawn *g_mandaRuinsBSpawnGroups[] = {
    g_mandaRuinsBSpawnGroup0, g_mandaRuinsBSpawnGroup1, g_mandaRuinsBSpawnGroup2,     g_mandaRuinsBSpawnGroup3,
    g_mandaRuinsBSpawnGroup4, g_mandaRuinsBSpawnGroup5, &g_mandaRuinsBSpawnGroup7[2], g_mandaRuinsBSpawnGroup7,
    g_mandaRuinsBSpawnGroup8, g_mandaRuinsBSpawnGroup9,
};

/* 0x801040E0 */
AreaDoor g_mandaRuinsBArea0Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 1, { 2560, -192, 3120, 0 }, { -512, -192, 976, 0 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 18, 1, { -2560, -192, -4608, 2048 }, { -3584, -193, -6144, 2048 } },
    { LIST_END },
};

/* 0x80104128 */
AreaDoor g_mandaRuinsBArea1Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 0, { -512, -192, 976, 2048 }, { 2560, -192, 3120, 2048 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 2, { 976, -192, -512, 3072 }, { -3536, -192, 512, 3072 } },
    { LIST_END },
};

/* 0x80104170 */
AreaDoor g_mandaRuinsBArea2Doors[4] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 1, { -3536, -192, 512, 1024 }, { 976, -192, -512, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 3, { 0, 64, -976, 0 }, { 0, -192, 304, 0 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 4, { 3536, -192, 512, 3072 }, { -1488, -192, -512, 3072 } },
    { LIST_END },
};

/* 0x801041D0 */
AreaDoor g_mandaRuinsBArea3Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 2, { 0, -192, 304, 2048 }, { 0, 64, -976, 2048 } },
    { LIST_END },
};

/* 0x80104200 */
AreaDoor g_mandaRuinsBArea4Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 2, { -1488, -192, -512, 1024 }, { 3536, -192, 512, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 5, { 1024, -192, 976, 2048 }, { 2560, -192, -1488, 2048 } },
    { LIST_END },
};

/* 0x80104248 */
AreaDoor g_mandaRuinsBArea5Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 4, { 2560, -192, -1488, 0 }, { 1024, -192, 976, 0 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 18, 0, { -2000, -192, 2048, 1024 }, { 2512, -2064, 0, 1024 } },
    { LIST_END },
};

/* 0x80104290 */
AreaDoor g_mandaRuinsBArea6Doors[4] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 18, 0, { 1488, -192, -3072, 3072 }, { -2512, -2064, 0, 3072 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 7, { -1488, 64, 0, 1024 }, { 304, -192, 0, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 8, { 1488, -192, 3072, 3072 }, { -1840, -192, 0, 3072 } },
    { LIST_END },
};

/* 0x801042F0 */
AreaDoor g_mandaRuinsBArea7Doors[2] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 6, { 304, -192, 0, 3072 }, { -1488, 64, 0, 3072 } },
    { LIST_END },
};

/* 0x80104320 */
AreaDoor g_mandaRuinsBArea8Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 6, { -1840, -192, 0, 1024 }, { 1488, -192, 3072, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 9, { 2000, -192, 0, 3072 }, { -1488, -192, 0, 3072 } },
    { LIST_END },
};

/* 0x80104368 */
AreaDoor g_mandaRuinsBArea9Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 8, { -1488, -192, 0, 1024 }, { 2000, -192, 0, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 10, { 1488, -192, 0, 3072 }, { -2000, -192, -1024, 3072 } },
    { LIST_END },
};

/* 0x801043B0 */
AreaDoor g_mandaRuinsBArea10Doors[3] = {
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 19, 9, { -2000, -192, -1024, 1024 }, { 1488, -192, 0, 1024 } },
    { 0, 0, 0, 0, MESSAGE_DOOR_LOCKED, 20, 0, { 2560, -192, -1024, 1024 }, { 5120, -193, 1024, 1024 } },
    { LIST_END },
};

/* 0x801043F8 */
AreaDoor *g_mandaRuinsBAreaDoors[] = {
    g_mandaRuinsBArea0Doors, g_mandaRuinsBArea1Doors, g_mandaRuinsBArea2Doors,  g_mandaRuinsBArea3Doors,
    g_mandaRuinsBArea4Doors, g_mandaRuinsBArea5Doors, g_mandaRuinsBArea6Doors,  g_mandaRuinsBArea7Doors,
    g_mandaRuinsBArea8Doors, g_mandaRuinsBArea9Doors, g_mandaRuinsBArea10Doors,
};

extern StageAreaUpdate g_mandaRuinsBAreaUpdatesStory0To3[];
extern StageAreaUpdate g_mandaRuinsBAreaUpdatesStory4[];

/* 0x80104AA8 */
StageAreaUpdate *g_mandaRuinsBAreaUpdates[] = {
    g_mandaRuinsBAreaUpdatesStory0To3,  g_mandaRuinsBAreaUpdatesStory0To3,  g_mandaRuinsBAreaUpdatesStory0To3,
    g_mandaRuinsBAreaUpdatesStory0To3,  g_mandaRuinsBAreaUpdatesStory4,     g_mandaRuinsBAreaUpdatesStory5To20,
    g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20,
    g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20,
    g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20,
    g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20,
    g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20, g_mandaRuinsBAreaUpdatesStory5To20,
};

/* 0x80104BA0 */
extern TreasureChestContents g_treasureChestContents0[76];

/* 0x80104E00 */
extern const TreasureChestContents *g_treasureChestContents[1];

void BolaShared_DefeatAndVanish(Actor *self);

/* 0x80104FCC */
extern ActorFunc g_bolaDefeatUpdates[];

/* 0x80105984 */
extern MapItemMarker g_mandaRuinsNoMapMarkers[1];

/* 0x8010598C */
extern MapItemMarker g_mandaRuinsRoom5MapMarkers[2];

/* 0x8010599C */
extern MapItemMarker g_mandaRuinsRoom9MapMarkers[3];

/* 0x801059B4 */
extern MapItemMarker g_mandaRuinsRoom13MapMarkers[4];

/* 0x801059D4 */
extern MapItemMarker g_mandaRuinsRoom14MapMarkers[3];

/* 0x801059EC */
extern MapItemMarker g_mandaRuinsRoom16MapMarkers[2];

/* 0x801059FC */
extern MapItemMarker g_mandaRuinsRoom19MapMarkers[3];

/* 0x80105A14 */
extern MapItemMarker *g_mandaRuinsMapMarkers[];

/* 0x801047F0 */
PaletteFadeKey g_mandaRuinsBPaletteFade0Keys[3] = {
    { 0xB1, 0x00, 1, 0x00 },
    { 0xFB, 0x00, 30, 0x00 },
    { 0xFC, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x801047FC */
PaletteFadeKey g_mandaRuinsBPaletteFade1Keys[3] = {
    { 0xF2, 0x00, 1, 0x00 },
    { 0xF3, 0x00, 30, 0x00 },
    { 0xF4, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80104808 */
PaletteFadeKey g_mandaRuinsBPaletteFade2Keys[3] = {
    { 0xF5, 0x00, 1, 0x00 },
    { 0xF6, 0x00, 30, 0x00 },
    { 0xF7, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80104814 */
PaletteFadeKey g_mandaRuinsBPaletteFade3Keys[3] = {
    { 0xF8, 0x00, 1, 0x00 },
    { 0xF9, 0x00, 30, 0x00 },
    { 0xFA, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x80104820 */
PaletteFadeKey g_mandaRuinsBPaletteFade4Keys[3] = {
    { 0x80, 0x00, 1, 0x00 },
    { 0x81, 0x00, 30, 0x00 },
    { 0x82, 0x00, 30, PALETTE_FADE_JUMP | 1 },
};

/* 0x8010482C */
StagePaletteFade g_mandaRuinsBPaletteFades[5] = {
    { g_mandaRuinsBPaletteFade0Keys, 0 }, { g_mandaRuinsBPaletteFade1Keys, 0 }, { g_mandaRuinsBPaletteFade2Keys, 0 },
    { g_mandaRuinsBPaletteFade3Keys, 0 }, { g_mandaRuinsBPaletteFade4Keys, 0 },
};

/* 0x80103770 */
BackgroundLayerSettings **g_mandaRuinsBBackgroundLayers[11] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x8010379C */
uint32_t *g_mandaRuinsBBackdrops[11] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

/* 0x80104460 */
AreaCamera g_mandaRuinsBAreaCameras[11] = {
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
    { 0, 0, 160, 192, 2048, 80, 0 }, { 0, 0, 160, 192, 2048, 80, 0 },
};

/* 0x801044E4 */
MapTileTextures g_mandaRuinsBMapTileTextures = {
    { { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 },
      { 0, 0, 0x1F, 0 }, { 0, 0, 0x1F, 0 } },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 },
      { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } }
};

/* 0x801045E4 */
uint32_t g_mandaRuinsBFogLevels[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 2, 2, 2,
                                        3, 3, 4, 4, 5, 5, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7 };

/* 0x80104664 */
MapRenderSettings g_mandaRuinsBAreaDrawSettings[11] = {
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 129, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
    { { 0, 0, 0 }, 0, 1280, 4, 1, { 1536, 1024, 512 }, 1, { 3584, 1792, 896 }, 0, 1, 0, 0, 1024, 1024, 1280, 384 },
};

#if MML2_REGION_JP
/* 0x80104854 */
MainDiscSegment g_mandaRuinsBVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },         { 14, 0, 4696, { { 0, 0, 7352 } } },
    { 14, 0, 0, { { 0x01, 0, 2089 } } },      { 14, 0, 2088, { { 0x01, 0, 5929 } } },
    { 14, 0, 5928, { { 0x01, 0, 13201 } } },  { 14, 0, 13200, { { 0x01, 0, 21289 } } },
    { 14, 0, 0, { { 0x02, 0, 22906 } } },     { 14, 0, 0, { { 0x03, 0, 15275 } } },
    { 14, 0, 15272, { { 0x03, 0, 16259 } } }, { 14, 0, 0, { { 0x04, 0, 10052 } } },
    { 14, 0, 10048, { { 0x04, 0, 19692 } } }, { 14, 0, 0, { { 0x05, 0, 8133 } } },
    { 14, 0, 8128, { { 0x05, 0, 12301 } } },  { 14, 0, 0, { { 0x06, 0, 27438 } } },
    { 14, 0, 0, { { 0x07, 0, 7927 } } },      { 14, 0, 7920, { { 0x07, 0, 9127 } } },
    { 14, 0, 9120, { { 0x07, 0, 10031 } } },  { 14, 0, 10024, { { 0x07, 0, 13135 } } },
    { 14, 0, 13128, { { 0x07, 0, 14775 } } }, { 14, 0, 14768, { { 0x07, 0, 17879 } } },
    { 14, 0, 17872, { { 0x07, 0, 22535 } } }, { 14, 0, 22528, { { 0x07, 0, 25519 } } },
    { 14, 0, 25512, { { 0x07, 0, 26343 } } },
};
#else
/* 0x80104868 */
MainDiscSegment g_mandaRuinsBVoiceClips[23] = {
    { 14, 0, 0, { { 0, 0, 4696 } } },         { 14, 0, 4696, { { 0, 0, 7432 } } },
    { 14, 0, 0, { { 0x01, 0, 2089 } } },      { 14, 0, 2088, { { 0x01, 0, 5929 } } },
    { 14, 0, 5928, { { 0x01, 0, 13201 } } },  { 14, 0, 13200, { { 0x01, 0, 21289 } } },
    { 14, 0, 0, { { 0x02, 0, 22906 } } },     { 14, 0, 0, { { 0x03, 0, 15275 } } },
    { 14, 0, 15272, { { 0x03, 0, 16259 } } }, { 14, 0, 0, { { 0x04, 0, 10052 } } },
    { 14, 0, 10048, { { 0x04, 0, 19692 } } }, { 14, 0, 0, { { 0x05, 0, 8133 } } },
    { 14, 0, 8128, { { 0x05, 0, 12301 } } },  { 14, 0, 0, { { 0x06, 0, 27438 } } },
    { 14, 0, 0, { { 0x07, 0, 7927 } } },      { 14, 0, 7920, { { 0x07, 0, 9127 } } },
    { 14, 0, 9120, { { 0x07, 0, 10031 } } },  { 14, 0, 10024, { { 0x07, 0, 13135 } } },
    { 14, 0, 13128, { { 0x07, 0, 14775 } } }, { 14, 0, 14768, { { 0x07, 0, 17879 } } },
    { 14, 0, 17872, { { 0x07, 0, 22535 } } }, { 14, 0, 22528, { { 0x07, 0, 25519 } } },
    { 14, 0, 25512, { { 0x07, 0, 26343 } } },
};
#endif

#if MML2_REGION_JP
/* 0x8010490C */
MainDiscSegment g_mandaRuinsBVoiceClipsHigh[32] = {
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
/* 0x80104920 */
MainDiscSegment g_mandaRuinsBVoiceClipsHigh[32] = {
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

/* 0x80104A0C */
AreaSignal g_mandaRuinsBAreaSignals[3] = {
    { 0x240020, 0, 0 },
    { 0x310020, 0, 0 },
    { 0xFFFF, 0, 0 },
};

/* 0x801053B8 */
int16_t g_mandaRuinsBFrongelSpots[1][4][2] = {
    { { 0, 0 }, { 0, -1024 }, { -1024, 0 }, { -1024, -1024 } },
};

/* 0x80105418 */
AreaZone g_mandaRuinsBTriggerArea0[3] = {
    { 0x50000, -3, -1, 1, 2 },
    { 0x50001, 2, -1, 1, 2 },
    { 255, 0, 0, 0, 0 },
};

/* 0x80105448 */
uint8_t g_mandaRuinsBSpawnDelays[16] = { 8, 4, 8, 12, 4, 8, 4, 8, 4, 4, 12, 8, 4, 8, 4, 8 };

/* 0x80105534 */
extern signed char g_areaTransitionSceneDirections[8];

/* 0x80105554 */
extern SceneWord g_eventScene14CameraScript0[10];

/* 0x8010557C */
extern SceneWord g_eventScene14CameraScript1[10];

/* 0x801055A4 */
extern SceneWord g_eventScene14CameraScript2[10];

/* 0x801055CC */
extern SceneWord g_eventScene14CameraScript3[10];

/* 0x800F0FD8 */
EntitySpawn g_calincaRollSettings = {
    ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02, 0x60, 0, 0, 0, { 0, 0, 0, 0 }, -11008, -1078, -4400, 0
};

/* 0x8010546C */
int16_t g_mandaRuinsBSpawnDistances[16] = {
    16384, 12288, 16384, 16384, 8192, 12288, 16384, 12288, 12288, 16384, 16384, 12288, 12288, 16384, 12288, 16384,
};

/* 0x801053C8 */
FrongelPairSpawn g_mandaRuinsBFrongelPairs[2] = {
    { -2688, -192, -1024, 0, 128, 0, 13, 0x00, 1, 2 },
    { -640, -192, 3712, 0, 0, -128, 15, 0x00, 3, 4 },
};

/* 0x801053E8 */
FrongelPairSpawn g_mandaRuinsBFrongelPairsLater[3] = {
    { -2688, -192, -1024, 0, 128, 0, 13, 0x00, 1, 2 },
    { -640, -192, 3712, 0, 0, -128, 15, 0x10, 3, 4 },
    { 2688, -192, 3328, 2048, 0, -128, 4, 0x10, 5, 6 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_manda_ruins_b_data[] = {
    {"DAT/ST13T.BIN", &g_mandaRuinsBAreaSignals, sizeof(g_mandaRuinsBAreaSignals)},
    {0},
};
