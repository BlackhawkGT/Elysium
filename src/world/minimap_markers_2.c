#include "auto_nav.h"
#include "auto_nav_functions.h"
#include "entity.h"
#include "game_globals.h"
#include "minimap_runtime_state.h"
#include "player_struct.h"
#include "scalar_types.h"

typedef union MapScreenRuntimeData {
    MapScreenRuntimeState state;
    struct {
        uint8_t _00[3];
        uint8_t autoNavMarkerShown;
    } bytes;
} MapScreenRuntimeData;

#define MAP_SCREEN_DATA ((MapScreenRuntimeData *)&g_mapScreenRuntimeState)

/* 0x800BB11C */
void ResetMapMarkers(void)
{
    MapScreenRuntimeData *map;
    AutoNav *autoNav;
    int state;

    map = MAP_SCREEN_DATA;
    autoNav = &g_autoNav;
    g_minimapRuntimeState.flags.word = 0;
    g_minimapRuntimeState.position.word = 0;
    g_minimapRuntimeState.position.halves.x = -136;
    g_minimapRuntimeState.startup.word = 0;
    g_minimapRuntimeState.unusedAreaEntranceValue = 0;
    g_minimapRuntimeState.stage.word = 0;
    g_minimapRuntimeState.areaEntranceHeading.heading = g_player.rotation.heading & 0xc00;
    g_minimapRuntimeState.entrance.halves.x = g_player.position.components.x.parts.units;
    g_minimapRuntimeState.entrance.halves.z = g_player.position.components.z.parts.units;
    state = GetAutoNavState();
    if (state == 1) {
        map->state.autoNavMarker = FindAutoNavMarker(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
        map->bytes.autoNavMarkerShown = state;
        return;
    }
    map->state.autoNavMarker = 0;
    map->bytes.autoNavMarkerShown = 0;
}

/* 0x800BB1D8 */
void UpdateAutoNavMarker(void)
{
    MapScreenRuntimeData *map;
    AutoNav *autoNav;
    int state;

    map = MAP_SCREEN_DATA;
    autoNav = &g_autoNav;
    state = GetAutoNavState();
    if (state == 1) {
        map->state.autoNavMarker = FindAutoNavMarker(autoNav->routeState.bytes.stage, autoNav->routeState.bytes.area);
        map->bytes.autoNavMarkerShown = state;
        return;
    }
    map->state.autoNavMarker = 0;
    map->bytes.autoNavMarkerShown = 0;
}
