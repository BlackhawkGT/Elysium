/* The side a gauge keeps to on a wide screen, how far the ripple grows, the bounce sparks' angles past the PS1's sides,
   and where the sub-screen's map and Flutter's list lay a frame ago */

#include <stdint.h>
#include <string.h>

#include "frame_counter.h"
#include "game_globals.h"
#include "gauges.h"
#include "main_video.h"
#include "map_screen.h"
#include "minimap_runtime_state.h"

/* A gauge reaches right from its x in frame style mode 2 and left in mode 1 */
void BeginGaugeSide(const void *gauge_data)
{
    const Gauge *const gauge = gauge_data;
    const uint8_t mode = g_gaugeFrameStyles[gauge->frameStyle].mode;
    const int middle = gauge->x + (mode == 2 ? gauge->maxLength / 2 : mode == 1 ? -(gauge->maxLength / 2) : 0);
    BeginScreenSide(&g_currentDrawBuffer->orderingTable[2], middle < 160 ? 1 : 2);
}

/* The smallest radius that puts a corner, center + (part * radius >> 12), `distance` or more out on part's side */
static int RadiusReaching(int distance, int part)
{
    const int beyond = part > 0 ? 4096 * distance : 4096 * (distance - 1) + 1;
    const int size = part > 0 ? part : -part;
    return (beyond + size - 1) / size;
}

int WideRippleReach(int size, int centerX, int centerY)
{
    const int right = centerX < PS1_FRAME_WIDTH / 2, below = centerY < PS1_FRAME_HEIGHT / 2;
    const int farX = (right ? PS1_FRAME_WIDTH - centerX : centerX) + g_screenExtraWidth;
    const int farY = below ? PS1_FRAME_HEIGHT - centerY : centerY;
    int reach = 0, angle;

    if (g_screenExtraWidth <= 0) {
        return size;
    }
    /* The game holds each corner to the screen's edges on its own, so a piece's corner lands on the farthest corner
       only once it lies past both. The pieces' corners lie every 32nd of a turn. */
    for (angle = 0; angle < 4096; angle += 128) {
        const int sine = rcossin_tbl[angle * 2], cosine = rcossin_tbl[angle * 2 + 1];
        if (sine != 0 && cosine != 0 && (cosine > 0) == right && (sine > 0) == below) {
            const int acrossNeeded = RadiusReaching(farX, cosine), downNeeded = RadiusReaching(farY, sine);
            const int needed = acrossNeeded > downNeeded ? acrossNeeded : downNeeded;
            if (reach == 0 || needed < reach) {
                reach = needed;
            }
        }
    }
    /* The ring goes at the game frame its inner corners would land there, its band having passed over the screen */
    return reach - 1 > size ? reach - 1 : size;
}

int16_t *BounceSparksToTurn(int16_t *sparks, int onPs1Screen)
{
    /* 12 sparks of 3 angles and a length */
    static int16_t copy[12 * 4];
    if (onPs1Screen) {
        return sparks;
    }
    memcpy(copy, sparks, sizeof(copy));
    return copy;
}

int WideLayerFirstColumn(int column, int count)
{
    if (g_screenExtraWidth <= 0) {
        return column;
    }
    return ((column - (g_screenExtraWidth + 31) / 32) % count + count) % count;
}

int CurvedLayerFirstRow(int *y, int yy0, int row, int rows)
{
    while (g_screenExtraWidth > 0 && CURVED_LAYER_SIDE_Y(*y, yy0) > 0) {
        *y -= 32;
        row = row > 0 ? row - 1 : rows - 1;
    }
    return row;
}

/* The frames between game frames go on from the game frame before when it drew them too */
static struct {
    int16_t scroll[2];
    uint16_t frame;
    uint8_t floor, shown;
    uint32_t setUp;
    const uint8_t *marker;
} s_mapWindow;

static struct {
    int scrolled;
    uint16_t frame;
    uint8_t shown;
} s_destinationList;

/* The map's drawers put the scroll in place at once when they set themselves up, and on a chosen marker */
void BeginShiftedMapWindow(void)
{
    s_mapWindow.setUp = g_mapScreenRuntimeState.initialized;
    BeginShiftedDrawing();
}

void EndShiftedMapWindow(void)
{
    const MapScreen *const map = &g_mapScreenState;
    const uint8_t *const marker = g_mapScreenRuntimeState.selectedMarker;
    const int right = map->scrollX - s_mapWindow.scroll[0], lower = map->scrollY - s_mapWindow.scroll[1];
    const int goesOn = s_mapWindow.shown && (uint16_t)(g_frameCounter - s_mapWindow.frame) == 1 &&
                       map->floor == s_mapWindow.floor && g_mapScreenRuntimeState.initialized == s_mapWindow.setUp &&
                       (marker == 0 || marker == s_mapWindow.marker);
    EndShiftedDrawing(goesOn ? right * 16 : 0, goesOn ? lower * 16 : 0);
    s_mapWindow.scroll[0] = map->scrollX;
    s_mapWindow.scroll[1] = map->scrollY;
    s_mapWindow.frame = g_frameCounter;
    s_mapWindow.floor = map->floor;
    s_mapWindow.marker = marker;
    s_mapWindow.shown = 1;
}

void BeginDestinationListSlide(uint32_t *table_place, int scrolled)
{
    const int moved = scrolled - s_destinationList.scrolled;
    const int goesOn = s_destinationList.shown && (uint16_t)(g_frameCounter - s_destinationList.frame) == 1;
    BeginScrollSlide(table_place, goesOn ? moved * 16 : 0);
    s_destinationList.scrolled = scrolled;
    s_destinationList.frame = g_frameCounter;
    s_destinationList.shown = 1;
}
