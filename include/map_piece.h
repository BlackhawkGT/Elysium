#ifndef MML2_MAP_PIECE_H
#define MML2_MAP_PIECE_H

#include "game_globals.h"
#include "scalar_types.h"

#define MAP_ATTR_PIECE 0x8000
#define MAP_ATTR_NOT_PIECE 0x4000
#define MAP_ATTR_DIAGONAL 0x2000
#define MAP_ATTR_TWO_SIDED 0x0800
#define MAP_ATTR_PIECE_MASK 0x07FF

typedef struct MapPiece {
    int16_t life;
    uint8_t def;
    uint8_t state;
    int16_t drawTile;
    uint8_t cellX;
    uint8_t cellZ;
} MapPiece;

/* The map's piece section: the counts, then a record per piece, then the pending damage of the breakable ones. */
typedef struct MapPieceList {
    uint16_t totalPieceCount;
    uint16_t breakablePieceCount;
    MapPiece pieces[0];
} MapPieceList;

typedef struct MapCell {
    uint32_t attribute;
    uint32_t corners;
    uint32_t extra;
} MapCell;

typedef struct MapPieceDef {
    int16_t life;
    uint8_t breakEffect;
    /* Bits 0-1: the lowest hit power that damages the piece. */
    uint8_t minHitPower;
    union {
        struct {
            /* The point's x, y and z offsets, before the scale. */
            signed char pointOffset[3];
            /* Bits 0-1: the number of states; bits 2-3: the point's scale; bits 4-5: the piece stands on the far x / z
               half of its cell. */
            uint8_t flags;
        } parts;
        uint32_t flagsWord;
    } attributes;
    union {
        uint32_t meshes;
        struct {
            uint16_t index;
            uint8_t radius;
            uint8_t spread;
        } fragments;
    } meshData;
} MapPieceDef;

/* The definitions follow the first word of the map's piece section. */
#define MAP_PIECE_DEF(index) ((MapPieceDef *)(g_mapPieceDefs + 1) + (index))

/* What the crumble dust of a broken map piece keeps in its data. */
typedef struct CrumbleDustData {
    MapPiece *piece;
    MapPieceDef *definition;
} CrumbleDustData;

#define CRUMBLE_DUST_DATA(e) ((CrumbleDustData *)&(e)->data)

typedef union MapPieceBreakData {
    MapPieceDef definition;
    struct {
        int16_t life;
        uint16_t breakEffect;
    } breaking;
} MapPieceBreakData;

#define MAP_PIECE_DEF_DATA(definition) ((MapPieceBreakData *)(definition))

/* A range relative to the piece, with the minimum in the low half and the maximum in the high half. */
typedef union MapPieceRange {
    int packed;
    struct {
        int16_t min;
        int16_t max;
    } ends;
} MapPieceRange;

/* One collision box of a map piece. The last word holds the shape type in its low half and the collision groups in
   its high half. */
typedef struct MapPiecePlacement {
    MapPieceRange xRange;
    MapPieceRange zRange;
    MapPieceRange yRange;
    uint32_t typeAndGroups;
} MapPiecePlacement;

#define MAP_HAS_PIECES 0x80

#endif
