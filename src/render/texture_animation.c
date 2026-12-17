#include "ps1_libgpu.h"
#include "entity.h"
#include "game_functions.h"
#include "map_streams.h"
#include "texture_animation_callbacks.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "scalar_types.h"

/* 0x800EB770 */
void AdvanceOrRemoveSmallEntity(SmallEntity *self)
{
    if (g_animatedValueSequenceCount == 0) {
        RemoveSmallEntity(self);
        return;
    }
    self->state++;
}

/* 0x800EB730 */
void StartOrUpdateSmallEntity(SmallEntity *self)
{
    if (self->state == 0) {
        AdvanceOrRemoveSmallEntity(self);
    } else {
        StepAllAnimatedValueSequences(self);
    }
}

extern uint16_t g_vramTextureFrameSequence[6];

/* 0x800F18F4 */
void CycleVramTextureFrames(SmallEntity *self)
{
    uint32_t *packet;
    uint32_t *next;
    uint32_t *ot;
    int16_t rect[4];
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        if ((signed char)++self->spawn.settings.spawnSetting == 6) {
            self->spawn.settings.spawnSetting = 0;
        }
        self->spawn.settings.spawnSetting2 = g_vramTextureFrameSequence[(signed char)self->spawn.settings.spawnSetting];
        self->spawn.settings.spawnSetting3 =
            g_vramTextureFrameSequence[(signed char)self->spawn.settings.spawnSetting] >> 8;
    }
    packet = g_nextPacket;
    ot = &g_currentDrawBuffer->orderingTable[7];
    rect[0] = (((signed char)self->spawn.settings.spawnSetting2 << 6) >> 2) + 640;
    rect[1] = 480;
    rect[2] = 16;
    rect[3] = 32;
    SetDrawMove((DR_MOVE *)packet, (RECT *)rect, 944, 416);
    next = packet + 6;
    *packet = PACKET_TAG(next, 5);
    packet = next;
    rect[0] = 704;
    rect[1] = (signed char)self->spawn.settings.spawnSetting2 * 64 + 256;
    rect[2] = 64;
    rect[3] = 64;
    SetDrawMove((DR_MOVE *)packet, (RECT *)rect, 896, 448);
    packet += 6;
    *next = *ot | (5 << 24);
    *ot = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    self->spawn.settings.spawnSetting3--;
}
