#include "entity.h"
#include "game_functions.h"
#include "scene_message_triggers.h"
#include "short_entity_states.h"
#include "units.h"
#include "scalar_types.h"
#include "effects_small.h"
#include "game_globals.h"
#include "game_macros.h"
#include "libgpu.h"
#include "libgte.h"
#include "gray_particle_colors.h"
#include "sky_effects.h"
#include "packet_tags.h"
#include <INLINE_C.H>

/* 0x800F85D4 */
void MammooSpawner_Init(SmallEntity *self)
{
    self->data.words[1] = 0;
    self->data.words[0] = 0;
    ENTITY_START_STATE(self, 1);
}

/* 0x800FA190 */
void RemoveUnitAndLinkedModel(Unit *unit, StreamUnitData *data)
{
    void *model = data->streamModel;
    if (model)
        RemoveModel(model);
    RemoveUnit(unit);
}

/* 0x800FB0C0 */
void ShowMessageAfterDelay(SmallEntity *trigger)
{
    if (!trigger->position.x) {
        ShowMessageAndSetFlag(trigger);
        return;
    }
    --trigger->position.x;
}

/* 0x80101968 */
void MirumijeeAmbushSpawner_Init(SmallEntity *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    self->phase = 0;
    ++self->state;
}

void BolaShotSpinTrail_DrawAndFade(SmallEntity *self);

/* 0x801012AC */
void BolaShotSpinTrail_Init(SmallEntity *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    self->state = 1;
    self->phase = 0;
    BolaShotSpinTrail_DrawAndFade(self);
}

/* 0x801012D4 */
void BolaShotSpinTrail_DrawAndFade(SmallEntity *self)
{
    PaddedShortVector point;
    PaddedShortVector v1[3];
    PaddedShortVector v2[3];
    uint32_t startScreenPoints[3];
    uint32_t endScreenPoints[3];
    LongVector viewPosition;
    uint32_t colors[2];
    int depth;
    TexturePageAndGouraudQuadBlock *packet;
    uint32_t *ot;
    SmallEffectData *data;
    signed char i;
    short cosine;
    short spinSin;
    int tiltSin;

    data = SMALL_EFFECT_DATA(self);
    switch (self->phase) {
        case 0:
            self->phase++;
            data->extra.spinTrail.fade = 7;
        case 1:
            MakeFadeLevelColorPair(colors, data->extra.spinTrail.fade);
            if (--data->extra.spinTrail.fade == 0)
                self->phase++;
            break;
        case 2:
            RemoveSmallEntity(self);
            return;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    packet = (TexturePageAndGouraudQuadBlock *)g_nextPacket;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting];
    spinSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting];
    v1[0].x = 0;
    v1[0].y = 0;
    v1[1].x = -(cosine * 64) >> 12;
    v1[1].y = -(spinSin * 64) >> 12;
    v1[2].x = cosine * 64 >> 12;
    v1[2].y = spinSin * 64 >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting2];
    tiltSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting2];
    v1[0].z = v1[0].x * tiltSin >> 12;
    v1[0].x = v1[0].x * cosine >> 12;
    v1[1].z = v1[1].x * tiltSin >> 12;
    v1[1].x = v1[1].x * cosine >> 12;
    v1[2].z = v1[2].x * tiltSin >> 12;
    v1[2].x = v1[2].x * cosine >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting3];
    spinSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting3];
    v2[0].x = 0;
    v2[0].y = 0;
    v2[1].x = -(cosine * 64) >> 12;
    v2[1].y = -(spinSin * 64) >> 12;
    v2[2].x = cosine * 64 >> 12;
    v2[2].y = spinSin * 64 >> 12;
    cosine = g_cosTable64[(signed char)self->spawn.settings.spawnSetting4];
    tiltSin = g_sinTable64[(signed char)self->spawn.settings.spawnSetting4];
    v2[0].z = v2[0].x * tiltSin >> 12;
    v2[0].x = v2[0].x * cosine >> 12;
    v2[1].z = v2[1].x * tiltSin >> 12;
    v2[1].x = v2[1].x * cosine >> 12;
    v2[2].z = v2[2].x * tiltSin >> 12;
    v2[2].x = v2[2].x * cosine >> 12;
    i = 2;
    point.x = self->position.x + v1[i].x;
    point.y = self->position.y + v1[i].y;
    point.z = self->position.z + v1[i].z;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
    gte_rtps();
    gte_stsxy(&startScreenPoints[2]);
    point.x = data->extra.spinTrail.x + v2[i].x;
    point.y = data->extra.spinTrail.y + v2[i].y;
    point.z = data->extra.spinTrail.z + v2[i].z;
    gte_ldv0(&point);
    gte_rtps();
    gte_stsxy(&endScreenPoints[2]);
    do {
        i--;
        point.x = self->position.x + v1[i].x;
        point.y = self->position.y + v1[i].y;
        point.z = self->position.z + v1[i].z;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&startScreenPoints[i]);
        point.x = data->extra.spinTrail.x + v2[i].x;
        point.y = data->extra.spinTrail.y + v2[i].y;
        point.z = data->extra.spinTrail.z + v2[i].z;
        gte_ldv0(&point);
        gte_rtps();
        gte_stsxy(&endScreenPoints[i]);
    } while (i != 0);
    gte_avsz4();
    gte_stszotz(&depth);
    ot = &g_orderingTable[depth];
    packet->page.code[0] = 0xe1000220;
    *(uint32_t *)&packet->page = PACKET_TAG(&packet->gouraudQuad, 1);
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &startScreenPoints[1]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &startScreenPoints[0]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &endScreenPoints[1]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[1];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &endScreenPoints[0]); /* frame interpolation */
    packet->gouraudQuad.tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(packet);
    packet++;
    packet->page.code[0] = 0xe1000220;
    *(uint32_t *)&packet->page = PACKET_TAG(&packet->gouraudQuad, 1);
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 0) = 0x3a000000;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 0), &startScreenPoints[2]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 1) = colors[0];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 1), &startScreenPoints[0]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 2) = 0;
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 2), &endScreenPoints[2]); /* frame interpolation */
    PRIM_VERTEX_COLOR(&packet->gouraudQuad, 3) = colors[1];
    CopyScreenPoint(&PRIM_XY(&packet->gouraudQuad, 3), &endScreenPoints[0]); /* frame interpolation */
    packet->gouraudQuad.tag = *ot | 0x8000000;
    *ot = PACKET_ADDRESS(packet);
    packet++;
    g_nextPacket = (uint32_t *)packet;
}
