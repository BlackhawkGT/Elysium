#include "collision_shape.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x801028FC */
CollisionShape g_glydesBaseGateKeyCollisionShape = { -16, 16, -32, 32, -4, 4 };

void GlydesBaseGateKey_Init(Model *self);
void GlydesBaseGateKey_HoverUntilPickedUp(Model *self);

/* 0x80102908 in DAT/ST3001T.BIN */
ModelFunc g_glydesBaseGateKeyStates[] = {
    GlydesBaseGateKey_Init,
    GlydesBaseGateKey_HoverUntilPickedUp,
    RemoveModelState,
};

/* 0x80102914 in DAT/ST3001T.BIN */
uint16_t g_glydeBaseItemFlags[3] = {
    0x3E5,
    0x3E6,
    0x3E7,
};

/* 0x8010291A in DAT/ST3001T.BIN */
/* Unused. The two versions have different values here. */
#if MML2_REGION_JP
uint16_t g_glydeBaseItemFlagsPadding = 0x1040;
#else
uint16_t g_glydeBaseItemFlagsPadding = 0;
#endif
