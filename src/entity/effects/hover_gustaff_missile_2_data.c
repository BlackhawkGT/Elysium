#include "hover_gustaff_missile_steps.h"
#include "object_state_dispatch.h"
#include "state_tables.h"
#include "hover_gustaff_missile_draw.h"

void HoverGustaffMissile_SaulKadaRuins_Init(SceneObject *self);
void HomingSparkBall_Remove(SceneObject *self);

/* 0x80106FA0 */
SceneObjectFunc g_hoverGustaffMissileSaulKadaRuinsStates[] = {
    HoverGustaffMissile_SaulKadaRuins_Init,
    HoverGustaffMissile_SaulKadaRuins_RunStep,
    HomingSparkBall_Remove,
};

void HoverGustaffMissile_SaulKadaRuins_WaitThenAppear(SceneObject *self);
void HoverGustaffMissile_SaulKadaRuins_FlyUntilImpact(SceneObject *self);
void HoverGustaffMissile_DrawAndHitSegments(SceneObject *self);

/* 0x80106FAC */
SceneObjectFunc g_hoverGustaffMissileSaulKadaRuinsSteps[] = {
    HoverGustaffMissile_SaulKadaRuins_WaitThenAppear,
    HoverGustaffMissile_SaulKadaRuins_FlyUntilImpact,
    HoverGustaffMissile_DrawAndHitSegments,
};

/* 0x80106F6C */
HoverGustaffMissileFlameDirection g_hoverGustaffMissileFlameDirections[13] = {
    { 0, 0 },    { 14, 0 }, { -18, 3 }, { 2, 20 }, { 0, -19 }, { -12, -9 }, { 12, -13 },
    { -12, 10 }, { 10, 8 }, { 7, 3 },   { -8, 4 }, { 2, 13 },  { 2, -8 },
};
