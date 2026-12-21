#include "effect_functions.h"
#include "game_functions.h"
#include "glyde_drache_nino_defeat.h"
#include "glyde_drache_nino_states.h"
#include "state_tables.h"
#include "handler_tables.h"
#include "collision_shape.h"

void GlydeDrache_NinoRoof_Init(Model *self);

/* 0x80107858 in DAT/ST1802T.BIN */
ModelFunc g_glydeDracheNinoRoofStates[] = {
    GlydeDrache_NinoRoof_Init,
    GlydeDrache_NinoRoof_Fight,
    GlydeDrache_NinoRoof_SpinAndCrash,
    RemoveModelState,
};

void GlydeDracheAce_Variant2_InitAndRaiseDust(Model *self);
void GlydeDracheAce_Variant2_DescendAndHover(Model *self);

/* 0x80102894 in DAT/ST30T.BIN */
CollisionShape g_glydeDracheAceVariant2CollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};

/* 0x801028AC in DAT/ST3001T.BIN */
ModelFunc g_glydeDracheAceVariant2States[] = {
    GlydeDracheAce_Variant2_InitAndRaiseDust,
    GlydeDracheAce_Variant2_DescendAndHover,
    DoNothing,
    RemoveModelState,
};

/* 0x801078D0 in DAT/ST1802T.BIN */
CollisionShape g_glydeDracheAceCollisionShape[2] = {
    { -128, 128, -240, 240, -250, 250 },
    { -64, 64, -64, 64, -64, 64 },
};
