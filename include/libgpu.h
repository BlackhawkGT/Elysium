#ifndef MML2_LIBGPU_H
#define MML2_LIBGPU_H

#include "ps1_libgpu.h"
#include "gpu_primitives.h"
#include "packet_tags.h"

typedef struct TexturePageAndGouraudTriangleBlock {
    DR_TPAGE page;
    POLY_G3 gouraudTriangle;
} TexturePageAndGouraudTriangleBlock;

typedef struct TexturePageAndGouraudQuadBlock {
    DR_TPAGE page;
    POLY_G4 gouraudQuad;
} TexturePageAndGouraudQuadBlock;

typedef struct DrawModeAndGouraudLineBlock {
    DR_MODE mode;
    LINE_G2 gouraudLine;
} DrawModeAndGouraudLineBlock;

typedef struct GouraudLineAndTexturePageBlock {
    LINE_G2 gouraudLine;
    DR_TPAGE page;
} GouraudLineAndTexturePageBlock;

/* The texture page word, with color mode tp, blend mode abr and the page's VRAM position. */
#define getTPage(tp, abr, x, y) \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | (((y) & 0x200) << 2))

/* The palette word from the palette's VRAM position. */
#define getClut(x, y) (((y) << 6) | (((x) >> 4) & 0x3f))

/* The packet header, with the word count after the first word and the command byte. */
#define setlen(p, _len) (((PacketLinkTag *)(p))->len = (uint8_t)(_len))
#define setcode(p, _code) (((P_TAG *)(p))->code = (uint8_t)(_code))
#define getcode(p) (uint8_t)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))

#define setPolyG4(p) setlen(p, 8), setcode(p, 0x38)
#define setSprt8(p) setlen(p, 3), setcode(p, 0x74)
#define setTile(p) setlen(p, 3), setcode(p, 0x60)

/* The draw mode word, with drawing to the shown area (dfe), dithering (dtd) and a texture page. */
#define _get_mode(dfe, dtd, tpage) ((0xe1000000) | ((dtd) ? 0x0200 : 0) | ((dfe) ? 0x0400 : 0) | ((tpage) & 0x9ff))
#define setDrawTPage(p, dfe, dtd, tpage) setlen(p, 1), ((uint32_t *)(p))[1] = _get_mode(dfe, dtd, tpage)

#define setTPage(p, tp, abr, x, y) ((p)->tpage = getTPage(tp, abr, x, y))
#define setClut(p, x, y) ((p)->clut = getClut(x, y))

#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0

#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define setXY2(p, _x0, _y0, _x1, _y1) (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1)
#define setXY4(p, _x0, _y0, _x1, _y1, _x2, _y2, _x3, _y3)                                                 \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x1), (p)->y1 = (_y1), (p)->x2 = (_x2), (p)->y2 = (_y2), \
    (p)->x3 = (_x3), (p)->y3 = (_y3)
/* The quad screen corners from the top-left corner, a width and a height. */
#define setXYWH(p, _x0, _y0, _w, _h)                                                            \
    (p)->x0 = (_x0), (p)->y0 = (_y0), (p)->x1 = (_x0) + (_w), (p)->y1 = (_y0), (p)->x2 = (_x0), \
    (p)->y2 = (_y0) + (_h), (p)->x3 = (_x0) + (_w), (p)->y3 = (_y0) + (_h)
#define setWH(p, _w, _h) (p)->w = _w, (p)->h = _h

#define setUV0(p, _u0, _v0) (p)->u0 = (_u0), (p)->v0 = (_v0)
/* The quad texture corners from the top-left corner, a width and a height. */
#define setUVWH(p, _u0, _v0, _w, _h)                                                            \
    (p)->u0 = (_u0), (p)->v0 = (_v0), (p)->u1 = (_u0) + (_w), (p)->v1 = (_v0), (p)->u2 = (_u0), \
    (p)->v2 = (_v0) + (_h), (p)->u3 = (_u0) + (_w), (p)->v3 = (_v0) + (_h)

#endif
