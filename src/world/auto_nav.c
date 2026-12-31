#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "auto_nav_routes.h"
#include "flag_names.h"
#include "game_flag_load.h"
#include "game_functions.h"
#include "game_globals.h"
#include "gameplay_state.h"
#include "main_video_task.h"
#include "minimap_runtime_state.h"
#include "save_data.h"
#include "sound_names.h"

/* 0x800C24A4 */
void ResetAutoNav(int defaults)
{
    AutoNav *autoNav = &g_autoNav;
    if (!defaults) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.route = 0xff;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        autoNav->areaCount = 0;
        autoNav->markerCount = 0;
        autoNav->firstVisitedFlag = FLAG_AREA_VISITED_BASE;
        autoNav->areas = 0;
        autoNav->markers = 0;
    } else {
        *autoNav = *(AutoNav *)(void *)&g_saveBuffer.autoNav;
    }
}

/* 0x800C2694 */
void FinishAutoNav(void)
{
    AutoNav *autoNav = &g_autoNav;
    if (!g_eventSceneFlags && !g_screenFadeDirection && (autoNav->routeState.bytes.flags & AUTO_NAV_ARRIVED)) {
        autoNav->routeState.bytes.flags = 0;
        PlaySound(SOUND_AUTO_NAV_ARRIVED);
    }
}

/* 0x800C2BE4 */
int IsAreaOffRoute(unsigned id)
{
    int i = 0;
    if (g_autoNavRouteLength >= 0) {
        for (; i <= g_autoNavRouteLength; ++i)
            if (id == (g_autoNavRoute[i] & 0xfff))
                return 0;
    }
    return 1;
}

/* 0x800C2E1C */
uint32_t GetAreaVisitedFlag(AutoNav *autoNav, unsigned packedId)
{
    uint8_t count = autoNav->areaCount;
    unsigned i = 0;
    if (count > 0) {
        uint32_t *ids = autoNav->areas;
        do {
            if (packedId == (ids[i] & 0xfff))
                return autoNav->firstVisitedFlag + i;
            ++i;
        } while (i < count);
    }
    return 0;
}

/* 0x800C27E0 */
uint32_t FindAutoNavArea(AutoNav *autoNav, unsigned packedId)
{
    uint8_t count = autoNav->areaCount;
    unsigned i = 0;
    if (count > 0) {
        uint32_t *records = autoNav->areas;
        do {
            if (packedId == (records[i] & 0xfff))
                return records[i];
            ++i;
        } while (i < count);
    }
    return 0;
}

/* 0x800C2C34 */
void BacktrackAutoNavRoute(void)
{
    int i;
    g_autoNavRouteLength = g_autoNavBranches[g_autoNavBranchCount] >> 24;
    g_autoNavRoute[g_autoNavRouteLength] = g_autoNavBranches[g_autoNavBranchCount];
    g_autoNavBranches[g_autoNavBranchCount--] = 0xffffffffu;
    for (i = g_autoNavRouteLength + 1; i < 32; ++i)
        g_autoNavRoute[i] = 0xffffffffu;
}

/* 0x800C26F0 */
void SetAutoNavDestination(uint32_t stage, uint32_t area)
{
    AutoNav *autoNav = &g_autoNav;
    GameplayState *gameplay = &g_gameplayState;
    uint32_t start;
    uint32_t target;

    if (stage == gameplay->location.bytes.stage && area == gameplay->location.bytes.area) {
        return;
    }
    if (autoNav->routeState.bytes.route == 0xff) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        return;
    }
    if (!IsAreaVisited(stage, area)) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        return;
    }
    start = FindAutoNavArea(autoNav, gameplay->location.bytes.stage | (gameplay->location.bytes.area << 8));
    if (start == 0) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        return;
    }
    target = FindAutoNavArea(autoNav, stage | (area << 8));
    if (target & 0x1000) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        return;
    }
    PlanAutoNavRoute(autoNav, start, target);
}

/* 0x800C282C */
void PlanAutoNavRoute(AutoNav *autoNav, uint32_t start, uint32_t target)
{
    uint32_t record;
    uint32_t offset;
    uint32_t id;
    uint32_t count;
    int found;
    uint32_t i;
    for (i = 0; i < 32; i++) {
        g_autoNavRoute[i] = 0xffffffff;
        g_autoNavBestRoute[i] = 0xffffffff;
        g_autoNavBranches[i] = 0xffffffff;
    }
    g_autoNavRoute[0] = start;
    g_autoNavRouteLength = 0;
    g_autoNavBestRouteLength = 32;
    g_autoNavBranchCount = -1;
    for (;;) {
        record = FindAutoNavArea(autoNav, g_autoNavRoute[g_autoNavRouteLength] & 0xfff);
        offset = (record >> 16) & 0xff;
        count = (record & 0xff000000) >> 24;
        found = 0;
        for (i = 0; i < count; i++) {
            id = ((AutoNavMarker *)autoNav->markers)[offset + i].destination & 0xfff;
            if (IsAreaVisited(id & 0xff, (id & 0xf00) >> 8) != 0) {
                if (found == 0) {
                    if (IsAreaOffRoute(id) != 0) {
                        found = 1;
                        g_autoNavRoute[g_autoNavRouteLength + 1] =
                            id | (((uint32_t)(g_autoNavRouteLength + 1) << 24) & 0xff000000);
                    }
                } else if (IsAreaOffRoute(id) != 0) {
                    g_autoNavBranchCount++;
                    g_autoNavBranches[g_autoNavBranchCount] =
                        id | (((uint32_t)(g_autoNavRouteLength + 1) << 24) & 0xff000000);
                    found++;
                }
            }
        }
        if (found == 0) {
            if (g_autoNavBranchCount < 0) {
                break;
            }
            BacktrackAutoNavRoute();
        } else {
            g_autoNavRouteLength++;
        }
        if ((g_autoNavRoute[g_autoNavRouteLength] & 0xfff) == (target & 0xfff)) {
            if (g_autoNavRouteLength < g_autoNavBestRouteLength) {
                for (i = 0; i <= (uint32_t)g_autoNavRouteLength; i++) {
                    g_autoNavBestRoute[i] = g_autoNavRoute[i];
                }
                for (; i < 32; i++) {
                    g_autoNavBestRoute[i] = 0xffffffff;
                }
                g_autoNavBestRouteLength = g_autoNavRouteLength;
            }
            if (g_autoNavBranchCount < 0) {
                break;
            }
            BacktrackAutoNavRoute();
        }
    }
    if (g_autoNavBestRoute[1] == 0xffffffff) {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.stage = 0xff;
        autoNav->routeState.bytes.area = 0xff;
        autoNav->nextMarker = 0xff;
        return;
    }
    record = FindAutoNavArea(autoNav, start & 0xfff);
    offset = (record >> 16) & 0xff;
    count = (record >> 24) + offset;
    for (; offset < count; offset++) {
        if ((((AutoNavMarker *)autoNav->markers)[offset].destination & 0xfff) == (g_autoNavBestRoute[1] & 0xfff)) {
            autoNav->routeState.bytes.stage = target;
            autoNav->routeState.bytes.area = (target & 0xf00) >> 8;
            autoNav->routeState.bytes.flags = 1;
            autoNav->nextMarker = offset;
            g_mapScreenRuntimeState.autoNavMarker =
                FindAutoNavMarker(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
            g_mapScreenRuntimeState.selectedMarker = 0;
            return;
        }
    }
    autoNav->routeState.bytes.flags = 0;
    autoNav->routeState.bytes.stage = 0xff;
    autoNav->routeState.bytes.area = 0xff;
    autoNav->nextMarker = 0xff;
}

/* 0x800C2524 */
void SetAreaAutoNav(unsigned id, uint32_t *records, void *data)
{
    AutoNav *autoNav = &g_autoNav;
    uint32_t *area;
    int replan;
    id &= 0xFF;
    replan = 0;
    autoNav->routeState.bytes.flags &= ~(AUTO_NAV_ARRIVED | AUTO_NAV_NO_AREA_ROUTE);
    if ((autoNav->routeState.bytes.flags & AUTO_NAV_ROUTE_SET) != 0) {
        if (autoNav->routeState.bytes.stage == g_gameplayState.location.bytes.stage &&
            autoNav->routeState.bytes.area == g_gameplayState.location.bytes.area) {
            autoNav->routeState.bytes.flags = 2;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else if (id == 0xFF) {
            autoNav->routeState.bytes.flags |= AUTO_NAV_NO_AREA_ROUTE;
        } else if (autoNav->routeState.bytes.route != id) {
            autoNav->routeState.bytes.flags = 0;
            autoNav->routeState.bytes.route = id;
            autoNav->routeState.bytes.stage = 0xFF;
            autoNav->routeState.bytes.area = 0xFF;
            autoNav->nextMarker = 0xFF;
        } else {
            replan = 1;
        }
    } else {
        autoNav->routeState.bytes.flags = 0;
        autoNav->routeState.bytes.route = id;
        autoNav->routeState.bytes.stage = 0xFF;
        autoNav->routeState.bytes.area = 0xFF;
        autoNav->nextMarker = 0xFF;
    }
    autoNav->areaCount = 0;
    autoNav->markerCount = 0;
    autoNav->firstVisitedFlag = FLAG_AREA_VISITED_BASE;
    autoNav->areas = records;
    autoNav->markers = data;
    if (id != 0xFF) {
        area = autoNav->areas;
        while ((*area & 0xFFFF) != 0xFFFF) {
            autoNav->areaCount++;
            autoNav->markerCount += (*area++ & 0xFF000000) >> 24;
        }
        autoNav->firstVisitedFlag = *area >> 16;
        MarkAreaVisited(g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
        if (replan)
            SetAutoNavDestination(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
    }
}
