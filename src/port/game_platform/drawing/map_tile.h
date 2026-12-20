#ifndef MML2_MAP_TILE_H
#define MML2_MAP_TILE_H
/* The map's ground tiles and the polygons of its pieces as the PS1's map drawers draw them (render/map_drawing.c),
   made again for the frames between game frames. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A corner in front of the camera, with its place on the screen as the chip puts it, its color and texture place */
typedef struct TilePoint {
    float view[3];
    uint32_t screen;
    uint32_t color;
    uint16_t texel;
} TilePoint;

/* What lies at or beyond `cut` in front of the camera of a polygon, with new corners on the cut. Returns how many
   corners are left, up to 5; a twisted four-cornered polygon is left out, since it would have 6. */
int CutAtNear(const TilePoint *around, int count, float cut, TilePoint out[5]);

/* With Precise 3D, what lies nearer than this (a 24th of the projection distance) is cut away */
static inline float NearCutDistance(float projection_distance)
{
    return projection_distance / 24.0f;
}

/* Splits every near tile into quarters, so the ground's textures don't switch as the camera comes closer; the PS1
   splits only those over 0x800 square pixels on the screen */
extern int g_groundDetail;

typedef struct MapTileCorner {
    float x, y, z;
    uint32_t color;
    uint16_t texel;
} MapTileCorner;

typedef struct MapTilePolygon {
    int count; /* 3, or 4 in the PS1's order, the first two corners and then the two across from them */
    MapTileCorner corners[4];
    uint16_t shared_plane[2];
    int cut_further; /* a piece of a polygon the PS1's chip refuses, cut further than the game cuts so it is drawn */
} MapTilePolygon;

/* Where a corner in the world lies in front of the camera */
typedef void (*MapTileView)(const void *view, const int16_t world[3], float out[3]);
/* Takes each polygon a tile or a piece's polygon is drawn as, in the order the PS1 draws them */
typedef void (*MapTileAdd)(void *shapes, const MapTilePolygon *polygon);

/* A map polygon, either a ground tile or a polygon of a map piece */
typedef struct MapTile {
    MapTileView to_view;
    const void *view;
    MapTileAdd add;
    void *shapes;
    int h, center_x, center_y;
    int16_t world[10][3]; /* the corners 0 to 3, then the points of a split polygon */
    float in_view[10][3];
    uint32_t screen[10]; /* where the chip puts them, in whole pixels */
    int depth[4];        /* the chip's distances of the corners */
    int place;           /* in the 3D ordering table */
    int first_winding, second_winding, area;
    double facing[2]; /* the windings that say which way the polygon faces */
    uint16_t shared_plane[2]; /* the plane each of its two triangles shares with others of its piece, 0 for none */
    int cut_further;
} MapTile;

/* Puts the 4 corners in front of the camera and on the screen; false when the tile is left out. A near tile is left out
   by the chip's limits and the near distance, and a far one by neither. */
int NearTileTest(MapTile *tile, int nearDistance);
int FarTileTest(MapTile *tile, int twoSided);
/* Adds the polygons the tile is drawn as. quarterTextures is the tile's word in the second half of the map's texture
   table. */
void MapTilePolygons(MapTile *tile, int attr, const uint32_t colors[4], const uint16_t texels[4],
                     uint32_t quarterTextures, const uint8_t cornerOrder[4]);

/* What a map piece's mesh is drawn with, how its drawer works and the map's settings as the frame has them */
typedef struct MapPieceLook {
    int list;      /* the piece's polygon list, its most detailed mesh, else one of its plainer meshes */
    int fogged;    /* its corners move toward the fog's color with their distance, and some polygons show a back */
    int playerBox; /* a polygon hides MegaMan where its box on the screen does; else by where its corners lie */
    int quarters;  /* a big polygon near the camera is always split into quarters, whatever its strip says */
    int nearDistance;  /* in the 3D ordering table's places, a list's polygon all nearer than this is left out */
    int splitDistance; /* a list's polygon nearer than this and big on the screen is split into 4 */
    int playerDepth;   /* a list's polygon nearer than MegaMan that hides him on the screen is drawn see-through */
    int16_t playerTopX, playerTopY, playerBottomX, playerBottomY;
    const uint32_t *pages;    /* the palettes and texture pages, by a polygon's page number */
    const uint16_t *fogSteps; /* the area's fog table, 32 steps added to the palette */
    int scaleShift;
    int lightDistance; /* nearer than this, the light that ripples over the map brightens the corners */
    int16_t lightScrollX, lightScrollZ;
    const uint8_t *farColor;
    /* The stage's own change of the corners' colors */
    void (*colorHook)(const struct MapPieceLook *look, const int16_t world[4][3], uint32_t colors[4]);
    const void *hookData;
} MapPieceLook;

/* What a map polygon's shapes are drawn with */
typedef struct MapPolygonDrawing {
    int place;      /* in the 3D ordering table */
    int fogStep;    /* added to the palette */
    uint32_t prim;  /* the palette in the low half, with the fog's step, and the texture page in the high half */
    uint32_t blend; /* the command's see-through flag, or 0 */
} MapPolygonDrawing;

/* One polygon of a piece's mesh, with its 4 corners in polygon->world. continues says it goes on a strip from the
   polygon before, whose last two corners are its first two, and polygon is still as that call left it. Sets out
   before it adds the polygons it is drawn as. */
void MapPiecePolygon(MapTile *polygon, const MapPieceLook *look, uint32_t first, uint32_t second,
                     const uint16_t texels[4], uint32_t shades, int continues, MapPolygonDrawing *out);

#ifdef __cplusplus
}
#endif

#endif
