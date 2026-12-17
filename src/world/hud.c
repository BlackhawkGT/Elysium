#include "frame_counter.h"
#include "draw_env.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gauges.h"
#include "mission_banner.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"

extern BannerPieceSource g_missionBanner0Pieces[];
extern BannerPieceSource g_missionBanner1Pieces[];
extern BannerPieceSource g_missionBanner2Pieces[];
extern BannerPieceSource g_missionBanner1PiecesJapanese[];
extern BannerPieceSource g_missionBanner2PiecesJapanese[];

/* US 0x8006B0BC */
MissionBannerRecord g_missionBanners[3] = {
    { 24, 0, 0x000D, 0x7FD1 },
    { 12, 0, 0x000D, 0x7FD1 },
    { 15, 0, 0x000D, 0x7FD1 },
};

/* JP 0x8006AEB8 */
MissionBannerRecord g_missionBannersJapanese[3] = {
    { 24, 0, 0x000D, 0x7FD1 },
    { 9, 0, 0x000D, 0x7FD1 },
    { 11, 0, 0x000D, 0x7FD1 },
};

/* US 0x8006B338 */
BannerPieceSource *g_missionBannerPieces[3] = {
    g_missionBanner0Pieces,
    g_missionBanner1Pieces,
    g_missionBanner2Pieces,
};

/* JP 0x8006B0E0 */
BannerPieceSource *g_missionBannerPiecesJapanese[3] = {
    g_missionBanner0Pieces,
    g_missionBanner1PiecesJapanese,
    g_missionBanner2PiecesJapanese,
};

#define g_bottomGaugeFrameStyle (g_gaugeFrameParts[24].pad)

/* JP 0x800BC520; US 0x800BC5E8 */
void DrawLifeGauge(Gauge *gauge)
{
    Player *player = &g_player;
    uint32_t *head;
    uint32_t *ot;
    uint32_t *pkt;
    PacketCursor *cursor;
    short x;
    short y;
    int ly;
    short i;
    uint32_t dividerCount;
    uint32_t brightness;
    uint16_t lifeHeight;

    head = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[2];
    pkt = DrawGaugeFrame(gauge, head, 228);
    x = gauge->x + 13;
    if (gauge->lifeLength == 0) {
        dividerCount = g_frameCounter & 0x1f;
        if (dividerCount <= 16) {
            brightness = dividerCount * 8 + 0x7f;
        } else {
            brightness = 0xff - ((dividerCount - 16) << 3);
        }
        y = 179 - gauge->maxLength;
        pkt[0] = PACKET_TAG(pkt + 7, 5);
        pkt[1] = brightness | 0x28000000;
        ((short *)pkt)[4] = x;
        ((short *)pkt)[5] = y;
        ((short *)pkt)[6] = x + 6;
        ((short *)pkt)[7] = y;
        ((short *)pkt)[8] = x;
        ((short *)pkt)[9] = y + gauge->maxLength;
        ((short *)pkt)[10] = x + 6;
        ((short *)pkt)[11] = y + gauge->maxLength;
        pkt += 7;
    }
    ly = 174;
    dividerCount = ((short)player->maxLife >> 4) - 1;
    for (i = 0; (uint32_t)i < dividerCount; i++, ly -= 5) {
        pkt[0] = PACKET_TAG(pkt + 4, 3);
        pkt[1] = 0x40606030;
        pkt[2] = ((uint32_t)ly << 16) | (x & 0xffff);
        pkt[3] = ((uint32_t)ly << 16) | ((x + 5) & 0xffff);
        pkt += 4;
    }
    y = 179 - gauge->drainLength;
    pkt[0] = PACKET_TAG(pkt + 7, 5);
    pkt[1] = 0x2800528c;
    ((short *)pkt)[4] = x;
    ((short *)pkt)[5] = y;
    ((short *)pkt)[6] = x + 6;
    ((short *)pkt)[7] = y;
    ((short *)pkt)[8] = x;
    ((short *)pkt)[9] = y + gauge->drainLength;
    ((short *)pkt)[10] = x + 6;
    ((short *)pkt)[11] = y + gauge->drainLength;
    pkt += 7;
    lifeHeight = gauge->lifeLength;
    if (lifeHeight != 0) {
        y = 179 - lifeHeight;
        pkt[0] = PACKET_TAG(pkt + 7, 5);
        pkt[1] = 0x284a8ad6;
        ((short *)pkt)[4] = x;
        ((short *)pkt)[5] = y;
        ((short *)pkt)[6] = x + 6;
        ((short *)pkt)[7] = y;
        ((short *)pkt)[8] = x;
        ((short *)pkt)[9] = y + gauge->lifeLength;
        ((short *)pkt)[10] = x + 6;
        ((short *)pkt)[11] = y + gauge->lifeLength;
        pkt += 7;
        pkt[0] = PACKET_TAG(pkt + 7, 5);
        pkt[1] = 0x2863deff;
        ((short *)pkt)[4] = x + 1;
        ((short *)pkt)[5] = y;
        ((short *)pkt)[6] = x + 5;
        ((short *)pkt)[7] = y;
        ((short *)pkt)[8] = x + 1;
        ((short *)pkt)[9] = y + gauge->lifeLength;
        ((short *)pkt)[10] = x + 5;
        ((short *)pkt)[11] = y + gauge->lifeLength;
        pkt += 7;
    }
    cursor = (PacketCursor *)&g_nextPacket;
    pkt[-7] = *ot | 0x05000000;
    *ot = PACKET_LINK(cursor->packet);
    cursor->packet = pkt;
}

/* JP 0x800BBEFC; US 0x800BBFC4 */
void ShowBottomLifeGauge(EntityBody *owner, char type, uint8_t shift, uint32_t color)
{
    Gauge *gauge;
    int i;
    int remaining;
    int frameStyle;
    int count;
    count = 0;
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->owner == owner)
            return;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    i = 2;
    do {
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->kind == 4)
            count++;
        gauge++;
        remaining = i;
        i--;
    } while (remaining != 0);
    gauge = g_lifeGauges;
    for (i = 0; i < 3; gauge++, i++) {
        if (GAUGE_DATA(gauge)->signedFlags.flags == 0) {
            gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
            gauge->stackIndex = count;
            gauge->kind = 4;
            gauge->frameStyle = type + 7;
            gauge->colorData.bytes.red = (uint8_t)color & 0xfe;
            gauge->colorData.bytes.green = (uint8_t)(color >> 8) & 0xfe;
            gauge->colorData.bytes.blue = (uint8_t)(color >> 16) & 0xfe;
            gauge->colorData.bytes.lifeShift = shift;
            gauge->drainDelay = 0;
            gauge->maxLength = (short)owner->maxLife >> shift;
            gauge->drainLength = owner->life >> shift;
            gauge->owner = owner;
            gauge->x = -(gauge->maxLength + 44);
            frameStyle = g_bottomGaugeFrameStyle;
            gauge->clut = g_gaugeFrameCluts[frameStyle];
            gauge->lastLife = owner->life;
            return;
        }
    }
}

/* 0x8003B914 */
void ShowMissionBanner(uint16_t screenX, uint16_t screenY, int banner)
{
    int i;
    BannerPieceSource *pieces;
    MissionBannerRecord *settings;
    BannerSprites *record = &g_sceneSpriteRecord;
    pieces = (g_englishVersion ? g_missionBannerPieces : g_missionBannerPiecesJapanese)[banner];
    record->active = 1;
    record->mode = (uint8_t)banner;
    settings = &(g_englishVersion ? g_missionBanners : g_missionBannersJapanese)[banner];
    record->ox = screenX;
    record->oy = screenY;
    record->count = settings->count;
    record->tpage.h[0] = settings->firstWord;
    record->tpage.h[1] = settings->secondWord;
    record->pad2 = 0;
    record->src = pieces;
    for (i = 0; i < record->count; i++, pieces++) {
        record->e[i].r = pieces->r;
        record->e[i].ang = pieces->ang;
    }
}
