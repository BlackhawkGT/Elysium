#include "appo_and_dah.h"
#include "scalar_types.h"
#include "state_tables.h"

/* 0x801034F8 */
AppoAndDahEscortRoutePoint g_appoAndDahEscortRoute[14] = {
    { { -4408, -4264 }, { -1824, -1704 }, 3, { 1, 4, 3, 2, 0 } },
    { { -3080, -3000 }, { -184, -378 }, 3, { 2, 4, 5, 3, 0 } },
    { { -2201, -1679 }, { -2260, -1229 }, 3, { 3, 6, 8, 4, 0 } },
    { { -2086, -3056 }, { -3981, -3984 }, 3, { 6, 5, 7, 2, 0 } },
    { { -1051, -1017 }, { 885, 715 }, 1, { 5, 6, 0, 0, 0 } },
    { { -723, -1015 }, { 1420, 543 }, 1, { 7, 9, 0, 0, 0 } },
    { { -2144, -458 }, { -2183, -4979 }, 1, { 7, 8, 0, 0, 0 } },
    { { 468, -498 }, { -1084, -1766 }, 0, { 9, 0, 0, 0, 0 } },
    { { 1181, 2883 }, { -3351, -3837 }, 0, { 7, 0, 0, 0, 0 } },
    { { 1414, 1645 }, { 627, -495 }, 0, { 10, 0, 0, 0, 0 } },
    { { 2048, 3768 }, { 1904, 608 }, 0, { 11, 0, 0, 0, 0 } },
    { { 5120, 5120 }, { -116, -116 }, 0, { 0, 0, 0, 0, 0 } },
    /* These two spots are not on the route. They are where the two wait at the goal and where they end up. */
    { { 5520, 5232 }, { -116, -116 }, 0, { 0, 0, 0, 0, 0 } },
    { { 5400, 5319 }, { -48, -48 }, 0, { 0, 0, 0, 0, 0 } },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_appo_and_dah_front_of_base_4_data[] = {
    {"DAT/ST1F01T.BIN", (void *)&g_appoAndDahEscortRoute, sizeof(g_appoAndDahEscortRoute)},
    {"DAT/ST1F02T.BIN", (void *)&g_appoAndDahEscortRoute, sizeof(g_appoAndDahEscortRoute)},
    {"DAT/ST1FT.BIN", (void *)&g_appoAndDahEscortRoute, sizeof(g_appoAndDahEscortRoute)},
    {0},
};
