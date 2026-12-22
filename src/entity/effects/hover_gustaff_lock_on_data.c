#include "colors.h"
#include "handler_tables.h"
#include "hover_gustaff_lock_on.h"
#include "state_tables.h"

void HoverGustaffLockOn_SaulKadaRuins_Init(SceneObject *self);
void HoverGustaffLockOn_SaulKadaRuins_WaitForPlayer(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x80107024 */
SceneObjectFunc g_hoverGustaffLockOnSaulKadaRuinsVariant0States[] = {
    HoverGustaffLockOn_SaulKadaRuins_Init,
    HoverGustaffLockOn_SaulKadaRuins_WaitForPlayer,
    HomingSparkBall_Remove,
};

void HoverGustaffLockOn_SaulKadaRuins_InitHoming(SceneObject *self);
void HoverGustaffLockOn_SaulKadaRuins_HomeInOnPlayer(SceneObject *self);
void HoverGustaffLockOn_DrawNearPlayerForTime(SceneObject *self);
void HoverGustaffLockOn_Remove(SceneObject *self);

/* 0x80107030 */
SceneObjectFunc g_hoverGustaffLockOnSaulKadaRuinsVariant1States[] = {
    HoverGustaffLockOn_SaulKadaRuins_InitHoming,
    HoverGustaffLockOn_SaulKadaRuins_HomeInOnPlayer,
    HoverGustaffLockOn_DrawNearPlayerForTime,
    HoverGustaffLockOn_Remove,
};

/* 0x80107040 */
SceneObjectFunc *g_hoverGustaffLockOnSaulKadaRuinsVariantStates[2] = {
    g_hoverGustaffLockOnSaulKadaRuinsVariant0States,
    g_hoverGustaffLockOnSaulKadaRuinsVariant1States,
};

/* 0x80106FC4 */
ReticlePiece g_hoverGustaffLockOnFlares[8] = {
    { COLOR_NEUTRAL, 0x202020, 44, 48, 0, 16 },  { COLOR_NEUTRAL, 0x202020, 44, 40, 0, 16 },
    { COLOR_NEUTRAL, 0x202020, 44, 48, 16, 32 }, { COLOR_NEUTRAL, 0x202020, 44, 40, 16, 32 },
    { COLOR_NEUTRAL, 0x202020, 44, 48, 32, 48 }, { COLOR_NEUTRAL, 0x202020, 44, 40, 32, 48 },
    { COLOR_NEUTRAL, 0x202020, 44, 48, 48, 64 }, { COLOR_NEUTRAL, 0x202020, 44, 40, 48, 64 },
};
