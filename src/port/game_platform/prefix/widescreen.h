#pragma once
/* A screen wider than the PS1's, and the game's 2D that is stretched over all of it or kept to one side */
#include <stdint.h>

#include "renderer/ps1_frame.h"

#ifdef __cplusplus
extern "C" {
#endif
/* g_screenExtraWidth is how many PS1 pixels the screen reaches past each side of the 320-wide frame (0 at 4:3).
   g_mapViewEdgeAngle (0x100 at 4:3), g_mapViewSlope in 64ths (0x6A) and g_mapViewMargin256 (256) shape the
   map's view edges. g_mapViewCameraMove is added to a cell's radius (0 on the PS1). */
extern int g_screenExtraWidth, g_mapViewEdgeAngle, g_mapViewSlope, g_mapViewMargin256, g_mapViewCameraMove;
/* Whether a screen x lies past the screen's left or right side, as (uint16_t)x >= 320 says at 4:3 */
#define PAST_SCREEN_SIDES(x) ((uint16_t)((x) + g_screenExtraWidth) >= PS1_FRAME_WIDTH + 2 * g_screenExtraWidth)
/* Whether x passes the PS1's test (uint16_t)(x + offset) <= span with its range reaching as far past a wide screen's
   sides, compared in full so that a very wide screen can't wrap it */
#define IN_WIDE_RANGE(x, offset, span)                                                                                 \
    ((int16_t)(x) >= -(offset) - g_screenExtraWidth && (int16_t)(x) <= (span) - (offset) + g_screenExtraWidth)
/* Whether a map polygon lies past the screen's sides. The PS1 leaves out one whose `middle` lies past its 320
   pixels; a wide screen only when its 4 corners are past the sides too. */
#define MAP_POLYGON_PAST_SIDES(corners, middle)                                                                        \
    ((uint16_t)(middle) >= PS1_FRAME_WIDTH &&                                                                          \
     (g_screenExtraWidth == 0 || (PAST_SCREEN_SIDES((corners)[0]) && PAST_SCREEN_SIDES((corners)[2]) &&                \
                                  PAST_SCREEN_SIDES((corners)[4]) && PAST_SCREEN_SIDES((corners)[6]) &&                \
                                  PAST_SCREEN_SIDES(middle))))
/* An x cut at the screen's sides, where the PS1 cuts it at 0 and 320 */
#define CUT_AT_WIDE_SIDES(x)                                                                                           \
    ((x) < -g_screenExtraWidth ? -g_screenExtraWidth                                                                   \
     : (x) > PS1_FRAME_WIDTH + g_screenExtraWidth ? PS1_FRAME_WIDTH + g_screenExtraWidth : (x))
/* How far the Parabola Gun's ripple grows, on a wide screen until it has passed over all of the screen */
int WideRippleReach(int size, int centerX, int centerY);
/* Whether a lens flare piece lies on the screen, the PS1's test at a wide screen's sides */
#define LENS_FLARE_ON_SCREEN(x, size)                                                                                  \
    ((uint16_t)((x) + (size) + g_screenExtraWidth) <= (uint16_t)((size) * 2 + PS1_FRAME_WIDTH + 2 * g_screenExtraWidth))
/* The random number of a lens flare piece's flicker. A piece past the PS1's sides takes none, so the demos stay
   in step. */
#define LENS_FLARE_RANDOM(x, size)                                                                                     \
    ((uint16_t)((x) + (size)) <= (uint16_t)((size) * 2 + PS1_FRAME_WIDTH) ? NEXT_RANDOM2() : g_randomSeed)
/* The Reflector Arm's bounce sparks turn their angles as they are drawn. Drawn past the PS1's sides, they turn a copy,
   so their own stay as the PS1 leaves them. */
int16_t *BounceSparksToTurn(int16_t *sparks, int onPs1Screen);
/* Sera's black hole texture places go past the PS1's sides on a wide screen, where the frame copy reads them
   wrapped in a byte. Kept to a byte, they pass the PS1's clamps unchanged. */
#define BLACK_HOLE_PLACES_TO_BYTES(u)                                                                                  \
    (g_screenExtraWidth > 0 ? (void)((u)[0] &= 0xff, (u)[1] &= 0xff, (u)[2] &= 0xff, (u)[3] &= 0xff) : (void)0)
/* A texture place of Sera's black hole as packed into the low half of a word, which a negative place would fill */
#define BLACK_HOLE_PLACE(place) (g_screenExtraWidth > 0 ? (uint16_t)(place) : (place))
/* Where a curved background layer's row at y lies at the screen's sides, bending by its distance from the
   straight row at -yy0 times the square of its distance from the middle */
#define CURVED_LAYER_SIDE_Y(y, yy0)                                                                                    \
    ((y) + (int)((int64_t)((y) + (yy0)) * (160 + g_screenExtraWidth) * (160 + g_screenExtraWidth) * 7 >> 21))
/* How much farther left than the PS1's a background layer's first column starts, in whole columns of 32 pixels */
#define LAYER_EXTRA_WIDTH ((g_screenExtraWidth + 31) & ~31)
/* A background layer's first column, wrapped within its row when the screen reaches past the layer's left end,
   which the PS1 doesn't do */
int WideLayerFirstColumn(int column, int count);
/* The first row of a curved background layer, going up from `row` and moving *y with it while the layer still
   covers the screen's corners */
int CurvedLayerFirstRow(int *y, int yy0, int row, int rows);
/* The sideways limit of a map cell's test at `depth`. A cell it leaves out is tried again at the middle of its
   4 corner heights and gets no limit if it passes, since from high up the limit came out too narrow. At 4:3 it
   is the PS1's. */
int MapCellSideLimit(int depth, const short *spot, int x, uint32_t cornerHeights);
/* What the game links into an ordering table's place between these two calls is a screen overlay, such as a
   wipe, stretched over the whole screen instead of kept in the middle */
void BeginScreenOverlay(uint32_t *table_place);
void EndScreenOverlay(void);
/* A part of the HUD between BeginScreenSide and EndScreenSide keeps to one side of a wide screen, 1 left or 2 right */
void BeginScreenSide(uint32_t *table_place, int side);
void EndScreenSide(void);
/* BeginScreenSide for one of the HUD's gauges (a Gauge), on the side its middle is on */
void BeginGaugeSide(const void *gauge);
/* The minimap's drawer call, kept to the side of the screen its middle is on and noted for the frames between
   frames */
#define MINIMAP_ON_ITS_SIDE(call)                                                                                      \
    (BeginScreenSide(&g_currentDrawBuffer->orderingTable[2], g_minimapRuntimeState.position.halves.x < 160 ? 1 : 2),   \
     BeginMinimapMotion(&g_currentDrawBuffer->orderingTable[2], g_minimapDrawer,                                       \
                        g_minimapRuntimeState.position.halves.x),                                                      \
     call, EndMinimapMotion(), EndScreenSide())
/* BeginDestinationListSlide for the Flutter's destination list, as DrawDestinationList scrolls it */
#define BEGIN_DESTINATION_LIST_SLIDE(menu, y, rowY)                                                                    \
    BeginDestinationListSlide(&g_currentDrawBuffer->orderingTable[3],                                                  \
                              (menu)->listTop * 16 + (y) + 4 - (rowY) + ((menu)->listScrollSlide < 0 ? -16 : 0))
/* What the game links into an ordering table's place between these two calls scrolls a step each frame (a save
   list's rows). Between frames it goes on from where the frame before had it, `lower` 16ths of a pixel lower. */
void BeginScrollSlide(uint32_t *table_place, int lower);
void EndScrollSlide(void);
/* The same for any of the frame's layers in between, scrolling both ways. `right` and `lower` say how far right
   and lower it lay in the frame before, in 16ths of a pixel. */
void BeginShiftedDrawing(void);
void EndShiftedDrawing(int right, int lower);
/* BeginScrollSlide for the Flutter's destination list, shown from `scrolled` pixels down its rows */
void BeginDestinationListSlide(uint32_t *table_place, int scrolled);
/* BeginShiftedDrawing and EndShiftedDrawing for the sub-screen's map window, by how far its scroll moved since the
   frame before */
void BeginShiftedMapWindow(void);
void EndShiftedMapWindow(void);
#ifdef __cplusplus
}
#endif
