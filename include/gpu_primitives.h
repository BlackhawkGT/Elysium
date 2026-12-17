#ifndef MML2_GPU_PRIMITIVES_H
#define MML2_GPU_PRIMITIVES_H

#include "scalar_types.h"

typedef struct ScreenRect {
    int16_t x;
    int16_t y;
    int16_t w;
    int16_t h;
} ScreenRect;

typedef ScreenRect RECT;

typedef struct P_TAG {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
} P_TAG;

typedef struct POLY_G3 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t r1;
    uint8_t g1;
    uint8_t b1;
    uint8_t pad1;
    int16_t x1;
    int16_t y1;
    uint8_t r2;
    uint8_t g2;
    uint8_t b2;
    uint8_t pad2;
    int16_t x2;
    int16_t y2;
} POLY_G3;

typedef struct POLY_F3 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
} POLY_F3;

typedef struct LINE_F2 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
} LINE_F2;

typedef struct LINE_G2 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t r1;
    uint8_t g1;
    uint8_t b1;
    uint8_t pad1;
    int16_t x1;
    int16_t y1;
} LINE_G2;

typedef struct LINE_F3 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
    uint32_t pad;
} LINE_F3;

typedef struct LINE_F4 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
    int16_t x3;
    int16_t y3;
    uint32_t pad;
} LINE_F4;

/* A gouraud-shaded polyline of three segments. */
typedef struct LINE_G4 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t r1;
    uint8_t g1;
    uint8_t b1;
    uint8_t p1;
    int16_t x1;
    int16_t y1;
    uint8_t r2;
    uint8_t g2;
    uint8_t b2;
    uint8_t p2;
    int16_t x2;
    int16_t y2;
    uint8_t r3;
    uint8_t g3;
    uint8_t b3;
    uint8_t p3;
    int16_t x3;
    int16_t y3;
    uint32_t pad;
} LINE_G4;

typedef struct POLY_G4 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t r1;
    uint8_t g1;
    uint8_t b1;
    uint8_t pad1;
    int16_t x1;
    int16_t y1;
    uint8_t r2;
    uint8_t g2;
    uint8_t b2;
    uint8_t pad2;
    int16_t x2;
    int16_t y2;
    uint8_t r3;
    uint8_t g3;
    uint8_t b3;
    uint8_t pad3;
    int16_t x3;
    int16_t y3;
} POLY_G4;

#define GPU_SEMI_TRANS 0x02

typedef union PacketTag {
    uint32_t word;
    struct {
        uint8_t address[3];
        uint8_t length;
    } bytes;
} PacketTag;

typedef struct DR_MODE {
    uint32_t tag;
    uint32_t code[2];
} DR_MODE;

typedef struct TILE {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    int16_t w;
    int16_t h;
} TILE;

typedef struct SPRT {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t u0;
    uint8_t v0;
    uint16_t clut;
    int16_t w;
    int16_t h;
} SPRT;

typedef struct SPRT_8 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t u0;
    uint8_t v0;
    uint16_t clut;
} SPRT_8;

typedef SPRT_8 SPRT_16;

typedef struct POLY_FT4 {
    uint32_t tag;
    uint8_t r0;
    uint8_t g0;
    uint8_t b0;
    uint8_t code;
    int16_t x0;
    int16_t y0;
    uint8_t u0;
    uint8_t v0;
    uint16_t clut;
    int16_t x1;
    int16_t y1;
    uint8_t u1;
    uint8_t v1;
    uint16_t tpage;
    int16_t x2;
    int16_t y2;
    uint8_t u2;
    uint8_t v2;
    uint16_t pad1;
    int16_t x3;
    int16_t y3;
    uint8_t u3;
    uint8_t v3;
    uint16_t pad2;
} POLY_FT4;

#define PRIM_RGBC(p) (*(uint32_t *)&(p)->r0)
#define PRIM_VERTEX_COLOR(p, n) (*(uint32_t *)&(p)->r##n)
#define PRIM_XY(p, n) (*(uint32_t *)&(p)->x##n)
#define PRIM_UV(p) (*(uint32_t *)&(p)->u0)
/* A vertex's texture word, with u, v and the halfword after them (palette, texture page or padding). */
#define PRIM_VERTEX_UV(p, n) (*(uint32_t *)&(p)->u##n)
#define PRIM_WH(p) (*(uint32_t *)&(p)->w)
#define GPU_XY(x, y) ((uint32_t)(uint16_t)(x) | ((uint32_t)(uint16_t)(y) << 16))
#define GPU_WH(w, h) GPU_XY(w, h)
#define GPU_UV_CLUT(u, v, clut) \
    ((uint32_t)(uint8_t)(u) | ((uint32_t)(uint8_t)(v) << 8) | ((uint32_t)(uint16_t)(clut) << 16))
#define GPU_DRAW_MODE(texturePage, dither, drawToDisplay) \
    (0xE1000000u | (texturePage) | ((uint32_t)(dither) << 9) | ((uint32_t)(drawToDisplay) << 10))
#define GPU_SPRITE_COLOR 0x64000000u
#define GPU_GOURAUD_QUAD_COLOR 0x38000000u
#define GPU_PACKET_WORDS(type) (sizeof(type) / sizeof(uint32_t))
/* One whole packet word, named by the member it starts with (offsetof comes from game_macros.h). */
#define GPU_PACKET_FIELD(packet, type, field) ((packet)[offsetof(type, field) / sizeof(*(packet))])

typedef struct DR_TPAGE {
    uint32_t tag;
    uint32_t code[1];
} DR_TPAGE;

typedef struct DR_AREA {
    uint32_t tag;
    uint32_t code[2];
} DR_AREA;

typedef struct DR_OFFSET {
    uint32_t tag;
    uint32_t code[2];
} DR_OFFSET;

typedef struct DR_MOVE {
    uint32_t tag;
    uint32_t code[5];
} DR_MOVE;

#endif
