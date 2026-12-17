#include "render_data.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x80078F30 */
WipeRect g_screenWipeRects[2] = {
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
};
