#include "gauges.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "world_functions.h"
#include "texture_pages.h"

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
