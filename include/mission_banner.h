#ifndef MML2_MISSION_BANNER_H
#define MML2_MISSION_BANNER_H

#include "scalar_types.h"

typedef struct {
    short x, y, r, ang;
} BannerPiece;

typedef struct {
    short x, y, r, ang;
    uint16_t clut;
    uint8_t u, v;
} BannerPieceSource;

typedef struct {
    signed char active;
    signed char mode;
    short pad2;
    short count;
    short pad6;
    union {
        uint32_t w;
        uint16_t h[2];
    } tpage;
    short ox;
    short oy;
    BannerPiece e[32];
    BannerPieceSource *src;
} BannerSprites;

extern BannerSprites g_sceneSpriteRecord;

typedef struct MissionBannerRecord {
    uint16_t count;
    uint16_t pad;
    uint16_t firstWord;
    uint16_t secondWord;
} MissionBannerRecord;

extern MissionBannerRecord g_missionBanners[3];
extern BannerPieceSource *g_missionBannerPieces[3];

#endif
