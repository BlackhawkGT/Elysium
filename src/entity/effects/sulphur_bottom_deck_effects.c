#include "draw_env.h"
#include "effect_ellipse.h"
#include "entity.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "packet_tags.h"
#include "parachute_cord_drawing.h"
#include "random.h"
#include "scalar_types.h"
#include "ps1_libc.h"
#include "sprite_row_style.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_effect_data.h"
#include "units.h"
#include "zimmerman_glyde_gun.h"
#include <INLINE_C.H>

/* 0x800F9A94 */
PlacementStyle g_sulphurBottomDeckSpriteRowStyles[4] = {
    { -384, 0, 512, 128 },
    { -384, 0, 768, 256 },
    { -512, 0, 1024, 256 },
    { -512, 0, 1024, 512 },
};

/* 0x800F9AB4 */
PlacementStyle g_sulphurBottomDeckRaisedSpriteRowStyles[4] = {
    { -2304, 0, 512, 128 },
    { -1920, 0, 768, 256 },
    { -1792, 0, 1024, 256 },
    { -2048, 0, 1024, 512 },
};

/* 0x800F9AD4 */
uint32_t g_sulphurBottomDeckSpriteRowFrameUVs[4] = {
    0,
    48,
    96,
    48,
};

/* 0x800F9AE4 */
SulphurBottomDeckSpriteTexture g_sulphurBottomDeckAnimatedSpriteTexture = {
    { 48, 96, 144, 0 },
    { 0, 0, 0, 48 },
};

/* 0x800F9AEC */
int32_t g_sulphurBottomDeckFlashRayAngles[16] = {
    0, 6, 18, 25, 32, 38, 49, 56, 65, 72, 80, 87, 94, 102, 111, 120,
};

/* 0x800F9B2C */
int32_t g_sulphurBottomDeckFlashRayRadii[16] = {
    34, 29, 32, 28, 33, 26, 32, 30, 13, 16, 12, 16, 14, 17, 10, 16,
};

/* 0x800F2CA8 */
void SulphurBottomDeckUnit_DrawAnimatedSpriteRows(Unit *self)
{
    CounterUnitData *data;
    PlacementStyle *style;
    unsigned int side;
    unsigned int segment;
    int size;
    int frameUV;
    int *packet;
    short point[3];
    data = COUNTER_UNIT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->timer = 0;
        data->valueData.value = (signed char)self->spawn.settings.spawnSetting2 << 2;
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
        style = &g_sulphurBottomDeckSpriteRowStyles[(signed char)self->spawn.settings.spawnSetting];
    } else {
        style = &g_sulphurBottomDeckRaisedSpriteRowStyles[(signed char)self->spawn.settings.spawnSetting];
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting3 == 0) {
        MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, 0, style->offset);
    } else {
        MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, style->offset, 0);
    }
    /* The packet cursor lives in the PS1's small fast memory. */
    packet = (int *)g_nextEffectPacket;
    for (side = 0; side < 2; side++) {
        point[0] = self->position.x;
        point[1] = self->position.y;
        point[2] = self->position.z;
        if (side == 0) {
            segment = 0;
            size = style->startSize;
        } else {
            segment = 1;
            size = style->startSize - style->sizeStep;
            MoveShortPositionAtHeading(point, self->extra.heading, 0, 0, (style->startSize - style->sizeStep) * 8);
        }
        for (; segment < 8; segment++) {
            frameUV = g_sulphurBottomDeckSpriteRowFrameUVs[(segment + ((short)data->timer >> 2)) & 3];
            packet[1] = 0x2e202020;
            packet[2] = ((uint32_t)(uint16_t)point[1] << 16) | (uint16_t)point[0];
            packet[4] = point[2];
            packet[3] = frameUV + 0x7c910030;
            packet[5] = frameUV + 0x2e005f;
            packet[7] = frameUV + 0x2f30;
            packet[9] = frameUV + 0x2f5f;
            packet[6] = size;
            packet[8] = 0;
            packet += 10;
            size -= style->sizeStep - (self->spawn.settings.spawnSetting4 & 0xf);
            MoveShortPositionAtHeading(point, self->extra.heading, 0, 0, side == 0 ? -(size * 8) : size * 8);
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
    data->timer++;
}

/* 0x800F2BC0 */
void SulphurBottomDeckUnit_DrawScrollingSprite(Unit *self)
{
    PaddedShortVector position;
    int textureLeft;
    int textureRight;
    uint8_t *scroll;
    uint32_t *packet;
    scroll = self->data.bytes;
    if (self->state == 0) {
        *scroll = 0;
        self->state = 1;
        self->spawnFlags |= SPAWN_LATE_UPDATE;
        return;
    }
    *scroll += 32;
    textureLeft = *scroll;
    position.x = self->position.x;
    position.y = self->position.y;
    position.z = self->position.z;
    position.pad = self->extra.heading;
    packet = (uint32_t *)g_nextEffectPacket;
    packet[1] = 0x2e606060;
    /* Packed coordinates keep their low 16 bits when y is negative. */
    packet[2] = ((uint32_t)position.y << 16) | (position.x & 0xffff);
    packet[4] = position.z & 0xffff;
    packet[3] = textureLeft | 0x7cd24000;
    textureRight = textureLeft + 0x1f;
    packet[5] = textureRight | 0x2f4000;
    packet[7] = textureLeft | 0x5f00;
    packet[9] = textureRight | 0x5f00;
    packet[6] = position.pad;
    packet[8] = 0;
    g_nextEffectPacket += 10;
}

/* 0x800F2F20 */
void SulphurBottomDeckUnit_DrawAnimatedSprite(Unit *self)
{
    CounterUnitData *data = COUNTER_UNIT_DATA(self);
    uint32_t seed;
    if (self->state == 0) {
        data->valueData.bytes.frame = 0;
        self->state = 1;
        self->spawnFlags |= SPAWN_LATE_UPDATE;
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = seed;
        data->valueData.bytes.frame = seed & 0x1f;
    } else {
        ShortVector point;
        uint32_t *packet;
        uint32_t frame = data->valueData.bytes.frame;
        /* The first random frame can read past the texture into the ray angles. */
        const uint8_t *texture = (const uint8_t *)&g_sulphurBottomDeckAnimatedSpriteTexture;
        int textureRight;
        int textureU = texture[frame >> 2];
        int textureV = texture[(frame >> 2) + sizeof(g_sulphurBottomDeckAnimatedSpriteTexture.textureU)];
        int textureVShift;
        data->valueData.bytes.frame = (frame + 1) & 0xf;
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        packet = g_nextEffectPacket;
        packet[1] = 0x2e808080;
        textureRight = textureU + 0x2f;
        textureVShift = textureV << 8;
        packet[2] = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
        packet[4] = (uint16_t)point.z;
        packet[3] = textureU | (EFFECT_SPRITE_PALETTE_BITS << 8);
        packet[3] = textureVShift | packet[3];
        packet[5] = textureRight | 0x4e0000;
        packet[5] = textureVShift | packet[5];
        packet[7] = ((textureV + 0x2f) << 8) | textureU;
        packet[9] = ((textureV + 0x2f) << 8) | textureRight;
        packet[6] = 0x80;
        packet[8] = 0;
        g_nextEffectPacket += 10;
    }
}

/* 0x800F3054 */
void SulphurBottomDeckUnit_DrawFadingGlowDisk(Unit *self)
{
    uint32_t color;
    int radiusX;
    int radiusY;
    uint32_t *ot;
    EllipsePoint center;
    EllipsePoint previousPoint;
    EllipsePoint point;
    int brightness;
    uint32_t *packet;
    int i;
    GlowDiskUnitData *data;

    data = GLOW_DISK_UNIT_DATA(self);
    switch (self->state) {
        case 0:
            if (self->step == 0) {
                if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
                    data->timer = 32;
                } else {
                    data->timer = 0;
                }
                self->step++;
            }
            brightness = data->timer * 2;
            if (data->timer == 32) {
                self->state = 1;
                self->step = 0;
            }
            break;
        case 1:
            if (self->step == 0) {
                data->timer = 0;
                self->step++;
            }
            brightness = 64;
            if (self->subPhase != 0) {
                self->state = 2;
                self->step = 0;
            }
            break;
        default:
            if (self->step == 0) {
                data->timer = 0;
                self->step++;
            }
            brightness = 64 - (data->timer << 1);
            if (data->timer == 32) {
                RemoveUnit(self);
                return;
            }
            break;
    }
    if (brightness == 64) {
        color = 0x306060;
    } else {
        color = (brightness * 96) >> 6;
        color |= (color << 8) | ((color << 15) & 0xff0000);
    }
    TransformPlayerRenderVector(&self->position.x, &center.x);
    radiusY = ProjectRenderVector(&self->position.x, (signed char)self->spawn.settings.spawnSetting * 4, 0);
    radiusX = ProjectRenderVector(&self->position.x, (signed char)self->spawn.settings.spawnSetting2 * 4, 0);
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x3e);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + 2, 1);
    packet += 2;
    previousPoint.x = center.x;
    previousPoint.y = radiusY + center.y;
    for (i = 0; i < 64; i++) {
        point.x = g_sinTable64[(i + 1) & 0x3f] * radiusX / 4096 + center.x;
        point.y = g_cosTable64[(i + 1) & 0x3f] * radiusY / 4096 + center.y;
        memcpy(&((POLY_G3 *)packet)->x0, &previousPoint, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x1, &center, sizeof(center));
        memcpy(&((POLY_G3 *)packet)->x2, &point, sizeof(point));
        HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
        PRIM_RGBC((POLY_G3 *)packet) = 0x32000000;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = color;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0;
        ((POLY_G3 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), 6);
        packet += GPU_PACKET_WORDS(POLY_G3);
        previousPoint = point;
    }
    packet -= GPU_PACKET_WORDS(POLY_G3);
    *packet = PACKET_TAG(PACKET_AT(*ot), 6);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(POLY_G3);
    g_nextPacket = packet;
    data->timer++;
}

/* 0x800F338C */
void SulphurBottomDeckUnit_DrawFlashWithRays(Unit *self)
{
    int matrix[8];
    short screenPoint[2];
    SVECTOR points[3];
    VECTOR viewPosition;
    int gteFlag;
    FlashRaysUnitData *data;
    uint32_t *spritePacket;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *ot;
    int fade;
    int red;
    int green;
    int blue;
    int shift;
    unsigned i;
    int angle;
    int leftAngle;
    int rightAngle;
    int innerRadius;
    int outerRadius;
    int depth;
    int halfRadius;

    data = FLASH_RAYS_UNIT_DATA(self);
    if (self->state == 0) {
        data->timer = 32;
        data->radius = 16;
        self->state++;
    }
    if (data->radius < 64) {
        data->radius += 16;
    } else if (--data->timer == 0) {
        RemoveUnit(self);
        return;
    }
    points[0].x = self->position.x << g_mapScaleShift;
    points[0].y = self->position.y << g_mapScaleShift;
    points[0].z = self->position.z << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4)) {
        return;
    }
    if (viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    gte_stflg(&gteFlag);
    if (gteFlag < 0) {
        return;
    }
    gte_stsxy(screenPoint);
    if (!IN_WIDE_RANGE(screenPoint[0], 352, 1024)) { /* widescreen */
        return;
    }
    if ((uint16_t)(screenPoint[1] + 136) > 1024) {
        return;
    }
    spritePacket = g_nextEffectPacket;
    packet = g_nextPacket;
    firstPacket = packet;
    fade = (data->timer - 6) * 32;
    if (fade > 0) {
        red = fade * 255 >> 8;
        if (red > 255) {
            red = 255;
        }
        spritePacket[1] = red << 16 | 0xf0000000;
        spritePacket[3] = 0x22000000;
        spritePacket[2] = (uint16_t)self->position.x | self->position.y << 16;
        spritePacket[4] = (uint16_t)self->position.z | 0x20000;
        spritePacket[5] = data->radius * 0x30000 | data->radius;
        spritePacket[0] = 0x4000;
        spritePacket[7] = red << 16 | 0xf0000000;
        spritePacket[9] = red << 16 | 0x22000000;
        spritePacket[8] = (uint16_t)self->position.x | self->position.y << 16;
        spritePacket[10] = (uint16_t)self->position.z | 0x20000;
        spritePacket[11] = data->radius << 16;
        spritePacket[6] = 0x4000;
        spritePacket += 12;
    }
    fade = (data->timer - 6) * 64;
    if (fade > 0) {
        red = fade * 127 >> 8;
        if (red > 255) {
            red = 255;
        }
        green = fade * 255 >> 8;
        if (green > 255) {
            green = 255;
        }
        /* The original has a loop here that runs once. */
        for (;;) {
            blue = green;
            halfRadius = data->radius >> 1;
            spritePacket[1] = red | 0xf0000000 | green << 8 | blue << 16;
            spritePacket[3] = 0x22000000;
            spritePacket[2] = (uint16_t)self->position.x | self->position.y << 16;
            spritePacket[4] = (uint16_t)self->position.z | 0x20000;
            spritePacket[5] = halfRadius * 0x30000;
            spritePacket[0] = 0x4000;
            break;
        }
        spritePacket += 6;
    }
    fade = (data->timer - 5) * 64;
    if (fade > 0) {
        red = fade * 127 >> 8;
        if (red > 255) {
            red = 255;
        }
        green = fade * 255 >> 8;
        if (green > 255) {
            green = 255;
        }
        /* The original has a loop here that runs once. */
        for (;;) {
            blue = green;
            halfRadius = data->radius >> 1;
            spritePacket[1] = red | 0xf0000000 | green << 8 | blue << 16;
            spritePacket[3] = 0x22000000;
            spritePacket[2] = (uint16_t)self->position.x | self->position.y << 16;
            spritePacket[4] = (uint16_t)self->position.z | 0x20000;
            spritePacket[5] = halfRadius << 17;
            spritePacket[0] = 0x4000;
            break;
        }
        spritePacket += 6;
    }
    fade = (data->timer - 6) * 32;
    if (fade > 0) {
        matrix[0] = 4096;
        matrix[2] = 4096;
        matrix[4] = 4096;
        matrix[1] = 0;
        matrix[3] = 0;
        matrix[5] = 0;
        matrix[6] = 0;
        matrix[7] = 0;
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        packet[1] = 0xe1000220;
        packet[2] = 0;
        packet[0] = PACKET_TAG(packet + 3, 2);
        packet += 3;
        red = fade * 127 >> 8;
        if (red > 255) {
            red = 255;
        }
        green = blue = red;
        shift = 12 - g_mapScaleShift;
        points[2].x = viewPosition.x;
        points[2].y = viewPosition.y;
        points[0].z = points[1].z = points[2].z = viewPosition.z;
        for (i = 0; i < 8; i++, packet += 9) {
            angle = g_sulphurBottomDeckFlashRayAngles[i];
            leftAngle = (angle - 16) & 0x3f;
            rightAngle = (angle + 16) & 0x3f;
            outerRadius = (data->radius + 8 + g_sulphurBottomDeckFlashRayRadii[i]) * 4;
            innerRadius = data->radius >> 1;
            points[0].x = (innerRadius * g_cosTable64[leftAngle] >> shift) + viewPosition.x;
            points[0].y = (innerRadius * g_sinTable64[leftAngle] >> shift) + viewPosition.y;
            points[1].x = (outerRadius * g_cosTable64[angle] >> shift) + viewPosition.x;
            points[1].y = (outerRadius * g_sinTable64[angle] >> shift) + viewPosition.y;
            gte_ldv3c(points);
            GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0;
            GPU_PACKET_FIELD(packet, POLY_G4, r2) = red | green << 8 | blue << 16;
            GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0;
            gte_stsxy3_g3(packet);
            points[0].x = (innerRadius * g_cosTable64[rightAngle] >> shift) + viewPosition.x;
            points[0].y = (innerRadius * g_sinTable64[rightAngle] >> shift) + viewPosition.y;
            gte_ldv0(points);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
        }
        g_nextPacket = packet;
        depth = (viewPosition.z - ((outerRadius > innerRadius ? outerRadius : innerRadius) >> 1)) >> 2;
        if (depth <= 0) {
            depth = 1;
        }
        ot = g_orderingTable + depth;
        packet[-9] = *ot | 0x8000000;
        *ot = PACKET_ADDRESS(firstPacket);
        green >>= 1;
        blue >>= 1;
        for (i = 8; i < 16; i++) {
            leftAngle = g_sulphurBottomDeckFlashRayAngles[i];
            outerRadius = (g_sulphurBottomDeckFlashRayRadii[i] + 24) * 2 + data->radius * 4;
            spritePacket[1] = green << 8 | 0xf0000000 | blue << 16;
            spritePacket[3] = 0x22000000;
            spritePacket[2] = (uint16_t)self->position.x | self->position.y << 16;
            spritePacket[4] = (uint16_t)self->position.z;
            spritePacket[5] = outerRadius << 16;
            spritePacket[0] = (leftAngle + 1) | (leftAngle + 2) << 8;
            spritePacket[7] = blue << 16 | 0xf0000000;
            spritePacket[9] = 0x22000000;
            spritePacket[8] = (uint16_t)self->position.x | self->position.y << 16;
            spritePacket[10] = (uint16_t)self->position.z;
            spritePacket[11] = outerRadius << 16;
            spritePacket[6] = leftAngle | (leftAngle + 3) << 8;
            spritePacket += 12;
        }
    }
    g_nextEffectPacket = spritePacket;
}

extern UnitFunc g_sulphurBottomDeckUnitVariants[];

/* 0x800F2B84 */
void UpdateSulphurBottomDeckUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_sulphurBottomDeckUnitVariants, variant)(self);
}

/* 0x800F3D0C */
void SulphurBottomDeckUnit_DrawFlickeringGlowDisk(Unit *self)
{
    short *position;
    int radiusY;
    int radiusX;
    int i;
    uint32_t *ot;
    uint32_t *packet;
    EllipseCenter center;
    EllipsePoint previousPoint;
    EllipsePoint point;
    uint32_t color = 0xc0c0c0;

    position = (short *)&self->position;
    TransformPlayerRenderVector(position, &center.x);
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        radiusY = ProjectRenderVector(
            position, (short)((signed char)self->spawn.settings.spawnSetting + (g_frameCounter & 1)) * 4, 0);
        radiusX = ProjectRenderVector(
            position, (short)((signed char)self->spawn.settings.spawnSetting2 + (g_frameCounter & 1)) * 4, 0);
    } else {
        radiusY = ProjectRenderVector(position, (signed char)self->spawn.settings.spawnSetting * 4, 0);
        radiusX = ProjectRenderVector(position, (signed char)self->spawn.settings.spawnSetting2 * 4, 0);
    }
    ot = &g_currentDrawBuffer->orderingTable[2];
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, 0x3e);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + 2, 1);
    packet += 2;
    previousPoint.x = center.x;
    previousPoint.y = center.y + radiusY;
    for (i = 0; i < 64; i++) {
        point.x = center.x + g_sinTable64[(i + 1) & 0x3f] * radiusX / 4096;
        point.y = center.y + g_cosTable64[(i + 1) & 0x3f] * radiusY / 4096;
        memcpy(&((POLY_G3 *)packet)->x0, &previousPoint, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x1, &center, sizeof(previousPoint));
        memcpy(&((POLY_G3 *)packet)->x2, &point, sizeof(point));
        HookCornersMadeFrom(packet, 7, &center); /* frame interpolation */
        PRIM_RGBC((POLY_G3 *)packet) = 0x32000000;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 1) = color;
        PRIM_VERTEX_COLOR((POLY_G3 *)packet, 2) = 0;
        ((POLY_G3 *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(POLY_G3), 6);
        packet += GPU_PACKET_WORDS(POLY_G3);
        previousPoint = point;
    }
    packet -= GPU_PACKET_WORDS(POLY_G3);
    ((POLY_G3 *)packet)->tag = PACKET_TAG(PACKET_AT(*ot), 6);
    *ot = PACKET_ADDRESS(g_nextPacket);
    packet += GPU_PACKET_WORDS(POLY_G3);
    g_nextPacket = packet;
}

/* 0x800F3BF0 */
void SulphurBottomDeckUnit_PulseScreenTint(Unit *self)
{
    uint32_t *packet;
    SulphurBottomDeckTintData *data;

    data = SULPHUR_BOTTOM_DECK_TINT_DATA(self);
    if (self->step == 0) {
        data->color = 0x4000;
        data->brightening = 0;
        self->step++;
    }
    if (data->brightening != 0) {
        if ((data->color += 0x400) == 0x4000) {
            data->brightening = 0;
        }
    } else {
        if ((data->color -= 0x400) == 0x4000) {
            data->brightening = 1;
        }
    }
    packet = g_nextPacket;
    setDrawTPage(packet, 1, 1, (signed char)self->spawn.settings.spawnSetting4 << 5 | 0x1e);
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    packet[1] = data->color | 0x62000000;
    packet[2] = 0;
    packet[3] = 0xf00140;
    packet[0] = g_currentDrawBuffer->orderingTable[1] | 0x3000000;
    g_currentDrawBuffer->orderingTable[1] = PACKET_ADDRESS(g_nextPacket);
    packet += 4;
    g_nextPacket = packet;
}
