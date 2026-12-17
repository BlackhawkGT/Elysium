#ifndef MML2_TEXTURE_COORDS_H
#define MML2_TEXTURE_COORDS_H

#include "scalar_types.h"

typedef struct TextureCoords {
    uint8_t u;
    uint8_t v;
    uint16_t clut;
} TextureCoords;

typedef union WorldMapMarkerUv {
    TextureCoords components;
    uint16_t pair;
    uint32_t word;
} WorldMapMarkerUv;

#endif
