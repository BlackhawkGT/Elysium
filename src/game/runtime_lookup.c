#include "auto_nav_functions.h"
#include "auto_nav.h"
#include "game_bin_flags.h"
#include "game_functions.h"
#include "game_runtime_records.h"

/* 0x800C2CDC */
int GetAutoNavState(void)
{
    AutoNav *autoNav = &g_autoNav;
    uint8_t flags = autoNav->routeState.bytes.flags;
    if (flags & AUTO_NAV_NO_AREA_ROUTE) {
        return 3;
    }
    if (autoNav->routeState.bytes.route == 0xFF) {
        return 2;
    }
    return flags & AUTO_NAV_ROUTE_SET;
}

/* 0x800C2D1C */
void *FindAutoNavMarker(unsigned stage, unsigned area)
{
    AutoNav *autoNav = &g_autoNav;
    uint32_t found = FindAutoNavArea(autoNav, stage | (area << 8));
    uint32_t *base = (uint32_t *)autoNav->markers;
    return ((uint8_t *)base + (((found >> 16) & 0xff) * 8));
}

/* 0x800C2D60 */
void MarkAreaVisited(uint32_t stage, uint32_t area)
{
    uint32_t flag = GetAreaVisitedFlag(&g_autoNav, stage | (area << 8));
    if (flag != 0) {
        SetGameFlag(flag);
    }
}

/* 0x800C2D9C */
void ClearAreaVisited(uint32_t stage, uint32_t area)
{
    uint32_t flag = GetAreaVisitedFlag(&g_autoNav, stage | (area << 8));
    if (flag != 0) {
        ClearGameFlag(flag);
    }
}

/* 0x800C2DD8 */
int IsAreaVisited(uint32_t stage, uint32_t area)
{
    uint32_t flag = GetAreaVisitedFlag(&g_autoNav, stage | (area << 8));
    if (flag != 0) {
        return IsGameFlagSet(flag);
    }
    return 0;
}
