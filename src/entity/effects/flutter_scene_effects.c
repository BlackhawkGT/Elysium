#include "work_point.h"
#include "packet_tags.h"
#include "effect_sprite.h"
#include "entity.h"
#include "flag_names.h"
#include "flutter_scene_effects.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "random.h"
#include "struct_copies.h"
#include "units.h"
#include "stage_shared_values.h"
#include "entity_allocators.h"

/* 0x800EC220 */
void FlutterSceneEffects_FlickerOrangeTint(Unit *self)
{
    uint32_t *flicker = (uint32_t *)&g_stageSharedValues.flutterFire.flicker;
    int red;
    int green;
    if (*flicker != 0) {
        *flicker += NEXT_RANDOM2() & 0x1FF;
    }
    /* Both branches store the same value, so this clamp has no effect. */
    if (*flicker >= 0x11FF) {
        red = (*flicker << 7) >> 12;
        green = *flicker * 48 / 4096;
    } else {
        red = (*flicker << 7) >> 12;
        green = *flicker * 48 / 4096;
    }
    DrawScreenTint(green << 8 | red);
    *flicker = 0;
}

/* 0x800EC464 */
void ArcAndSpawnUnitOnImpact(Unit *self)
{
    Unit *unit;
    EntityPosition position;
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);

    self->extra.verticalSpeed -= 32;
    self->position.y += (short)(self->extra.verticalSpeed >> 4);
    /* Spawn headings use a signed byte scaled to twelve-bit angles. */
    g_workPoint.parts = MakeHeadingVectorXZ((int16_t)(self->spawn.settings.spawnSetting << 8) >> 4,
                                            (signed char)self->spawn.settings.spawnSetting3);
    self->position.x += g_workPoint.parts.x;
    self->position.z += g_workPoint.parts.z;
    AdvanceSceneKeyframe(self, g_arcAndSpawnKeyframes[self->variant],
                         g_arcAndSpawnKeyframeSettings + self->variant * 8);
    if (data->keyframeState[0] != 0) {
        position.x.value = (uint32_t)self->position.x << 16;
        position.y.value = (uint32_t)self->position.y << 16;
        position.z.value = (uint32_t)self->position.z << 16;
        if (TestLineMapCollision(&position, &position, g_arcAndSpawnCollisionShape, 0x10) != 0) {
            unit = CreateCommonUnit();
            if (unit != 0) {
                unit->flags = 1;
                unit->type = 0;
                unit->spawnFlags |= 5;
                unit->variant = 4;
                *(PaddedShortVector *)&unit->position = *(PaddedShortVector *)&self->position;
                unit->spawn.values.spawnValue = data->size;
            }
            ENTITY_START_STATE(self, 2);
        }
    }
    AddUnitHitSphere(self);
}

/* 0x800EC69C */
void FlutterSceneEffects_StartArcUntilCollision(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->data.words[3]);
    data->size = g_arcUntilCollisionStartValues[self->variant];
    data->framesLeft = g_arcUntilCollisionKeyframes[self->variant][0].frames;
    self->extra.verticalSpeed = -((NEXT_RANDOM2() & 63) + 168);
    self->state = 1;
}

/* 0x800ED000 */
void BuildAuxTexturedQuadPacket(Unit *unit, uint32_t *texture, uint16_t *textureSettings)
{
    int pageHigh;
    int pageLow;
    EffectSprite *packet;
    SpriteKeyframe *textureFrame = (SpriteKeyframe *)texture;
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(unit);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = *texture | (uint32_t)textureSettings[2] << 25;
    packet->xy = (uint16_t)unit->position.x | (uint32_t)unit->position.y << 16;
    packet->z = unit->position.z;
    packet->uv0Clut = (uint32_t)textureSettings[1] << 16 | (uint32_t)textureFrame->v0 << 8 | textureFrame->u0;
    packet->uv1Tpage = (uint32_t)*textureSettings << 16 | (uint32_t)textureFrame->v0 << 8 | textureFrame->u1;
    packet->uv2 = (uint32_t)((uint16_t)textureFrame->v1 << 8 | (uint16_t)textureFrame->u0);
    packet->uv3 = (uint32_t)((uint16_t)textureFrame->v1 << 8 | (uint16_t)textureFrame->u1);
    pageHigh = data->keyframeState[1];
    pageLow = data->size;
    packet->x3y3 = 0;
    packet->sizeAngle = (uint32_t)pageHigh << 20 | (uint32_t)pageLow;
    g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
}

/* 0x800F0AB0 */
uint16_t g_arcUntilCollisionStartValues[4] = { 64, 48, 32, 0 };
