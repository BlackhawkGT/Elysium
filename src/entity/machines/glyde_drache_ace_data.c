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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glyde_drache_ace_data[] = {
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheAceCollisionShape, sizeof(g_glydeDracheAceCollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_glydeDracheNinoRoofStates, sizeof(g_glydeDracheNinoRoofStates)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheAceCollisionShape, sizeof(g_glydeDracheAceCollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_glydeDracheNinoRoofStates, sizeof(g_glydeDracheNinoRoofStates)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheAceCollisionShape, sizeof(g_glydeDracheAceCollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_glydeDracheNinoRoofStates, sizeof(g_glydeDracheNinoRoofStates)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceCollisionShape, sizeof(g_glydeDracheAceCollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceVariant2CollisionShape, sizeof(g_glydeDracheAceVariant2CollisionShape)},
    {"DAT/ST3001T.BIN", (void *)&g_glydeDracheAceVariant2States, sizeof(g_glydeDracheAceVariant2States)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceCollisionShape, sizeof(g_glydeDracheAceCollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceVariant2CollisionShape, sizeof(g_glydeDracheAceVariant2CollisionShape)},
    {"DAT/ST30T.BIN", (void *)&g_glydeDracheAceVariant2States, sizeof(g_glydeDracheAceVariant2States)},
    {0},
};
