#pragma once
/* How far and how wide the map and the models are drawn, and the PS1's fog steps for the map */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
/* The view distance and the detail levels, for the drawing only, since gameplay reads the game's own distances.
   ViewScale256 is how much farther map cells are looked for (256 is the game's) and MapCellWindowRadius their
   reach to the sides. */
extern int g_fartherView;
/* Points the game's packet areas at the larger ones in the drawing memory, which the farther view needs */
void UseLargeDrawingAreas(void);
/* How far the map, the models and their shadows are drawn. It is the farther view's distance in a frame whose most
   packets fit their area, worked out at its first farther distance after ViewDistanceFrameStart. */
int ViewDistance(int distance);
void ViewDistanceFrameStart(void);
/* The farthest the map and the models are ever drawn for one of the game's distances. The smooth fog is
   complete there, so nothing pops in. */
int FarthestViewDistance(int distance);
/* A simple model's test passes with the game's distance and sides or else with the farther view's distance and a
   wide screen's sides, which ModelTestDistance and ModelSideTest give in turn. One only the second test draws gets
   its matrix back once drawn, so the game reads the one the PS1 leaves. */
#define IN_GAME_OR_FULL_VIEW(model, test)                                                                              \
    ((UseGameView(), (test)) || (UseFullView() && (test) && KeepModelMatrix(model)))
int ModelTestDistance(int distance);
int ModelSideTest(int x, int offset, int span);
void UseGameView(void);
int UseFullView(void);
struct Model;
int KeepModelMatrix(const struct Model *model);
void PutBackModelMatrix(struct Model *model);
int DetailDistance(int distance);
int ViewScale256(int distance);
int MapCellWindowRadius(int radius, int distance);
/* How far the square of map cells tested around the camera reaches (3 cells past the radius on each side),
   widened for a wide screen */
int MapNearRadius(int radius);
/* The 3D ordering table of a draw buffer and its number of depths */
uint32_t *SceneOrderingTable(int buffer);
int SceneDepths(void);
/* The drawing memory, which holds the packets' areas and the 3D ordering tables, and its size */
const void *DrawingMemory(size_t *bytes);
/* The PS1's fog on the map. A polygon's palette has pre-faded copies side by side and the area's fog table says
   by depth which to take. HookMapPolygonFog notes a polygon's packets with its step, for the smooth fog. */
int MapFogPaletteStep(int depth);
void HookMapPolygonFog(const void *first, const void *end);
/* A map polygon's split function, whose packets are noted with the polygon's step */
#define SPLIT_MAP_POLYGON(split, cursor)                                                                               \
    do {                                                                                                               \
        const void *const firstPacket_ = (cursor);                                                                     \
        split;                                                                                                         \
        HookMapPolygonFog(firstPacket_, (cursor));                                                                     \
    } while (0)
/* A map polygon the game fogs by palette, and its step. The smooth fog fogs it by each pixel's distance and
   takes its color from the map's palettes, which have all 8 faded copies. */
void HookFoggedMapPackets(const void *first, const void *end, int step);
/* The map's cell walks keep the view's edge slopes in 16 bits. ViewEdgeSlope holds it at the largest value;
   ViewEdgeBound gives the cell where a row meets an edge, or -1 for a steep or backward edge. */
int16_t ViewEdgeSlope(int across, int along);
int ViewEdgeBound(int rows, int slope, int middle);
void DrawRepeatedMap(void);
/* The most bytes of packets the map's cell walks and piece drawers can write in this frame */
int MostMapPacketBytes(void);
#ifdef __cplusplus
}
#endif
