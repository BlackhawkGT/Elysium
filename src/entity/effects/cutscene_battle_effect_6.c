#include "frame_counter.h"
#include "cutscene_battle_chain.h"
#include "effect_sprite.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "scene_entity_functions.h"
#include "units.h"

/* 0x800EA224 */
void CutsceneBattleEffect_EngineExhaust(Unit *self)
{
    CutsceneBattleEffectData *data;
    EffectSprite *packet;
    int side;
    int segment;
    int k;
    int copies;
    int shrink;
    int width;
    uint32_t color;
    uint32_t fadeStep;
    uint32_t frameUV;
    ChainPoint point;
    ChainPoint spacing;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.follow.owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    }
    if ((signed char)data->kind.follow.owner->flags == 0) {
        RemoveUnit(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting2 != 0) {
        self->position.x = data->kind.follow.owner->position.components.x.parts.units;
        self->position.y = data->kind.follow.owner->position.components.y.parts.units;
        self->position.z = data->kind.follow.owner->position.components.z.parts.units;
        self->extra.heading = data->kind.follow.owner->rotation.heading;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    for (side = 0; side < 2; side++) {
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        MoveShortPositionAtHeading(&point.x, self->extra.heading, side == 0 ? 5440 : -5440, 0,
                                   ((g_frameCounter & 3) << 5) + 9728);
        for (segment = 0; segment < 8; segment++) {
            color = 0x3f - segment * 8;
            color |= (color << 8) | (color << 16);
            spacing.z = 0;
            spacing.y = 0;
            spacing.x = 0;
            if (segment == 0) {
                shrink = 24;
                width = (g_cosTable64[(g_frameCounter * 16) & 0x30] >> 10) + 256;
                MoveShortPositionAtHeading(&spacing.x, self->extra.heading, 0, 0, width * 2);
                copies = 4;
                fadeStep = 2;
            } else {
                shrink = 8;
                width = 160 - (segment - 1) * 16 + (g_cosTable64[(g_frameCounter * 16) & 0x30] >> 10);
                MoveShortPositionAtHeading(&spacing.x, self->extra.heading, 0, 0, width * 4);
                copies = 2;
                fadeStep = 4;
            }
            fadeStep |= (fadeStep << 8) | (fadeStep << 16);
            for (k = 0; k < copies; k++) {
                frameUV = g_cutsceneBattleEffectEngineExhaustFrameUVs[(g_frameCounter - (segment + k)) & 3];
                packet->colorCode = color | 0x2e000000;
                packet->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
                packet->z = point.z;
                packet->uv0Clut = frameUV + 0x3c38a000;
                packet->uv1Tpage = frameUV + 0x2ea01f;
                packet->uv2 = frameUV + 0xbf00;
                packet->uv3 = frameUV + 0xbf1f;
                packet->sizeAngle = width;
                packet->x3y3 = 0;
                packet++;
                color -= fadeStep;
                width -= shrink;
                point.x += spacing.x;
                point.y += spacing.y;
                point.z += spacing.z;
            }
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}
