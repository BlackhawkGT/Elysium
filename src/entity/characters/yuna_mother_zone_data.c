#include "scene_actors.h"
#include "callback_adapters.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "state_tables.h"
#include "yuna_after_forbidden_island_scene.h"
#include "yuna_mother_zone.h"
#include "yuna_opening.h"
#include "yuna_sulphur_scene.h"
#include "collision_shape.h"
#include "scalar_types.h"

void Yuna_AfterGeetzBattle_Variant0(Actor *self, EventScene *scene);
void Yuna_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self);
void Yuna_AfterForbiddenIsland_Variant0_TalkOnCue1(Actor *self);
void Yuna_AfterForbiddenIsland_Variant0_LeapOffOnCue2(Actor *self);
void Yuna_AfterForbiddenIsland_Variant0_FlyAwayOnCue3(Actor *self);
void Yuna_FrontOfBase_Variant0(Actor *self, EventScene *scene);

/* 0x800F1E1C */
ActorSceneFunc g_yunaAfterGeetzBattleVariants[] = {
    Yuna_AfterGeetzBattle_Variant0,
};

/* 0x800F3FC4 */
ActorFunc g_yunaAfterForbiddenIslandVariant0SceneSteps[] = {
    Yuna_AfterForbiddenIsland_Variant0_TalkOnCue0,
    Yuna_AfterForbiddenIsland_Variant0_TalkOnCue1,
    Yuna_AfterForbiddenIsland_Variant0_LeapOffOnCue2,
    Yuna_AfterForbiddenIsland_Variant0_FlyAwayOnCue3,
};

/* 0x801033C0 in DAT/ST1F01T.BIN */
ActorSceneFunc g_yunaFrontOfBaseVariants[] = {
    Yuna_FrontOfBase_Variant0,
};

void Yuna_MotherZone_InitAndPlayCue2Motion(Actor *self, EventScene *scene);
void Yuna_MotherZone_PlayCue3Motion(Actor *self, EventScene *scene);
void Yuna_MotherZone_PlayCue4Motion(Actor *self, EventScene *scene);
void Yuna_MotherZone_PlayCue5Motion(Actor *self, EventScene *scene);
void Yuna_MotherZone_PlayCue6Motion(Actor *self, EventScene *scene);
void Yuna_MotherZone_PlayCue7Motion(Actor *self, EventScene *scene);

/* 0x80100EA8 */
ActorSceneFunc g_yunaMotherZoneStates[] = {
    Yuna_MotherZone_InitAndPlayCue2Motion, Yuna_MotherZone_PlayCue3Motion, Yuna_MotherZone_PlayCue4Motion,
    Yuna_MotherZone_PlayCue5Motion,        Yuna_MotherZone_PlayCue6Motion, Yuna_MotherZone_PlayCue7Motion,
};

void Yuna_AfterForbiddenIsland_Init(Actor *self);
void Yuna_OpeningPart2_Variant0(Actor *self, EventScene *scene);
void Yuna_OpeningPart2_Variant1(Actor *self, EventScene *scene);
void Yuna_OpeningPart2_Variant2(Actor *self, struct EventScene *context);
void Yuna_OpeningPart2_Variant3(Actor *self, EventScene *scene);
void Yuna_InitSceneActor(Actor *self, EventScene *scene);

/* 0x800F3FB8 */
ActorFunc g_yunaAfterForbiddenIslandStates[] = {
    Yuna_AfterForbiddenIsland_Init,
    Yuna_AfterForbiddenIsland_RunSceneStep,
    RemoveActorState,
};

/* 0x800F5E08 */
ActorSceneFunc g_yunaOpeningPart2Variants[] = {
    Yuna_OpeningPart2_Variant0,
    Yuna_OpeningPart2_Variant1,
    Yuna_OpeningPart2_Variant2,
    Yuna_OpeningPart2_Variant3,
};

/* 0x800F93E8 */
Handler g_yunaSulphurBottomStates[] = {
    Yuna_InitSceneActor,
    Yuna_PickSceneMotion,
    RemoveActorState,
};

extern ActorFunc g_yunaAfterForbiddenIslandVariant0SceneSteps[];

/* 0x800F3FD4 */
ActorFunc *g_yunaAfterForbiddenIslandSceneSteps[] = {
    g_yunaAfterForbiddenIslandVariant0SceneSteps,
};

/* 0x800F5E18 */
CollisionShape g_yunaOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* Frames 28 to 54 read entries 0 to 26; the last entry is never read. */
#if MML2_REGION_JP
/* 0x800F5EBC */
int16_t g_yunaOpeningPart2HopHeights[28] = {
    -39, -59, -70, -76, -79, -76, -69, -60, -60, -60, -70, -76, -79, -79,
    -74, -67, -56, -45, -45, -45, -57, -62, -64, -61, -51, -37, -19, 28704,
};
#else
/* 0x800F5EBC */
int16_t g_yunaOpeningPart2HopHeights[28] = {
    -39, -59, -70, -76, -79, -76, -69, -60, -60, -60, -70, -76, -79, -79,
    -74, -67, -56, -45, -45, -45, -57, -62, -64, -61, -51, -37, -19, 21043,
};
#endif

/* 0x800F62B8 */
SceneActorData *g_yunaMotionTrack = 0;

/* 0x80100EC0 */
CollisionShape g_yunaMotherZoneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x801033C4 */
CollisionShape g_yunaFrontOfBaseCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_yuna_mother_zone_data[] = {
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2CollisionShape, sizeof(g_yunaOpeningPart2CollisionShape)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2HopHeights, sizeof(g_yunaOpeningPart2HopHeights)},
    {"DAT/ST03T.BIN", (void *)&g_yunaOpeningPart2Variants, sizeof(g_yunaOpeningPart2Variants)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandSceneSteps, sizeof(g_yunaAfterForbiddenIslandSceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandStates, sizeof(g_yunaAfterForbiddenIslandStates)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaAfterForbiddenIslandVariant0SceneSteps, sizeof(g_yunaAfterForbiddenIslandVariant0SceneSteps)},
    {"DAT/ST1CT.BIN", (void *)&g_yunaMotionTrack, sizeof(g_yunaMotionTrack)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseCollisionShape, sizeof(g_yunaFrontOfBaseCollisionShape)},
    {"DAT/ST1F01T.BIN", (void *)&g_yunaFrontOfBaseVariants, sizeof(g_yunaFrontOfBaseVariants)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseCollisionShape, sizeof(g_yunaFrontOfBaseCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_yunaFrontOfBaseVariants, sizeof(g_yunaFrontOfBaseVariants)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseCollisionShape, sizeof(g_yunaFrontOfBaseCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_yunaFrontOfBaseVariants, sizeof(g_yunaFrontOfBaseVariants)},
    {"DAT/ST4BT.BIN", (void *)&g_yunaSulphurBottomStates, sizeof(g_yunaSulphurBottomStates)},
    {"DAT/ST52T.BIN", (void *)&g_yunaAfterGeetzBattleVariants, sizeof(g_yunaAfterGeetzBattleVariants)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneCollisionShape, sizeof(g_yunaMotherZoneCollisionShape)},
    {"DAT/ST5CT.BIN", (void *)&g_yunaMotherZoneStates, sizeof(g_yunaMotherZoneStates)},
    {0},
};
