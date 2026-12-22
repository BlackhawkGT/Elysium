#include "collision_shape.h"
#include "crusher_blast_functions.h"
#include "crusher_blast_initialization.h"
#include "crusher_blast_states.h"
#include "crusher_blast_work.h"
#include "electric_arc.h"
#include "entity.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "gpu_textured_quads.h"
#include "hit_record.h"
#include "libgte.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include <INLINE_C.H>

/* 0x8010A538 */
void UpdateCrusherBlast(Model *self)
{
    g_crusherBlastStates[self->state](self, (CrusherBlastWork *)&self->matrix);
}

/* 0x8010A574 */
void CrusherBlast_Init(Model *self, CrusherBlastWork *blast)
{
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    blast->hit.flags = 0;
    blast->hit.x = self->position.components.x.parts.units;
    blast->hit.z = self->position.components.z.parts.units;
    blast->attack = GetWeaponAttack(&g_player, g_currentSpecialWeapon);
    blast->weaponLevel = (signed char)g_player.weaponLevels[(int)g_currentSpecialWeapon][0];
    self->collisionShape = &g_crusherBlastBox;
    self->entityCollision = 0;
    DrawCrusherBlastRing(self, blast);
    ++self->state;
}

/* 0x8010A8B4 */
void CrusherBlast_TestHits(Model *self, CrusherBlastWork *blast)
{
    struct {
        ShortVector center;
        EntityPosition point;
    } work;
    int halfSize;
    int hit;
    int collisionGroup;
    int damage;
    uint32_t indexBits;
    uint32_t hitSphere;
    EntityPosition *position;

    halfSize = blast->radius >> 1;
    self->collisionShape->minX = self->collisionShape->minY = self->collisionShape->minZ = -halfSize;
    self->collisionShape->maxX = self->collisionShape->maxY = self->collisionShape->maxZ = halfSize;
    collisionGroup = GetEntityCollisionGroup(self->index);
    position = &self->position.coordinates;
    hit = TestLineMapCollision(position, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point = *position;

    work.point.x.value = self->position.components.x.value - (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.x.value = self->position.components.x.value + (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.x.value = self->position.components.x.value;
    work.point.y.value = self->position.components.y.value - (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.y.value = self->position.components.y.value + (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.y.value = self->position.components.y.value;
    work.point.z.value = self->position.components.z.value - (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.point.z.value = self->position.components.z.value + (halfSize << 15);
    hit = TestLineMapCollision(&work.point, position, self->collisionShape, collisionGroup);
    if (hit < 0) {
        QueueMapPieceHit(hit, 4);
    }
    work.center.x = self->position.components.x.parts.units;
    work.center.y = self->position.components.y.parts.units;
    work.center.z = self->position.components.z.parts.units;
    damage = ((uint16_t)blast->attack * blast->timeLeft) / blast->duration;
    indexBits = (uint32_t)self->index << 24;
    hitSphere = (short)(blast->radius >> 2) | (HIT_RECORD_CONTACT_POINT | HIT_CLASS_PLAYER_ATTACK);
    AddHitSphere(&work.center.x, &blast->hit, indexBits | hitSphere, damage | (HIT_HEAVY | HIT_FROM_PLAYER));
}

/* 0x8010A628 */
void CrusherBlast_WaitToDetonate(Model *self, CrusherBlastWork *blast)
{
    Player *player = &g_player;
    uint16_t size;
    int i;
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        size = 0x20 << (signed char)player->weaponLevels[player->currentSpecialWeapon][4];
        blast->style = 0x15;
        blast->timeLeft = blast->duration = size;
        blast->targetRadius = blast->weaponLevel * 96 + 224;
        blast->radius = blast->timeLeft * 3 >> 2;
        for (i = 0; i < 3; i++) {
            blast->orientations[i].pitch = (i == 1) << 10;
            blast->orientations[i].heading = (i == 2) << 10;
            blast->orientations[i].roll = 0;
        }
        DrawCrusherBlastSprite(self, blast);
        DrawCrusherBlastMesh(self, blast);
        PlaySoundAt(SOUND_CRUSHER_BLAST, &self->position.coordinates);
        self->state++;
        return;
    }
    DrawCrusherBlastRing(self, blast);
}

/* 0x8010AB6C */
void DrawCrusherBlastRing(Model *self, CrusherBlastWork *blast)
{
    PaddedShortVector pos;
    ScreenPoint screen;
    ScreenPoint innerPoint;
    ScreenPoint outerPoint;
    short depth;
    short sortDepth;
    int scale;
    int ring;
    int segment;
    int angle;
    int innerRadius;
    int outerRadius;
    POLY_GT4 *packet;
    uint32_t *depthList;

    pos.x = self->position.components.x.parts.units;
    pos.y = self->position.components.y.parts.units;
    pos.z = self->position.components.z.parts.units;
    TransformPlayerRenderVector(&pos.x, &screen.x);
    scale = ProjectRenderVector(&pos.x, 80, &depth);
    if (scale != 0) {
        sortDepth = depth - scale;
        if (sortDepth <= 0) {
            sortDepth = 1;
        }
        packet = (POLY_GT4 *)g_nextPacket;
        for (ring = 0; ring < 2; ring++) {
            angle = (ring * 2 + g_frameCounter) & 3;
            innerRadius = (scale * (ring + 4)) >> 4;
            outerRadius = (scale * (ring + 8)) >> 4;
            innerPoint.x = screen.x + ((innerRadius * g_cosTable64[angle]) >> 12);
            innerPoint.y = screen.y + ((innerRadius * g_sinTable64[angle]) >> 12);
            outerPoint.x = screen.x + ((outerRadius * g_cosTable64[angle]) >> 12);
            outerPoint.y = screen.y + ((outerRadius * g_sinTable64[angle]) >> 12);
            for (segment = 0; segment < 8; segment++) {
                PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 1) = PRIM_VERTEX_COLOR(packet, 2) =
                    PRIM_VERTEX_COLOR(packet, 3) = 0x3e808080;
                PRIM_XY(packet, 0) = *(uint32_t *)&innerPoint;
                PRIM_XY(packet, 1) = *(uint32_t *)&outerPoint;
                PRIM_UV(packet) = 0x7d53a080;
                PRIM_VERTEX_UV(packet, 1) = 0x2fa09f;
                angle = (angle + 8) & 0x3f;
                if (segment != 7) {
                    innerRadius = (scale * ((NEXT_RANDOM2() & 7) + ring + 1)) >> 4;
                    outerRadius = (scale * ((NEXT_RANDOM2() & 7) + ring + 5)) >> 4;
                } else {
                    innerRadius = (scale * (ring + 4)) >> 4;
                    outerRadius = (scale * (ring + 8)) >> 4;
                }
                innerPoint.x = screen.x + ((innerRadius * g_cosTable64[angle]) >> 12);
                innerPoint.y = screen.y + ((innerRadius * g_sinTable64[angle]) >> 12);
                outerPoint.x = screen.x + ((outerRadius * g_cosTable64[angle]) >> 12);
                outerPoint.y = screen.y + ((outerRadius * g_sinTable64[angle]) >> 12);
                depthList = &g_orderingTable[sortDepth];
                ((uint32_t *)packet)[8] = *(uint32_t *)&innerPoint;
                PRIM_XY(packet, 3) = *(uint32_t *)&outerPoint;
                HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
                PRIM_VERTEX_UV(packet, 2) = 0xbf80;
                PRIM_VERTEX_UV(packet, 3) = 0xbf9f;
                packet->tag = *depthList | 0xc000000;
                *depthList = PACKET_ADDRESS(packet);
                packet++;
            }
        }
        g_nextPacket = (uint32_t *)packet;
    }
}

/* 0x8010AED8 */
void DrawCrusherBlastSprite(Model *self, CrusherBlastWork *data)
{
    PaddedShortVector pos;
    PaddedShortVector screen;
    short depth;
    ScreenPoint point;
    ScreenPoint left;
    ScreenPoint right;
    uint32_t *packet;
    uint32_t *depthList;
    int length;
    int width;
    int scale;
    short sortDepth;
    int brightness;
    int i;
    int bend;
    uint32_t ang;
    int seg;
    int shade;
    int dx;
    int dy;
    pos.x = self->position.components.x.parts.units;
    pos.y = self->position.components.y.parts.units;
    pos.z = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(&pos.x, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(&pos.x, data->radius, &depth);
    if (scale == 0) {
        return;
    }
    sortDepth = depth - scale;
    if (sortDepth < 1) {
        sortDepth = 1;
    }
    if (data->timeLeft < 16) {
        brightness = data->timeLeft << 4;
    } else {
        brightness = 0xff;
    }
    packet = g_nextEffectPacket;
    packet[1] = 0xf4000000 | brightness << 16 | brightness << 8 | brightness;
    packet[3] = 0x22000000;
    CopyScreenPoint(&packet[2], &screen); /* frame interpolation */
    packet[4] = 0x20000 | (uint16_t)sortDepth;
    packet[0] = 0x4000;
    packet[5] = (scale * 3 & 0xfffc) << 14;
    packet += 6;
    shade = brightness * 4;
    if (shade > 0xff) {
        shade = 0xff;
    }
    packet[1] = 0xf4000000 | shade << 16 | shade << 8 | shade;
    packet[3] = 0x22000000;
    packet[4] = 0x20000 | (uint16_t)sortDepth;
    packet[5] = (scale & 0xfff8) << 13;
    CopyScreenPoint(&packet[2], &screen); /* frame interpolation */
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
    packet = g_nextPacket;
    for (i = 0; i < 4; i++) {
        point = *(ScreenPoint *)&screen;
        ang = (i * 16 + (NEXT_RANDOM2() & 0xf)) & 0x3f;
        width = (scale * ((NEXT_RANDOM2() & 7) + 8)) >> 7;
        dx = width * g_cosTable64[ang - 0x10 & 0x3f] >> 12;
        dy = width * g_sinTable64[ang - 0x10 & 0x3f] >> 12;
        left.x = point.x + dx;
        right.x = point.x - dx;
        left.y = point.y + dy;
        right.y = point.y - dy;
        for (seg = 3; seg > 0; seg--) {
            length = (scale * ((NEXT_RANDOM2() & 0x1f) + 48)) >> 7;
            point.x += length * g_cosTable64[ang] >> 12;
            point.y += length * g_sinTable64[ang] >> 12;
            shade = brightness * (seg << 5) >> 8;
            packet[1] = packet[4] = 0x3e000000 | shade << 16 | shade << 8 | shade;
            packet[2] = ((PackedScreenPoint *)&left)->word;
            packet[5] = ((PackedScreenPoint *)&right)->word;
            packet[3] = 0x7d53a080;
            packet[6] = 0x2fa09f;
            width = (scale * ((NEXT_RANDOM2() & 7) + 8)) >> 7;
            dx = width * g_cosTable64[ang - 0x10 & 0x3f] >> 12;
            dy = width * g_sinTable64[ang - 0x10 & 0x3f] >> 12;
            left.x = point.x + dx;
            left.y = point.y + dy;
            right.x = point.x - dx;
            right.y = point.y - dy;
            shade = brightness * ((seg - 1) << 5) >> 8;
            packet[7] = packet[10] = 0x3e000000 | shade << 16 | shade << 8 | shade;
            packet[8] = ((PackedScreenPoint *)&left)->word;
            packet[11] = ((PackedScreenPoint *)&right)->word;
            packet[9] = 0xbf80;
            packet[12] = 0xbf9f;
            depthList = &g_orderingTable[sortDepth];
            packet[0] = *depthList | 0xc000000;
            *depthList = PACKET_ADDRESS(packet);
            HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
            packet += 13;
            NEXT_RANDOM2();
            bend = (g_randomSeed & 0xf) - 8;
            if (bend >= 0) {
                bend++;
            }
            ang = ang + (bend * (seg + 1) >> 2) & 0x3f;
        }
    }
    shade = brightness >> 2;
    for (i = 0; i < 2; i++) {
        ang = (i * 2 + g_frameCounter) & 3;
        length = (scale * (i + 4)) >> 4;
        width = (scale * (i + 8)) >> 4;
        point.x = screen.x + ((length * g_cosTable64[ang]) >> 12);
        point.y = screen.y + ((length * g_sinTable64[ang]) >> 12);
        left.x = screen.x + ((width * g_cosTable64[ang]) >> 12);
        left.y = screen.y + ((width * g_sinTable64[ang]) >> 12);
        for (seg = 0; seg < 8; seg++) {
            packet[1] = packet[4] = packet[7] = packet[10] = 0x3e000000 | shade << 16 | shade << 8 | shade;
            packet[2] = ((PackedScreenPoint *)&point)->word;
            packet[5] = ((PackedScreenPoint *)&left)->word;
            packet[3] = 0x7d53a080;
            packet[6] = 0x2fa09f;
            ang = (ang + 8) & 0x3f;
            if (seg != 7) {
                length = (scale * ((NEXT_RANDOM2() & 7) + i + 1)) >> 4;
                width = (scale * ((NEXT_RANDOM2() & 7) + i + 5)) >> 4;
            } else {
                length = (scale * (i + 4)) >> 4;
                width = (scale * (i + 8)) >> 4;
            }
            point.x = screen.x + ((length * g_cosTable64[ang]) >> 12);
            point.y = screen.y + ((length * g_sinTable64[ang]) >> 12);
            left.x = screen.x + ((width * g_cosTable64[ang]) >> 12);
            left.y = screen.y + ((width * g_sinTable64[ang]) >> 12);
            depthList = &g_orderingTable[sortDepth];
            packet[8] = ((PackedScreenPoint *)&point)->word;
            packet[11] = ((PackedScreenPoint *)&left)->word;
            packet[9] = 0xbf80;
            packet[12] = 0xbf9f;
            packet[0] = *depthList | 0xc000000;
            *depthList = PACKET_ADDRESS(packet);
            HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
            packet += 13;
        }
    }
    ang = g_frameCounter & 3;
    length = scale * 8 >> 4;
    point.x = screen.x + (length * g_cosTable64[ang + 60] >> 12);
    width = scale * 14 >> 4;
    point.y = screen.y + (length * g_sinTable64[ang + 60] >> 12);
    left.x = screen.x + (width * g_cosTable64[ang + 60] >> 12);
    left.y = screen.y + (width * g_sinTable64[ang + 60] >> 12);
    shade = brightness >> 1;
    for (i = 0; i < 16; i++, ang += 4) {
        packet[1] = 0x2e000000 | shade << 16 | shade << 8 | shade;
        packet[2] = ((PackedScreenPoint *)&point)->word;
        packet[4] = ((PackedScreenPoint *)&left)->word;
        packet[3] = 0x7d90bfa0;
        packet[5] = 0x2fa0a0;
        point.x = screen.x + (length * g_cosTable64[ang] >> 12);
        point.y = screen.y + (length * g_sinTable64[ang] >> 12);
        left.x = screen.x + (width * g_cosTable64[ang] >> 12);
        left.y = screen.y + (width * g_sinTable64[ang] >> 12);
        packet[6] = ((PackedScreenPoint *)&point)->word;
        packet[8] = ((PackedScreenPoint *)&left)->word;
        packet[7] = 0xbfbf;
        packet[9] = 0xa0bf;
        depthList = &g_orderingTable[sortDepth];
        packet[0] = 0x9000000 | *depthList;
        *depthList = PACKET_ADDRESS(packet);
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        packet += 10;
    }
    g_nextPacket = packet;
}

/* 0x8010B8CC */
void DrawCrusherBlastMesh(Model *self, CrusherBlastWork *data)
{
    ModelPartMatrixCopy identity;
    MATRIX transform;
    VECTOR translated;
    SVECTOR center;
    SVECTOR innerPoint;
    SVECTOR outerPoint;
    ScreenPoint innerScreen;
    ScreenPoint outerScreen;
    int depth;
    short step;
    int ring;
    int cnt;
    uint32_t outerRadius;
    uint32_t innerRadius;
    uint32_t brightness;
    POLY_GT4 *packet;
    uint32_t *bucket;

    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    packet = (POLY_GT4 *)g_nextPacket;
    BeginFICrusherRings(self, center.x, center.y, center.z, (const int16_t *)data->orientations, data->radius, data->timeLeft, *(uint8_t *)&g_frameCounter); /* frame interpolation */
    for (ring = 0; ring < 3; ring++) {
        identity.copy.v[0] = 4096;
        identity.copy.v[1] = 0;
        identity.copy.v[2] = 4096;
        identity.copy.v[3] = 0;
        identity.copy.v[4] = 4096;
        identity.copy.v[5] = 0;
        identity.copy.v[6] = 0;
        identity.copy.v[7] = 0;
        RotMatrixZYX_gte((SVECTOR *)&data->orientations[ring], &identity.matrix);
        gte_SetRotMatrix(&g_viewMatrix);
        gte_ldclmv(&identity.matrix.rotation[0][0]);
        gte_rtir();
        gte_stclmv(&transform.rotation[0][0]);
        gte_ldclmv(&identity.matrix.rotation[0][1]);
        gte_rtir();
        gte_stclmv(&transform.rotation[0][1]);
        gte_ldclmv(&identity.matrix.rotation[0][2]);
        gte_rtir();
        gte_stclmv(&transform.rotation[0][2]);
        gte_SetRotMatrix(&g_viewMatrix);
        gte_ldv0(&center);
        gte_rtv0();
        gte_stlvnl(&translated);
        transform.translation[0] = g_viewMatrix.translation[0] + translated.x;
        transform.translation[1] = g_viewMatrix.translation[1] + translated.y;
        transform.translation[2] = g_viewMatrix.translation[2] + translated.z;
        gte_SetRotMatrix(&transform);
        gte_SetTransMatrix(&transform);
        innerRadius = (data->radius + ring * 32) >> 1;
        step = g_frameCounter & 3;
        outerRadius = data->radius + ring * 32;
        innerPoint.x = (g_cosTable64[step + 60] * innerRadius) >> 12;
        innerPoint.y = (g_sinTable64[step + 60] * innerRadius) >> 12;
        innerPoint.z = 0;
        gte_ldv0(&innerPoint);
        gte_rtps();
        outerPoint.x = (g_cosTable64[step + 60] * outerRadius) >> 12;
        outerPoint.y = (g_sinTable64[step + 60] * outerRadius) >> 12;
        outerPoint.z = 0;
        gte_stsxy(&innerScreen);
        gte_ldv0(&outerPoint);
        gte_rtps();
        if (data->timeLeft >= 16) {
            brightness = 128;
        } else {
            brightness = data->timeLeft << 3;
        }
        gte_stsxy(&outerScreen);
        for (cnt = 0; cnt < 16; cnt++, step += 4) {
            innerPoint.x = (g_cosTable64[step] * innerRadius) >> 12;
            innerPoint.y = (g_sinTable64[step] * innerRadius) >> 12;
            gte_ldv0(&innerPoint);
            CopyScreenPoint(&PRIM_XY(packet, 0), &innerScreen); /* frame interpolation */
            gte_rtps_b();
            PRIM_RGBC(packet) = PRIM_VERTEX_COLOR(packet, 1) = PRIM_VERTEX_COLOR(packet, 2) =
                PRIM_VERTEX_COLOR(packet, 3) = 0x3e000000 | (brightness << 16) | (brightness << 8) | brightness;
            PRIM_UV(packet) = 0x7d90bfa0;
            PRIM_VERTEX_UV(packet, 1) = 0x2fa0a0;
            gte_stsxy(&innerScreen);
            outerPoint.x = (g_cosTable64[step] * outerRadius) >> 12;
            outerPoint.y = (g_sinTable64[step] * outerRadius) >> 12;
            gte_ldv0(&outerPoint);
            CopyScreenPoint(&PRIM_XY(packet, 1), &outerScreen); /* frame interpolation */
            gte_rtps_b();
            PRIM_VERTEX_UV(packet, 2) = 0xbfbf;
            PRIM_VERTEX_UV(packet, 3) = 0xa0bf;
            gte_stsxy(&outerScreen);
            gte_avsz4();
            CopyScreenPoint(&PRIM_XY(packet, 2), &innerScreen); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &outerScreen); /* frame interpolation */
            gte_stotz(&depth);
            if (depth <= 0) {
                depth = 1;
            }
            bucket = &g_orderingTable[depth];
            packet->tag = *bucket | 0xc000000;
            *bucket = PACKET_ADDRESS(packet);
            packet++;
        }
    }
    g_nextPacket = (uint32_t *)packet;
    EndFICrusherRings(); /* frame interpolation */
}

/* 0x8010A750 */
void CrusherBlast_Explode(Model *self, CrusherBlastWork *state)
{
    int count, total, elapsed;
    state->timeLeft--;
    if (state->timeLeft) {
        for (count = 0; count < 3; count++) {
            state->orientations[count].pitch += 176;
            state->orientations[count].heading += 176;
        }
        total = state->duration;
        elapsed = total - state->timeLeft;
        if (elapsed > 2) {
            state->radius = (state->targetRadius * ((state->timeLeft + total) >> 1)) / total;
        } else {
            state->radius = (state->targetRadius * (11 - elapsed)) >> 3;
        }
        CrusherBlast_TestHits(self, state);
        DrawCrusherBlastSprite(self, state);
        DrawCrusherBlastMesh(self, state);
        state->style--;
        if (!state->style) {
            PlaySoundAt(SOUND_CRUSHER_BLAST_PULSE, &self->position.coordinates);
            state->style = 10;
            return;
        }
    } else {
        PlaySoundAt(SOUND_CRUSHER_BLAST_END, &self->position.coordinates);
        RemoveModel(self);
    }
}
