#include "angles.h"
#include "collision_state.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "electric_ball.h"
#include "entity.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "gauge_updates.h"
#include "gauges.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "libgpu.h"
#include "lock_on_reticle.h"
#include "main_video_task.h"
#include "minimap_runtime_state.h"
#include "mission_banner.h"
#include "model_matrix_work.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "sine_cosine_table.h"
#include "state_tables.h"
#include "texture_pages.h"
#include "texture_value_animation.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include <INLINE_C.H>
#include "scene_functions.h"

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

void UpdateMinimapSlide(void);
extern void (*g_minimapDrawer)(void);

#define g_minimapSetting (g_gameplayState.minimapSetting)
#define g_specialWeaponMode (g_player.specialWeaponMode)

/* 0x800BB24C */
void UpdateHud(void)
{
    if (g_dangerWarning != 0) {
        if (g_specialWeaponMode == 0) {
            g_dangerWarning = -1;
        } else if (g_dangerWarning == 1) {
            PlaySoundAlways(0x88);
            g_dangerWarning++;
        }
    }
    UpdateGauges();
    UpdateMinimapSlide();
}

/* 0x800BB2C8 */
void DrawHud(void)
{
    DrawGauges();
    if (g_minimapDrawer != 0) {
        MINIMAP_ON_ITS_SIDE(g_minimapDrawer()); /* widescreen */
    }
}

/* 0x800BB304 */
void UpdateMinimapSlide(void)
{
    Minimap *minimap = &g_minimapRuntimeState;
    uint8_t flags = minimap->flags.bytes.flags;
    if ((flags & 1) == 0) {
        return;
    }
    if (g_minimapSetting == 0 || (flags & 2) == 0) {
        if (minimap->startup.bytes.state == 0) {
            return;
        }
        minimap->startup.bytes.state = 3;
    }
    switch (minimap->startup.bytes.state) {
        case 0:
            if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0) {
                minimap->startup.bytes.state = 1;
            }
            break;
        case 1:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                minimap->startup.bytes.state = 3;
                break;
            }
            minimap->position.halves.x += 16;
            if (minimap->position.halves.x >= 12) {
                minimap->position.halves.x = 12;
                minimap->startup.bytes.state = 2;
            }
            break;
        case 2:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                minimap->startup.bytes.state = 3;
            }
            break;
        case 3:
            if (g_eventSceneFlags == 0 && g_screenFadeDirection == 0 && g_dialogueEvent.active == 0) {
                minimap->startup.bytes.state = 1;
            }
            minimap->position.halves.x -= 16;
            if (minimap->position.halves.x <= -136) {
                minimap->position.halves.x = -136;
                minimap->startup.bytes.state = 0;
            }
            break;
    }
}

/* 0x800DC19C */
GaugeSlide g_gaugeSlides[5] = {
    /* 0 */ { 0, 8, 6, -46 },
    /* 1 */ { 1, -8, 282, 330 },
    /* 2 */ { 1, -8, 282, 322 },
    /* 3 */ { 1, -16, 304, 464 },
    /* 4 */ { 0, 16, 44, -204 },
};

/* 0x800BD6CC */
void SlideGauge(Gauge *gauge)
{
    GaugeSlide *slide;
    slide = &g_gaugeSlides[gauge->kind];
    switch (gauge->slide) {
        case GAUGE_HIDDEN:
            break;
        case GAUGE_SLIDING_IN:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                gauge->slide = GAUGE_SLIDING_OUT;
                break;
            }
            gauge->x += slide->speed;
            if (slide->flag != 0) {
                if (gauge->x > slide->max) {
                    break;
                }
            } else if (gauge->x < slide->max) {
                break;
            }
            gauge->x = slide->max;
            gauge->slide = GAUGE_SHOWN;
            break;
        case GAUGE_SHOWN:
            if (g_eventSceneFlags != 0 || g_screenFadeDirection != 0 || g_dialogueEvent.active != 0) {
                gauge->slide = GAUGE_SLIDING_OUT;
            }
            break;
        case GAUGE_SLIDING_OUT:
            gauge->x -= slide->speed;
            if (slide->flag != 0) {
                if (gauge->x < slide->min) {
                    break;
                }
            } else if (gauge->x > slide->min) {
                break;
            }
            gauge->x = slide->min;
            gauge->slide = GAUGE_HIDDEN;
            break;
    }
}

typedef union GaugeSpriteWords {
    SPRT sprite;
    struct {
        uint32_t tag;
        uint32_t colorCode; /* color, with the command in the top byte */
        uint32_t xy;
        uint32_t uvClut;
        uint32_t size; /* width (low half) and height (high half) */
    } packed;
} GaugeSpriteWords;
typedef union GaugeQuadWords {
    POLY_FT4 quad;
    struct {
        uint32_t tag;
        uint32_t colorCode;
    } packed;
} GaugeQuadWords;
typedef union GaugeFramePartWords {
    GaugeFramePart part;
    struct {
        uint32_t placement;
        uint16_t uv;
        uint16_t size;
    } texture;
} GaugeFramePartWords;

/* 0x800BD868 */
uint32_t *DrawGaugeFrame(Gauge *gauge, uint32_t *packet, int screenY)
{
    short y = screenY;
    GaugeFramePart *part;
    uint32_t mode;
    uint32_t sub;
    int partCount;
    int i;
    int x;
    uint32_t partWidth;
    uint32_t height;
    short x2;

    mode = g_gaugeFrameStyles[gauge->frameStyle].mode;
    sub = g_gaugeFrameStyles[gauge->frameStyle].sub;
    partCount = g_gaugeFrameStyles[gauge->frameStyle].partCount;
    part = &g_gaugeFrameParts[g_gaugeFrameStyles[gauge->frameStyle].firstPart];
    x = gauge->x;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(INTERFACE_TEXTURE_PAGE, 0, 0);
    packet += 2;
    for (i = 0; i < partCount; part++, i++) {
        if (part->kind != 0) {
            uint8_t dy;
            x += part->dx;
            dy = part->dy;
            ((GaugeSpriteWords *)packet)->sprite.tag = PACKET_TAG(packet + 5, 4);
            ((GaugeSpriteWords *)packet)->packed.colorCode = 0x64808080;
            y -= (signed char)dy;
            ((GaugeSpriteWords *)packet)->packed.xy = ((uint32_t)y << 16) | (uint16_t)x;
            ((GaugeSpriteWords *)packet)->packed.uvClut =
                (gauge->clut << 16) | ((GaugeFramePartWords *)part)->texture.uv;
            ((GaugeSpriteWords *)packet)->packed.size = (part->h << 16) | part->w;
            packet += 5;
        } else {
            switch (mode) {
                case 0:
                    partWidth = part->w;
                    height = gauge->maxLength - sub;
                    x += part->dx;
                    y -= height;
                    break;
                case 1:
                    partWidth = gauge->maxLength - sub;
                    height = part->h;
                    x -= partWidth;
                    y += (signed char)part->dy;
                    break;
                default:
                    partWidth = gauge->maxLength - sub;
                    height = part->h;
                    x += part->dx;
                    y += (signed char)part->dy;
                    break;
            }
            ((GaugeQuadWords *)packet)->quad.tag = PACKET_TAG(packet + 10, 9);
            ((GaugeQuadWords *)packet)->packed.colorCode = 0x2c808080;
            ((GaugeQuadWords *)packet)->quad.x0 = x;
            ((GaugeQuadWords *)packet)->quad.y0 = y;
            x2 = x + partWidth;
            ((GaugeQuadWords *)packet)->quad.x1 = x2;
            ((GaugeQuadWords *)packet)->quad.y1 = y;
            ((GaugeQuadWords *)packet)->quad.x2 = x;
            ((GaugeQuadWords *)packet)->quad.y2 = y + height;
            ((GaugeQuadWords *)packet)->quad.x3 = x2;
            ((GaugeQuadWords *)packet)->quad.y3 = y + height;
            setUVWH(&((GaugeQuadWords *)packet)->quad, part->u, part->v, part->w, part->h);
            setTPage(&((GaugeQuadWords *)packet)->quad, 0, 0, 832, 0);
            ((GaugeQuadWords *)packet)->quad.clut = gauge->clut;
            packet += 10;
            if (mode == 2) {
                x += partWidth;
            }
        }
    }
    return packet;
}

#define g_specialWeaponGaugeFrameColor (g_gaugeFrameParts[8].pad)

/* 0x800BC0B0 */
void ResetGauges(void)
{
    Gauge *gauge;

    /* The cleared range runs 0x29C bytes past the start of the gauges, into the data stored after them. */
    ClearGauges();
    gauge = &g_gauges[0];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 0;
    gauge->frameStyle = 0;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = -38;
    gauge = &g_gauges[1];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 1;
    gauge->frameStyle = 1;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = 314;
    gauge = &g_gauges[2];
    gauge->flags = GAUGE_UPDATE | GAUGE_DRAW;
    gauge->kind = 2;
    gauge->frameStyle = 2;
    gauge->maxLength = 62;
    gauge->owner = (EntityBody *)&g_player;
    gauge->x = 314;
    gauge->clut = *(g_gaugeFrameCluts + g_specialWeaponGaugeFrameColor);
}

/* 0x8003BC68 */
void DrawLockOnReticle(void)
{
    Player *player = &g_player;
    VECTOR viewPoint;
    ModelPartMatrixCopy *matrix;
    EntityPosition playerPoint;
    SVECTOR points[3];
    SVECTOR sxy;
    int flag;
    int lockOnTimer;
    int shift;
    int endAngle;
    if (player->lockOnIndex != 0 && g_eventSceneFlags == 0) {
        lockOnTimer = player->lockOnSoundTimer;
        if (lockOnTimer <= 0) {
            points[0].x = player->lockOnAimPoint.x << g_mapScaleShift;
            points[0].y = player->lockOnAimPoint.y << g_mapScaleShift;
            points[0].z = player->lockOnAimPoint.z << g_mapScaleShift;
        } else {
            points[0].x =
                (player->lockOnAimPoint.x + lockOnTimer * (g_cameraState.position.x - player->lockOnAimPoint.x) / 8)
                << g_mapScaleShift;
            points[0].y =
                (player->lockOnAimPoint.y + lockOnTimer * (g_cameraState.position.y - player->lockOnAimPoint.y) / 8)
                << g_mapScaleShift;
            points[0].z =
                (player->lockOnAimPoint.z + lockOnTimer * (g_cameraState.position.z - player->lockOnAimPoint.z) / 8)
                << g_mapScaleShift;
        }
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        gte_ldv0(&points[0]);
        gte_rt();
        gte_stlvnl(&viewPoint);
        if (viewPoint.z <= g_pointDrawDistance * 4 && viewPoint.z >= 48) {
            gte_rtps_b();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stsxy(&sxy);
                if (IN_WIDE_RANGE(sxy.x, 352, 1024) && (uint16_t)(sxy.y + 136) <= 1024) { /* widescreen */
                    uint32_t colorMask;
                    uint32_t mode;
                    uint32_t color;
                    int outerRadius;
                    int innerRadius;
                    int angle;
                    uint32_t tag;
                    uint32_t *start;
                    EffectPacket *effectPacket;
                    uint32_t *packet;
                    uint32_t *ot;
                    ReticlePiece *piece;
                    int i;
                    int startAngle;
                    uint32_t outerColor;
                    shift = g_mapScaleShift + 16;
                    playerPoint.x.value = player->lockOnAimPoint.x << shift;
                    playerPoint.y.value = player->lockOnAimPoint.y << shift;
                    playerPoint.z.value = player->lockOnAimPoint.z << shift;
                    /* Out of buster range, the mask keeps only the red part of the color. */
                    colorMask = GetDistance3D(&player->position.coordinates, &playerPoint) >
                                        GetWeaponRange(player, ITEM_MEGA_BUSTER) * 128 + 64
                                    ? 0xff
                                    : 0xffff;
                    piece = g_specialWeaponReticlePieces;
                    tag = (g_frameCounter & 0x1f) << 17;
                    start = g_nextPacket;
                    packet = start;
                    effectPacket = (EffectPacket *)g_nextEffectPacket;
                    if (player->specialWeaponMode) {
                        for (i = 0; i < 8; i++, piece++) {
                            color = piece->color;
                            outerColor = piece->outerColor;
                            if (lockOnTimer > 0) {
                                color >>= 2;
                                outerColor >>= 2;
                            }
                            effectPacket->c = color | 0xf0000000;
                            memcpy(&effectPacket->xy, &points[0], sizeof(effectPacket->xy));
                            effectPacket->mode = outerColor | 0x22000000;
                            FIEffectColorsJumped(effectPacket, 1); /* frame interpolation */
                            effectPacket->z = (uint16_t)points[0].z | 0x1000000;
                            effectPacket->tex = piece->innerSize | piece->size << 16;
                            effectPacket->tag = (piece->startAngle | piece->endAngle << 8) | tag;
                            effectPacket++;
                        }
                        g_nextEffectPacket = (uint32_t *)effectPacket;
                        innerRadius = 112;
                        outerRadius = 144;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = colorMask & 0xa0a0;
                        } else {
                            mode = 0xe1000220;
                            color = colorMask & 0xe0e0;
                        }
                    } else {
                        innerRadius = 96;
                        outerRadius = 128;
                        if (lockOnTimer > 0) {
                            mode = 0xe1000260;
                            color = 0xa0a000;
                        } else {
                            mode = 0xe1000220;
                            color = 0xe0e000;
                        }
                    }
                    FILockOnArrows(&points[0], innerRadius, outerRadius, mode, color, start); /* frame interpolation */
                    matrix = (ModelPartMatrixCopy *)&g_modelViewMatrix;
                    matrix->copy.v[0] = 4096;
                    matrix->copy.v[1] = 0;
                    matrix->copy.v[2] = 4096;
                    matrix->copy.v[3] = 0;
                    matrix->copy.v[4] = 4096;
                    matrix->copy.v[5] = 0;
                    matrix->copy.v[6] = 0;
                    matrix->copy.v[7] = 0;
                    gte_SetRotMatrix(&matrix->matrix);
                    gte_SetTransMatrix(&matrix->matrix);
                    for (i = 0; i < 4; i++) {
                        ((DR_TPAGE *)packet)->code[0] = mode;
                        ((DR_TPAGE *)packet)->tag = PACKET_TAG(packet + 2, 1);
                        packet += 2;
                        angle = i << 10;
                        startAngle = angle - 112;
                        endAngle = angle + 112;
                        shift = 12 - g_mapScaleShift;
                        points[0].x = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[startAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[1].x = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[1].y = (innerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].x = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[2].y = (outerRadius * g_sinCosPairs[angle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        points[2].z = viewPoint.z;
                        points[1].z = viewPoint.z;
                        points[0].z = viewPoint.z;
                        gte_ldv3c(points);
                        gte_rtpt();
                        GPU_PACKET_FIELD(packet, POLY_G4, r0) = color | 0x3a000000;
                        GPU_PACKET_FIELD(packet, POLY_G4, r1) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r2) = color;
                        GPU_PACKET_FIELD(packet, POLY_G4, r3) = color;
                        gte_stsxy3_g4(packet);
                        points[0].x = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][1] >> shift) + viewPoint.x;
                        points[0].y = (outerRadius * g_sinCosPairs[endAngle & ANGLE_MASK][0] >> shift) + viewPoint.y;
                        gte_ldv0(&points[0]);
                        gte_rtps();
                        packet[0] = PACKET_TAG(packet + 9, 8);
                        gte_stsxy(&packet[8]);
                        packet += 9;
                    }
                    g_nextPacket = packet;
                    ot = &g_orderingTable[1];
                    packet[-9] = *ot | 0x8000000;
                    *ot = PACKET_ADDRESS(start);
                }
            }
        }
    }
}

/* 0x800BB074 */
void ResetHud(void)
{
    g_hudState.unused[0] = 0;
    g_hudState.unused[1] = 0;
    g_lifeGaugeFrame = 0;
    ResetGauges();
    g_dangerWarning = 0;
}

/* 0x800DC094 */
uint16_t g_gaugeFrameCluts[4] = {
    0x7FD0,
    0x7FD2,
    0x7FD3,
    0,
};

/* 0x800BBD10 */
void ShowTopLifeGauge(EntityBody *owner, char type, uint8_t shift, uint32_t color)
{
    Gauge *gauge;
    int i;
    int remaining;
    int frameStyle;
    int count;
    count = 0;
    if (g_gameMode == 2)
        return;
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
        if (GAUGE_DATA(gauge)->signedFlags.flags != 0 && gauge->kind == 3)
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
            gauge->kind = 3;
            gauge->frameStyle = type + 3;
            gauge->colorData.bytes.red = (uint8_t)color & 0xfe;
            gauge->colorData.bytes.green = (uint8_t)(color >> 8) & 0xfe;
            gauge->colorData.bytes.blue = (uint8_t)(color >> 16) & 0xfe;
            gauge->colorData.bytes.lifeShift = shift;
            gauge->drainDelay = 0;
            gauge->maxLength = (short)owner->maxLife >> shift;
            gauge->drainLength = owner->life >> shift;
            gauge->owner = owner;
            gauge->x = gauge->maxLength + 336;
            frameStyle = g_topGaugeFrameStyle;
            gauge->clut = g_gaugeFrameCluts[frameStyle];
            gauge->lastLife = owner->life;
            return;
        }
    }
}

/* 0x8003B9C0 */
void HideMissionBanner(void)
{
    *(uint32_t *)&g_sceneSpriteRecord = 0;
}
