#include "ps1_libc.h"
#include "mission_banner.h"
#include "main_video.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "angles.h"
#include "screen_point.h"

extern int16_t rcossin_tbl[];

/* 0x8003B9CC */
void DrawMissionBanner(void)
{
    DrawBuffer *draw;
    BannerSprites *record;
    BannerPieceSource *piece;
    uint32_t *start;
    uint32_t *packet;
    ScreenPoint xy;
    int i;
    int moving;
    int mode;
    BannerPiece *sprite;
    record = &g_sceneSpriteRecord;
    piece = record->src;
    sprite = record->e;
    if (record->active != 0) {
        i = 0;
        packet = g_nextPacket;
        packet[1] = (uint16_t)record->tpage.w | 0xe1000200;
        packet[0] = PACKET_TAG(packet + 2, 1);
        start = packet;
        packet += 2;
        for (; i < (int16_t)record->count; i++, piece++, sprite++) {
            moving = sprite->r != 0;
            mode = record->mode;
            switch (mode) {
                case 0:
                    sprite->r -= 8;
                    if (sprite->r < 0) {
                        sprite->r = 0;
                    }
                    sprite->ang = (sprite->ang + 64) & ANGLE_MASK;
                    sprite->x = piece->x;
                    sprite->y = piece->y + (uint16_t)sprite->r * 2;
                    break;
                case 1:
                case 2:
                    sprite->r -= 12;
                    if (sprite->r < 0) {
                        sprite->r = 0;
                    }
                    sprite->x = (short)((sprite->r * rcossin_tbl[(sprite->ang & ANGLE_MASK) * 2]) >> 11) + piece->x;
                    sprite->y =
                        (short)((sprite->r * *(rcossin_tbl + (sprite->ang & ANGLE_MASK) * 2 + 1)) >> 11) + piece->y;
                    break;
                default:
                    break;
            }
            xy.x = record->ox + record->e[i].x;
            xy.y = record->oy + record->e[i].y;
            memcpy(packet + 2, &xy, sizeof(xy));
            packet[3] = ((uint32_t)record->tpage.h[1] << 16) | piece->clut;
            packet[4] = (piece->v << 16) | piece->u;
            packet[1] = (moving << 25) | 0x64808080;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
        if (DrawMissionBannerUI(record->e, record->src, (int16_t)record->count, record->mode, record->tpage.w, /* native UI */
                                record->ox, record->oy)) /* native UI */
            return; /* native UI */
        g_nextPacket = packet;
        draw = g_currentDrawBuffer;
        packet[-5] = (packet[-5] & 0xff000000) | (draw->orderingTable[1] & 0xffffff);
        draw->orderingTable[1] = (draw->orderingTable[1] & 0xff000000) | PACKET_LINK(start);
    }
}
