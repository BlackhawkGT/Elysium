#include "blitzkrieg.h"
#include "blitzkrieg_states.h"
#include "game_functions.h"
#include "game_globals.h"
#include "handler_tables.h"
#include "scalar_types.h"
#include "state_tables.h"

void Blitzkrieg_Variant1_Init(Actor *self);
void Blitzkrieg_Variant1_RunSceneSteps(Actor *self);
void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_TurnAroundOnCue5(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_FreezeAnimationOnCue6(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_ResumeAnimationOnCue7(Actor *self, EventScene *scene);
void Blitzkrieg_Variant1_WaitForCue8(Actor *self, EventScene *scene);

/* 0x80101204 in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegVariant1States[] = {
    Blitzkrieg_Variant1_Init,
    Blitzkrieg_Variant1_RunSceneSteps,
};

/* 0x8010120C in DAT/ST3C01T.BIN */
ActorSceneFunc g_blitzkriegSceneSteps[] = {
    Teisel_Kimotoma_WaitForCue1,
    Blitzkrieg_Variant1_TurnAroundOnCue5,
    Blitzkrieg_Variant1_FreezeAnimationOnCue6,
    Blitzkrieg_Variant1_ResumeAnimationOnCue7,
    Blitzkrieg_Variant1_WaitForCue8,
    DoNothing,
};

void Blitzkrieg_Init(Actor *self);
void Blitzkrieg_RunSurfaceSteps(Actor *self);
void Blitzkrieg_RunBurrowSteps(Actor *self);
void Blitzkrieg_MarkDefeated(Actor *self);

/* 0x80100CD0 */
ActorFunc g_blitzkriegStates[] = {
    Blitzkrieg_Init,
    Blitzkrieg_RunSurfaceSteps,
    Blitzkrieg_RunBurrowSteps,
    Blitzkrieg_MarkDefeated,
};

/* 0x801017FC */
BlitzkriegData *g_blitzkriegData = 0;

void Blitzkrieg_WaitThenTurn(Actor *self);
void Blitzkrieg_TurnTowardPlayer(Actor *self);
void Blitzkrieg_LaunchTwoMissiles(Actor *self);
void Blitzkrieg_ThrowGoodsAtPlayer(Actor *self);
void Blitzkrieg_Guard(Actor *self);
void Blitzkrieg_Stagger(Actor *self);
void Blitzkrieg_CollapseAndFadeOut(Actor *self);

/* 0x80100CE0 in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegSurfaceSteps[] = {
    Blitzkrieg_WaitThenTurn, Blitzkrieg_TurnTowardPlayer, Blitzkrieg_LaunchTwoMissiles,  Blitzkrieg_ThrowGoodsAtPlayer,
    Blitzkrieg_Guard,        Blitzkrieg_Stagger,          Blitzkrieg_CollapseAndFadeOut,
};

void Blitzkrieg_StartBurrowFight(Actor *self);
void Blitzkrieg_BurrowIntoGround(Actor *self);
void Blitzkrieg_ChasePlayerUnderground(Actor *self);
void Blitzkrieg_SurfaceAndAttack(Actor *self);
void Blitzkrieg_ApproachPlayerPlatform(Actor *self);
void Blitzkrieg_CirclePlayerPlatform(Actor *self);
void Blitzkrieg_MoveToLeapSpot(Actor *self);
void Blitzkrieg_LeapOntoSurface(Actor *self);
void Blitzkrieg_LeapAndDive(Actor *self);
void Blitzkrieg_LeapAndFireMissile(Actor *self);
void Blitzkrieg_TurnTowardPlayerOnSurface(Actor *self);
void Blitzkrieg_BurrowFromSurface(Actor *self);
void Blitzkrieg_ChargeUnderground(Actor *self);
void Blitzkrieg_ExplodeAndFadeToWhite(Actor *self);

/* 0x80100CFC in DAT/ST3C01T.BIN */
ActorFunc g_blitzkriegBurrowSteps[] = {
    Blitzkrieg_StartBurrowFight,   Blitzkrieg_BurrowIntoGround,          Blitzkrieg_ChasePlayerUnderground,
    Blitzkrieg_SurfaceAndAttack,   Blitzkrieg_ApproachPlayerPlatform,    Blitzkrieg_CirclePlayerPlatform,
    Blitzkrieg_MoveToLeapSpot,     Blitzkrieg_LeapOntoSurface,           Blitzkrieg_LeapAndDive,
    Blitzkrieg_LeapAndFireMissile, Blitzkrieg_TurnTowardPlayerOnSurface, Blitzkrieg_BurrowFromSurface,
    Blitzkrieg_ChargeUnderground,  Blitzkrieg_ExplodeAndFadeToWhite,
};

/* 0x801011E8 */
int32_t g_blitzkriegChainParts[4] = {
    4,
    9,
    12,
    14,
};

/* 0x80100DBC */
int32_t g_blitzkriegSideDistance = 64471;

/* 0x80100D4C */
CollisionShape g_blitzkriegLandingCollisionShape = { -255, 255, -315, -155, -255, 255 };

/* 0x80100D58 */
int16_t g_unusedBlitzkriegLandingData[6] = {
    0, 0, 0, -3072, 0, 0,
};

/* 0x80100DB4 */
uint32_t g_blitzkriegSpotDistances[2] = {
    40544,
    30765,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_blitzkrieg_data[] = {
    {"DAT/ST3C01T.BIN", &g_blitzkriegData, sizeof(g_blitzkriegData)},
    {"DAT/ST3CT.BIN", &g_blitzkriegData, sizeof(g_blitzkriegData)},
    {0},
};
