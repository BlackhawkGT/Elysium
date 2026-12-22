#include "entity.h"
#include "game_functions.h"
#include "johnny_defense_platform_paths.h"
#include "scalar_types.h"
#include "state_tables.h"

void Johnny_AnimateEarlyCues(Actor *self);
void Johnny_AnimateLaterCues(Actor *self);

/* 0x80107228 in DAT/ST1703T.BIN */
ActorFunc g_johnnyCueAnimationSteps[] = {
    Johnny_AnimateEarlyCues,
    Johnny_AnimateLaterCues,
};

void Johnny_WalkInAndStop(Actor *self);
void DoNothingForActor(Actor *self);

/* 0x8010721C in DAT/ST1703T.BIN */
ActorFunc g_johnnyWalkInSteps[] = {
    Johnny_WalkInAndStop,
    DoNothing,
    DoNothingForActor,
};

/* 0x80104CD8 in DAT/ST15T.BIN */
PaddedShortVector g_johnnyDefensePlatformHandHoldPoint = { 0, 150, 40, 0 };

/* 0x80104CE0 */
uint8_t g_unusedJohnnyDefensePlatformWanderTimes[16] = {
    60, 30, 60, 90, 60, 30, 60, 90, 30, 60, 90, 60, 30, 60, 90, 60,
};

/* 0x80104C34 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, z */
int16_t g_johnnyDefensePlatformPathTargets0[3][2] = {
    /* 0 */ { 1696, -2176 },
    /* 1 */ { 1664, 0 },
    /* 2 */ { 1696, 2176 },
};

/* 0x80104C40 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, y, z (16.16) */
EntityPosition g_johnnyDefensePlatformPathPoints0[3] = {
    /* 0 */ { { 134217728 }, { -138412032 }, { -167772160 } },
    /* 1 */ { { 134217728 }, { -138412032 }, { 0 } },
    /* 2 */ { { 134217728 }, { -138412032 }, { 167772160 } },
};

/* 0x80104C64 in DAT/ST15T.BIN and DAT/ST16T.BIN; x, z */
int16_t g_johnnyDefensePlatformPathTargets1[2][2] = {
    /* 0 */ { -2048, 1536 },
    /* 1 */ { -2048, -1536 },
};

/* 0x80104C6C in DAT/ST15T.BIN and DAT/ST16T.BIN; x, y, z (16.16) */
EntityPosition g_johnnyDefensePlatformPathPoints1[2] = {
    /* 0 */ { { -134217728 }, { -142606336 }, { 100663296 } },
    /* 1 */ { { -134217728 }, { -142606336 }, { -100663296 } },
};

/* 0x80104C84 in DAT/ST15T.BIN and DAT/ST16T.BIN */
JohnnyDefensePlatformPath g_johnnyDefensePlatformPaths[2] = {
    { 3, g_johnnyDefensePlatformPathTargets0, g_johnnyDefensePlatformPathPoints0 },
    { 2, g_johnnyDefensePlatformPathTargets1, g_johnnyDefensePlatformPathPoints1 },
};
