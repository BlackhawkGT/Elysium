#include "scalar_types.h"
#include "state_tables.h"

/* 0x800F44A8 in DAT/ST24T.BIN */
CollisionCylinder g_servbotSmallExtraShapes[1] = {
    { 0, 0, 0, 64, -160, 64 },
};

/* 0x800F44B4 in DAT/ST24T.BIN */
CollisionCylinder g_servbotLargeExtraShapes[1] = {
    { 0, 0, 0, 128, -128, 128 },
};
