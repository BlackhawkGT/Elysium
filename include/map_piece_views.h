#ifndef MML2_MAP_PIECE_VIEWS_H
#define MML2_MAP_PIECE_VIEWS_H

#include "map_piece.h"

typedef union MapCellData {
    MapCell cell;
    struct {
        int16_t piece;
        uint16_t flags;
        uint32_t corners, extra;
    } lowHalf;
    struct {
        uint32_t attribute;
        uint8_t heights[4];
        uint32_t extra;
    } cornerHeights;
} MapCellData;

#endif
