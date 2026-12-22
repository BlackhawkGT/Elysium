#include "angles.h"
#include "camera_orbit.h"
#include "effects_small.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "libgte.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "reaverbot_functions.h"
#include "ps1_libgte.h"
#include "state_tables.h"
#include "wojigairon_fire_breath.h"
#include <INLINE_C.H>

/* 0x800EF608 */
void WojigaironFireBreath_Init(Model *self)
{
    uint8_t *spawnSetting = &self->spawn.settings.spawnSetting;
    WojigaironFireBreathWork *fireBreath = WOJIGAIRON_FIRE_BREATH(self);
    signed char index;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    self->subPhase = 0;
    *spawnSetting = 0x60;
    fireBreath->settings.length = 16;
    fireBreath->settings.growSpeed = 16;
    fireBreath->settings.shrinkSpeed = 0;
    fireBreath->settings.farHeight = 2;
    fireBreath->settings.nearHeight = 1;
    fireBreath->settings.spread = 0;
    fireBreath->settings.age = 0;
    fireBreath->shrinking = 0;
    fireBreath->segments[2].x = self->position.components.x.parts.units;
    fireBreath->segments[2].y = self->position.components.y.parts.units;
    fireBreath->segments[2].z = self->position.components.z.parts.units;
    fireBreath->origin.x = self->position.components.x.parts.units;
    fireBreath->origin.y = self->position.components.y.parts.units;
    fireBreath->origin.z = self->position.components.z.parts.units;
    fireBreath->settings.startHeading = self->rotation.heading;
    index = 0;
    do {
        fireBreath->segments[index].x = self->position.components.x.parts.units;
        fireBreath->segments[index].y = self->position.components.y.parts.units;
        fireBreath->segments[index].z = self->position.components.z.parts.units;
        fireBreath->segments[index].heightData.heading = self->rotation.heading;
        ++index;
    } while (index < 2);
}

/* 0x800EF700 */
void WojigaironFireBreath_GrowAndDraw(Model *self)
{
    ShortVector cur;
    ShortVector next;
    SVECTOR in;
    WojigaironBreathSegment save;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SVECTOR out;
    uint32_t screenPoints[4][2];
    WojigaironBreathDrawWork *work;
    WojigaironFireBreathWork *fireBreath;
    uint32_t *packet;
    uint8_t brightness;
    short step;
    short heading;
    short sideHeight;
    uint16_t prev;
    short height;
    signed char j;
    signed char k;

    work = g_wojigaironBreathDrawWork;
    fireBreath = WOJIGAIRON_FIRE_BREATH(self);
    if (fireBreath->settings.spread < 64) {
        fireBreath->settings.spread += 4;
    }
    if (fireBreath->settings.age < 32) {
        fireBreath->settings.age++;
    }
    if (fireBreath->settings.length < 256 && fireBreath->shrinking == 0) {
        fireBreath->settings.length += fireBreath->settings.growSpeed;
        fireBreath->settings.growSpeed += 4;
        if (fireBreath->settings.nearHeight < 16) {
            fireBreath->settings.nearHeight += 2;
        } else {
            fireBreath->settings.nearHeight = 16;
        }
        if (fireBreath->settings.farHeight < 32) {
            fireBreath->settings.farHeight += 4;
        } else {
            fireBreath->settings.farHeight = 32;
        }
    } else {
        fireBreath->shrinking = 1;
        fireBreath->settings.shrinkSpeed++;
        fireBreath->settings.nearHeight -= fireBreath->settings.shrinkSpeed;
        if (fireBreath->settings.nearHeight < 2) {
            fireBreath->settings.nearHeight = 1;
        }
        fireBreath->settings.farHeight -= fireBreath->settings.shrinkSpeed;
        if (fireBreath->settings.farHeight < 2) {
            fireBreath->settings.farHeight = 1;
            self->state = 2;
        }
    }
    for (j = 0; j < 2; j++) {
        prev = fireBreath->settings.nearHeight;
        height = fireBreath->settings.farHeight;
        self->position.components.x.parts.units = fireBreath->segments[j].x;
        self->position.components.y.parts.units = fireBreath->segments[j].y;
        self->position.components.z.parts.units = fireBreath->segments[j].z;
        self->rotation.heading = fireBreath->segments[j].heightData.heading;
        if (j != 0) {
            self->rotation.heading -= fireBreath->settings.spread;
            RotMatrixZYX_gte((SVECTOR *)&self->rotation, &self->matrix);
            in.x = 32;
            in.y = 0;
            in.z = 0;
            ApplyMatrixSV(&self->matrix, &in, &out);
            self->position.components.x.parts.units += out.x;
            self->position.components.y.parts.units += out.y;
        } else {
            self->rotation.heading += fireBreath->settings.spread;
            RotMatrixZYX_gte((SVECTOR *)&self->rotation, &self->matrix);
            in.x = -32;
            in.y = 0;
            in.z = 0;
            ApplyMatrixSV(&self->matrix, &in, &out);
            self->position.components.x.parts.units += out.x;
            self->position.components.y.parts.units += out.y;
        }
        self->position.components.z.parts.units += out.z;
        if (fireBreath->settings.length < 256 && fireBreath->shrinking == 0) {
            cur.x = self->position.components.x.parts.units;
            cur.y = self->position.components.y.parts.units;
            cur.z = self->position.components.z.parts.units;
        } else {
            in.x = 0;
            in.y = 0;
            in.z = -fireBreath->settings.length;
            ApplyMatrixSV(&self->matrix, &in, &out);
            self->position.components.x.parts.units += out.x;
            cur.x = self->position.components.x.parts.units;
            self->position.components.y.parts.units += out.y;
            cur.y = self->position.components.y.parts.units;
            self->position.components.z.parts.units += out.z;
            cur.z = self->position.components.z.parts.units;
        }
        in.x = 0;
        in.y = 0;
        in.z = -fireBreath->settings.length;
        k = 0;
        do {
        projectSegment:
            ApplyMatrixSV(&self->matrix, &in, &out);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            work->breathPoints[0].x = cur.x + out.x;
            work->breathPoints[0].y = cur.y + out.y - height;
            work->breathPoints[0].z = cur.z + out.z;
            work->breathPoints[1].x = cur.x;
            work->breathPoints[1].y = cur.y - prev;
            work->breathPoints[1].z = cur.z;
            prev = height;
            height *= 2;
            work->breathPoints[2].x = next.x = cur.x + out.x;
            work->breathPoints[2].y = next.y = cur.y + out.y;
            work->breathPoints[2].z = next.z = cur.z + out.z;
            gte_ldv3c(work->breathPoints);
            gte_rtpt();
            work->breathPoints[3].x = cur.x;
            work->breathPoints[3].y = cur.y;
            work->breathPoints[3].z = cur.z;
            cur.x = next.x;
            cur.y = next.y;
            cur.z = next.z;
            gte_ldv0(&work->breathPoints[3]);
            gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
            gte_rtps();
            gte_stsxy(&work->screenCorners[3]);
            gte_avsz4();
            gte_stotz(&work->cornerDepth);
            if (work->cornerDepth > g_drawDistance || work->cornerDepth <= 0) {
                if (++k < 8) {
                    goto projectSegment;
                }
                return;
            }
            packet = g_nextPacket;
            g_nextPacket += 10;
            brightness = self->spawn.settings.spawnSetting;
            packet[1] = 0x2e000000 | brightness << 16 | brightness << 8 | brightness;
            (CopyScreenPoint(&packet[2], &work->screenCorners[0]), CopyScreenPoint(&screenPoints[0][j], &work->screenCorners[0])); /* frame interpolation */
            (CopyScreenPoint(&packet[4], &work->screenCorners[1]), CopyScreenPoint(&screenPoints[1][j], &work->screenCorners[1])); /* frame interpolation */
            (CopyScreenPoint(&packet[6], &work->screenCorners[2]), CopyScreenPoint(&screenPoints[2][j], &work->screenCorners[2])); /* frame interpolation */
            (CopyScreenPoint(&packet[8], &work->screenCorners[3]), CopyScreenPoint(&screenPoints[3][j], &work->screenCorners[3])); /* frame interpolation */
            packet[3] = 0x7c9120e0;
            packet[5] = 0x2f20ff;
            packet[7] = 0x3fe0;
            packet[9] = 0x3fff;
            packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[work->cornerDepth] & 0xffffff), 9);
            g_orderingTable[work->cornerDepth] = PACKET_ADDRESS(packet);
        } while (++k < 4);
        fireBreath->segments[j].x = self->position.components.x.parts.units;
        fireBreath->segments[j].y = self->position.components.y.parts.units;
        fireBreath->segments[j].z = self->position.components.z.parts.units;
        fireBreath->segments[j].heightData.heading = self->rotation.heading;
    }
    heading = fireBreath->settings.startHeading;
    step = (heading - fireBreath->segments[0].heightData.heading) / 8;
    heading += 1 - step * 2;
    for (j = 0; j < 3; j++) {
        self->position.components.x.parts.units = fireBreath->segments[2].x;
        self->position.components.y.parts.units = fireBreath->segments[2].y;
        self->position.components.z.parts.units = fireBreath->segments[2].z;
        self->rotation.heading = heading;
        RotMatrixZYX_gte((SVECTOR *)&self->rotation, &self->matrix);
        if (fireBreath->settings.length < 256 && fireBreath->shrinking == 0) {
            cur.x = self->position.components.x.parts.units;
            cur.y = self->position.components.y.parts.units;
            cur.z = self->position.components.z.parts.units;
        } else {
            in.x = 0;
            in.y = 0;
            in.z = -fireBreath->settings.length;
            ApplyMatrixSV(&self->matrix, &in, &out);
            self->position.components.x.parts.units += out.x;
            cur.x = self->position.components.x.parts.units;
            self->position.components.y.parts.units += out.y;
            cur.y = self->position.components.y.parts.units;
            self->position.components.z.parts.units += out.z;
            cur.z = self->position.components.z.parts.units;
        }
        in.x = 0;
        in.y = 0;
        in.z = -fireBreath->settings.length;
        k = 0;
        prev = fireBreath->settings.nearHeight;
        height = fireBreath->settings.farHeight;
        for (; k < 4; k++) {
        projectSweep:
            ApplyMatrixSV(&self->matrix, &in, &out);
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            work->breathPoints[0].x = cur.x + out.x;
            sideHeight = height - out.y;
            work->breathPoints[0].y = cur.y + out.y - height;
            work->breathPoints[0].z = cur.z + out.z;
            work->breathPoints[1].x = cur.x;
            work->breathPoints[1].y = cur.y - prev;
            work->breathPoints[1].z = cur.z;
            prev = height;
            work->breathPoints[2].x = next.x = cur.x + out.x;
            height *= 2;
            work->breathPoints[2].y = next.y = cur.y + out.y;
            work->breathPoints[2].z = next.z = cur.z + out.z;
            gte_ldv3c(work->breathPoints);
            gte_rtpt();
            work->breathPoints[3].x = cur.x;
            work->breathPoints[3].y = cur.y;
            work->breathPoints[3].z = cur.z;
            cur.x = next.x;
            cur.y = next.y;
            cur.z = next.z;
            gte_ldv0(&work->breathPoints[3]);
            gte_stsxy3(&work->screenCorners[0], &work->screenCorners[1], &work->screenCorners[2]);
            gte_rtps();
            gte_stsxy(&work->screenCorners[3]);
            gte_avsz4();
            gte_stotz(&work->cornerDepth);
            if (work->cornerDepth > g_drawDistance || work->cornerDepth <= 0) {
                if (++k < 8) {
                    goto projectSweep;
                }
                return;
            }
        }
        packet = g_nextPacket;
        g_nextPacket += 10;
        brightness = self->spawn.settings.spawnSetting;
        packet[1] = 0x2e000000 | brightness << 16 | brightness << 8 | brightness;
        CopyScreenPoint(&packet[2], &screenPoints[0][0]); /* frame interpolation */
        CopyScreenPoint(&packet[4], &work->screenCorners[0]); /* frame interpolation */
        CopyScreenPoint(&packet[6], &screenPoints[2][0]); /* frame interpolation */
        CopyScreenPoint(&packet[8], &work->screenCorners[2]); /* frame interpolation */
        packet[3] = 0x7c9120e0;
        packet[5] = 0x2f20ff;
        packet[7] = 0x3fe0;
        packet[9] = 0x3fff;
        CopyScreenPoint(&screenPoints[0][0], &work->screenCorners[0]); /* frame interpolation */
        CopyScreenPoint(&screenPoints[2][0], &work->screenCorners[2]); /* frame interpolation */
        packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[work->cornerDepth] & 0xffffff), 9);
        g_orderingTable[work->cornerDepth] = PACKET_ADDRESS(packet);
        if (j == 1) {
            save.x = self->position.components.x.parts.units;
            save.y = self->position.components.y.parts.units;
            save.z = self->position.components.z.parts.units;
            save.heightData.collisionHeight = sideHeight;
        }
        heading = (heading + step) & 0xfff;
    }
    fireBreath->segments[2].x = save.x;
    fireBreath->segments[2].y = save.y;
    fireBreath->segments[2].z = save.z;
    fireBreath->segments[2].heightData.collisionHeight = save.heightData.collisionHeight;
    packet = g_nextPacket;
    g_nextPacket += 10;
    brightness = self->spawn.settings.spawnSetting;
    packet[1] = 0x2e000000 | brightness << 16 | brightness << 8 | brightness;
    CopyScreenPoint(&packet[2], &screenPoints[0][0]); /* frame interpolation */
    CopyScreenPoint(&packet[4], &screenPoints[0][1]); /* frame interpolation */
    CopyScreenPoint(&packet[6], &screenPoints[2][0]); /* frame interpolation */
    CopyScreenPoint(&packet[8], &screenPoints[2][1]); /* frame interpolation */
    packet[3] = 0x7c9120e0;
    packet[5] = 0x2f20ff;
    packet[7] = 0x3fe0;
    packet[9] = 0x3fff;
    packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[work->cornerDepth] & 0xffffff), 9);
    g_orderingTable[work->cornerDepth] = PACKET_ADDRESS(packet);
    fireBreath->hit.flags = 0;
    fireBreath->hit.x = self->previousPosition.x.parts.units;
    fireBreath->hit.z = self->previousPosition.z.parts.units;
    WojigaironFireBreath_UpdateHitSphereTowardPlayer(self);
}

/* 0x800F02D8 */
void WojigaironFireBreath_UpdateHitSphereTowardPlayer(Model *self)
{
    ResidualVector reachPoint;
    int16_t target[4];
    WojigaironFireBreathWork *fireBreath;
    Player *player;
    int16_t headingToPlayer;
    int16_t arc;
    int16_t backwardHeading;
    int reach;
    int heightGap;
    int collisionHeight;
    fireBreath = WOJIGAIRON_FIRE_BREATH(self);
    reachPoint = MakeHeadingVectorXZ(fireBreath->settings.startHeading, fireBreath->settings.length * 4);
    reachPoint.x += fireBreath->segments[2].x;
    reachPoint.y += fireBreath->segments[2].y;
    reachPoint.z += fireBreath->segments[2].z;
    player = &g_player;
    target[0] = player->position.components.x.parts.units;
    target[1] = player->position.components.y.parts.units;
    target[2] = player->position.components.z.parts.units;
    headingToPlayer = GetHeadingToShort(&reachPoint.x, target);
    if ((int16_t)((headingToPlayer - fireBreath->settings.startHeading + ANGLE_270) & ANGLE_MASK) > ANGLE_180) {
        reach = fireBreath->settings.length * 4;
        if (reach - 768 > 0) {
            reachPoint = MakeHeadingVectorXZ(fireBreath->settings.startHeading, reach - 768);
            reachPoint.x += fireBreath->segments[2].x;
            reachPoint.y += fireBreath->segments[2].y;
            reachPoint.z += fireBreath->segments[2].z;
            target[0] = player->position.components.x.parts.units;
            target[1] = player->position.components.y.parts.units;
            target[2] = player->position.components.z.parts.units;
            headingToPlayer = GetHeadingToShort(&reachPoint.x, target);
            if ((int16_t)((headingToPlayer - fireBreath->settings.startHeading + ANGLE_270) & ANGLE_MASK) <=
                ANGLE_180) {
                target[0] = player->position.components.x.parts.units;
                target[1] = player->position.components.y.parts.units;
                target[2] = player->position.components.z.parts.units;
                headingToPlayer = GetHeadingToShort(&fireBreath->origin.x, target);
                arc =
                    4096 -
                    ((int16_t)(fireBreath->settings.startHeading - fireBreath->segments[0].heightData.heading) & 0xfff);
                arc += arc / 4;
                backwardHeading = fireBreath->settings.startHeading - ANGLE_180;
                if (((int16_t)(headingToPlayer - backwardHeading + arc) & ANGLE_MASK) <= arc * 2) {
                    collisionHeight = fireBreath->segments[2].heightData.collisionHeight;
                    heightGap = reachPoint.y - player->position.components.y.parts.units;
                    if (heightGap >= 0 ? heightGap < collisionHeight
                                       : player->position.components.y.parts.units - reachPoint.y < collisionHeight) {
                        target[1] -= 64;
                        AddHitSphere(target, &fireBreath->hit, (uint32_t)self->index << 24 | 0x480080,
                                     (signed char)self->spawn.settings.spawnSetting2 | 0x20000);
                    }
                }
            }
        }
    }
}

extern ModelFunc g_wojigaironFireBreathStates[];

/* 0x800ED0F8 */
void UpdateWojigaironFireBreath(Model *self)
{
    g_wojigaironFireBreathStates[self->state](self);
}
