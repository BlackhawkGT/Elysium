#include "compact_scene_work.h"
#include "dust_start_motion.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "flutter_scene_effect_functions.h"
#include "flutter_scene_effects.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "stage_shared_values.h"
#include "struct_copies.h"
#include "units.h"
#include "work_point.h"

/* 0x800F0AB0 */
uint16_t g_arcUntilCollisionStartValues[4] = { 64, 48, 32, 0 };

/* 0x800F0AB8 */
SpriteKeyframeSettings g_arcAndBounceKeyframeSettings[1] = { { 0x2F, 0x7CD2, 1, 0 } };

/* 0x800F0AC0 */
SpriteKeyframe g_arcAndBounceKeyframes[16] = {
    { 0x2C808080, 0, 64, 31, 95, 1, 0, 0, 0 },    { 0x2C808080, 32, 64, 63, 95, 1, 0, 0, 0 },
    { 0x2C808080, 64, 64, 95, 95, 1, 0, 0, 0 },   { 0x2C808080, 96, 64, 127, 95, 1, 0, 0, 0 },
    { 0x2C808080, 128, 64, 159, 95, 1, 0, 0, 0 }, { 0x2C808080, 160, 64, 191, 95, 1, 0, 0, 0 },
    { 0x2C808080, 192, 64, 223, 95, 1, 0, 0, 0 }, { 0x2C808080, 224, 64, 255, 95, 1, 0x80, 0, 0 },
};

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

/* 0x800EC938 */
void ArcAndBounceOffMap(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    Unit *dust;
    int floorHeight;
    EntityPosition path[2];

    switch (self->phase) {
        case 0:
            path[0].x.value = self->position.x * 65536;
            path[0].y.value = self->position.y * 65536;
            path[0].z.value = self->position.z * 65536;
            self->extra.verticalSpeed += 12;
            g_workPoint.parts = MakeHeadingVectorXZ(self->spawn.values.spawnValue, 256);
            self->position.x += (short)(g_workPoint.parts.x >> 4);
            self->position.z += (short)(g_workPoint.parts.z >> 4);
            self->position.y += (short)(self->extra.verticalSpeed >> 4);
            path[1].x.value = self->position.x * 65536;
            path[1].y.value = self->position.y * 65536;
            path[1].z.value = self->position.z * 65536;
            if (TestLineMapCollision(&path[1], &path[0], &g_arcAndBounceCollisionShape, 2) != 0) {
                floorHeight = FindFloorHeightAt(&path[1], &g_arcAndBounceCollisionShape, self->extra.verticalSpeed, 2);
                if (((uint32_t)self->position.y - (uint32_t)floorHeight) < 32) {
                    self->position.y = (short)floorHeight;
                }
                self->phase++;
            }
            break;
        case 1:
            if (--data->size <= 8) {
                dust = CreateCommonUnit();
                if (dust != 0) {
                    dust->flags = 1;
                    dust->type = 0;
                    dust->spawnFlags |= 5;
                    dust->variant = 3;
                    *(DustStartMotion *)&dust->position = *(DustStartMotion *)&self->position;
                    dust->spawn.values.spawnValue = ((uint16_t)NEXT_RANDOM2() & 0xf) + 48;
                }
                ENTITY_START_STATE(self, 2);
            }
            break;
    }
    AdvanceSceneKeyframe(self, g_arcAndBounceKeyframes + self->variant * 16,
                         &g_arcAndBounceKeyframeSettings[self->variant]);
    if ((data->hit.flags & (HIT_WATER | HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        dust = CreateCommonUnit();
        if (dust != 0) {
            dust->flags = 1;
            dust->type = 0;
            dust->spawnFlags |= 5;
            dust->variant = 3;
            *(DustStartMotion *)&dust->position = *(DustStartMotion *)&self->position;
            dust->spawn.values.spawnValue = ((uint16_t)NEXT_RANDOM2() & 0xf) + 48;
        }
        ENTITY_START_STATE(self, 2);
    }
    if (++self->spawn.settings.spawnSetting3 == 128) {
        ENTITY_START_STATE(self, 2);
    }
    AddUnitHitSphereBySubtype(self);
}

/* 0x800EC760 */
void ArcUntilMapCollision(Unit *self)
{
    EntityPosition position;

    self->extra.verticalSpeed += 24;
    self->position.y += (short)(self->extra.verticalSpeed >> 4);
    /* Spawn headings use a signed byte scaled to twelve-bit angles. */
    g_workPoint.parts = MakeHeadingVectorXZ((int16_t)(self->spawn.settings.spawnSetting << 8) >> 4,
                                            (signed char)self->spawn.settings.spawnSetting3);
    self->position.x += g_workPoint.parts.x;
    self->position.z += g_workPoint.parts.z;
    AdvanceSceneKeyframe(self, g_arcUntilCollisionKeyframes[self->variant],
                         g_arcUntilCollisionKeyframeSettings + self->variant * 8);
    if (++self->spawn.settings.spawnSetting2 > 16) {
        position.x.value = (uint32_t)self->position.x << 16;
        position.y.value = (uint32_t)self->position.y << 16;
        position.z.value = (uint32_t)self->position.z << 16;
        if (TestLineMapCollision(&position, &position, 0, 0x10) != 0) {
            ENTITY_START_STATE(self, 2);
        }
    }
    if (self->spawn.settings.spawnSetting2 == 64) {
        ENTITY_START_STATE(self, 2);
    }
}

/* 0x800EC648 */
void FlutterSceneEffects_FadeWhiteFlash(Unit *self)
{
    unsigned brightness;
    if (self->spawn.settings.spawnSetting < 32) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    self->spawn.settings.spawnSetting -= 32;
    brightness = self->spawn.settings.spawnSetting;
    DrawScreenTint((brightness << 16) | (brightness << 8) | brightness);
}

/* 0x800EC1D8 */
void FlutterSceneEffects_StartOrangeTint(Unit *self)
{
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    g_stageSharedValues.flutterFire.flicker = 0;
}

/* 0x800EC2D0 */
void FlutterSceneEffects_StartRisingSprite(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->data.words[3]);
    data->size = g_flutterTintStartValues[self->variant];
    data->framesLeft = g_flutterTintKeyframes[self->variant][0].frames;
    self->state = 1;
}

/* 0x800EC600 */
void FlutterSceneEffects_StartWhiteFlash(Unit *self)
{
    *(signed char *)&self->spawn.settings.spawnSetting = -1;
    self->flags &= ~ENTITY_VISIBLE;
    DrawScreenTint(0xFFFFFF);
    self->state = 1;
}

/* 0x800EC3CC */
void FlutterSceneEffects_StartArcAndSpawn(Unit *self)
{
    FlutterSceneEffectData *data = (FlutterSceneEffectData *)&self->data;
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->data.words[3]);
    data->size = g_arcAndSpawnStartValues[self->variant];
    data->framesLeft = g_arcAndSpawnKeyframes[self->variant][0].frames;
    self->extra.size = 128;
    self->state = 1;
}

/* 0x800ECC7C */
void FlutterSceneEffects_StartTrail(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->data.words[3]);
    data->framesLeft = g_arcAndBounceKeyframes[self->variant * 16].frames;
    ENTITY_START_STATE(self, 1);
}

/* 0x800ECCF0 */
void LeaveFlutterSceneEffectsTrailEveryOtherFrame(Unit *self)
{
    Unit *trail;
    unsigned variant;
    ((SceneSpriteKeyframeWork *)&self->data)->size = self->spawn.values.spawnValue;
    variant = self->variant;
    AdvanceSceneKeyframe(self, g_arcAndBounceKeyframes + variant * 16, &g_arcAndBounceKeyframeSettings[variant]);
    if (!(g_frameCounter & 1)) {
        trail = CreateStageUnit();
        if (trail) {
            trail->flags = 1;
            trail->type = 0x12;
            trail->subtype = 1;
            trail->variant = 3;
            *(PositionSpot *)&trail->position = *(PositionSpot *)&self->position;
        }
    }
    trail = CreateStageUnit();
    if (trail) {
        trail->flags = 1;
        trail->type = 0x12;
        trail->subtype = 1;
        trail->variant = 4;
        *(PositionSpot *)&trail->position = *(PositionSpot *)&self->position;
    }
}
