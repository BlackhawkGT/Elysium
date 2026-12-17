#include "effect_sprite.h"
#include "entity.h"
#include "flares_and_glows.h"
#include "flutter_scene_effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "pulse_glow_work.h"
#include "player.h"
#include "scalar_types.h"
#include "units.h"

/* 0x800ECC7C */
void FlutterSceneEffects_StartTrail(Unit *self)
{
    FlutterSceneEffectData *data = FLUTTER_SCENE_EFFECT_DATA(self);
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->data.words[3]);
    data->framesLeft = g_arcAndBounceKeyframes[self->variant * 16].frames;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EE9AC */
void StartLensFlare(Unit *self)
{
    g_lensFlareData = &self->data;
    ZeroWordRange(g_lensFlareData, &self->data.words[3]);
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    UpdateLensFlare(self);
}

/* 0x800EE9FC */
void UpdateLensFlare(Unit *self)
{
    g_lensFlareData = &self->data;
    if (!self->subPhase)
        DrawLensFlareSprites(self);
}

/* 0x800EEF88 */
void StartGrowingPulseGlow(Unit *self)
{
    g_growingPulseGlowData = PULSE_GLOW_DATA(self);
    ZeroWordRange(g_growingPulseGlowData, &self->data.words[3]);
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    UpdateGrowingPulseGlow(self);
}

/* 0x800EF18C */
void StartSparkingGlow(Unit *self)
{
    g_sparkingGlowData = PULSE_GLOW_DATA(self);
    ZeroWordRange(g_sparkingGlowData, &self->data.words[3]);
    self->flags &= ~ENTITY_VISIBLE;
    g_sparkingGlowData->size = 128;
    g_sparkingGlowData->lastCue = g_eventSceneCue;
    self->state = 1;
    UpdateSparkingGlow(self);
}

/* 0x800EFC14 */
void StartFadingScreenOverlay(Unit *self)
{
    g_screenOverlayData = &self->data;
    ZeroWordRange(g_screenOverlayData, &self->data.words[3]);
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    DrawFadingScreenOverlay(self);
}

/* 0x800EFD80 */
void StartAnimatedQuadAtFrame4(Unit *self)
{
    g_animatedQuadData = &self->data;
    ZeroWordRange(g_animatedQuadData, &self->data.words[3]);
    self->state = 1;
    self->flags &= ~ENTITY_VISIBLE;
    self->spawn.settings.spawnSetting2 = 4;
    DrawAnimatedQuadFrame(self);
}
