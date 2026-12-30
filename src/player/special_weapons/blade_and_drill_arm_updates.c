#include "angles.h"
#include "blade_and_drill_arm_updates.h"
#include "blade_arm_beam.h"
#include "collision_shape.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "hit_record.h"
#include "libgpu.h"
#include "long_vector_views.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "render_data.h"
#include "sound_names.h"
#include "struct_copies.h"

/* 0x8010A004 */
void UpdateBladeArmEffect(Effect *self)
{
    g_bladeArmEffectStates[self->state](self, &self->matrix);
}

extern void (*g_shotLauncherStates[])(void *, void *);

/* 0x8010A004 */
void RunShotLauncherState(Effect *self)
{
    g_shotLauncherStates[self->state](self, &self->matrix);
}

/* 0x8010A27C */
void BladeArmEffect_Fire(Effect *self, ZetsabreTrail *trail)
{
    Player *player;
    uint32_t previousIndex;
    LongVector beam;
    EntityPosition from;
    EntityPosition to;
    PaddedShortVector start;
    PaddedShortVector end;
    EntityRotation aim;
    uint32_t *packet;
    uint32_t *flash;
    uint32_t *ot;
    uint32_t packetLink;
    uint32_t linkMask;
    int newest;
    int i;
    int mapHit;
    int minBound, maxBound;
    uint32_t packetWord;
    uintptr_t renderWord;
    uint32_t bottomRight, flashLength;
    uint32_t **packetCursor;
    int motorSettings, largeMotorSettings;
    uint32_t drawModeLength;

    player = &g_player;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->hit.flags & (HIT_BODY | HIT_ARMOR)) {
        /* Both branches of each test set the same values. */
        if (player->specialWeaponFiring) {
            packetCursor = &g_nextPacket;
            packetWord = 0xe1000200;
            linkMask = 0xffffff;
            renderWord = 0x2affffff;
            bottomRight = 0xf00140;
            motorSettings = 0x301;
            largeMotorSettings = 0x2005ff;
        } else {
            packetCursor = &g_nextPacket;
            packetWord = 0xe1000200;
            linkMask = 0xffffff;
            renderWord = 0x2affffff;
            bottomRight = 0xf00140;
            motorSettings = 0x301;
            largeMotorSettings = 0x2005ff;
        }
        packet = *packetCursor;
        flash = packet + 2;
        packet[1] = packetWord;
        drawModeLength = 0x1000000;
        packetWord = (PACKET_LINK(flash) & linkMask) | drawModeLength;
        packet[0] = packetWord;
        if (((bottomRight & 0xffff0000) && linkMask) ||
            ((PACKET_LINK(packet) & linkMask) && (PACKET_LINK(*packetCursor) & linkMask))) {
            packetWord = 0x140;
            flash[1] = renderWord;
            flash[2] = 0;
            flash[3] = packetWord;
            packetWord = 0xf00000;
            flashLength = 0x5000000;
            flash[4] = packetWord;
            flash[5] = bottomRight;
            HookFixedOnScreen(flash); /* frame interpolation */
            renderWord = (uintptr_t)g_orderingTable;
            ot = (uint32_t *)renderWord + 1;
            packetLink = PACKET_LINK(packet) & linkMask;
            packet += 9;
            flash[0] = *ot | flashLength;
            *ot = packetLink;
            *packetCursor = packet;
            StartVibration(motorSettings, largeMotorSettings);
        } else {
            packetWord = 0x140;
            flash[1] = renderWord;
            flash[2] = 0;
            flash[3] = packetWord;
            packetWord = 0xf00000;
            flashLength = 0x5000000;
            flash[4] = packetWord;
            flash[5] = bottomRight;
            HookFixedOnScreen(flash); /* frame interpolation */
            renderWord = (uintptr_t)g_orderingTable;
            ot = (uint32_t *)renderWord + 1;
            packetLink = PACKET_LINK(packet) & linkMask;
            packet += 9;
            flash[0] = *ot | flashLength;
            *ot = packetLink;
            *packetCursor = packet;
            StartVibration(motorSettings, largeMotorSettings);
        }
    }
    trail->head = (trail->head + 1) & 7;
    newest = trail->head;
    previousIndex = (newest - 1) & 7;
    trail->pitch[newest] = GetPitchToShort(&player->partPositions[4].x, &player->partPositions[3].x);
    trail->yaw[newest] =
        (uint16_t)GetHeadingToShort(&player->partPositions[4].x, &player->partPositions[3].x) + ANGLE_180;
    aim.pitch = trail->pitch[newest];
    aim.heading = trail->yaw[newest];
    aim.roll = 0;
    beam = RotateVectorYXZ(&aim, 0, 0, -352);
    trail->points[newest].x = (player->partPositions[4].x + (beam.x >> 16)) >> g_mapScaleShift;
    trail->points[newest].y = (player->partPositions[4].y + (beam.y >> 16)) >> g_mapScaleShift;
    trail->points[newest].z = (player->partPositions[4].z + (beam.z >> 16)) >> g_mapScaleShift;
    if (player->specialWeaponFiring != 0) {
        beam = RotateVectorYXZ(&aim, 0, 0, -trail->length * 2);
        i = 0;
        start = trail->points[newest++];
        minBound = -64;
        from.x.value = start.x << 16;
        from.y.value = start.y << 16;
        from.z.value = start.z << 16;
        maxBound = 64;
        for (; i < 8; i++) {
            to.x.value = (start.x << 16) + (beam.x * newest >> 3);
            to.y.value = (start.y << 16) + (beam.y * newest >> 3);
            to.z.value = (start.z << 16) + (beam.z * newest >> 3);
            self->collisionShape->minX = self->collisionShape->minY = self->collisionShape->minZ = minBound;
            self->collisionShape->maxX = self->collisionShape->maxY = self->collisionShape->maxZ = maxBound;
            mapHit = TestLineMapCollision(&to, &from, self->collisionShape, GetEntityCollisionGroup(self->index));
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, trail->attack);
            }
            from = to;
            minBound -= 8;
            maxBound += 8;
        }
        end.x = (beam.x >> 16) + start.x;
        end.y = (beam.y >> 16) + start.y;
        end.z = (beam.z >> 16) + start.z;
        minBound = trail->length >> 7;
        AddHitCapsule(&start.x, minBound, &end.x, (trail->length * 7) >> 9, &self->hit,
                      (uint32_t)self->index << 24 | (HIT_RECORD_ATTACKER_DIRECTION | 0x201000),
                      trail->attack | (HIT_HEAVY | HIT_FROM_PLAYER));
        self->hit.flags = 0;
        self->hit.x = trail->points[previousIndex].x;
        self->hit.z = trail->points[previousIndex].z;
        if ((signed char)player->animationEvents == 1) {
            PlaySoundAtPlayer(SOUND_BLADE_ARM_SWING);
        }
        if ((signed char)player->animationEvents == 2) {
            PlaySoundAtPlayer(SOUND_BLADE_ARM_SECOND_SWING);
        }
    } else {
        RemoveEffect(self);
    }
}
