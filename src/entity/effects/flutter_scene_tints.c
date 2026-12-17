#include "effect_sprite.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_scene_effect_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"
#include "stage_shared_values.h"

/* 0x800F0780 */
uint16_t g_flutterTintValueSteps[6] = { 10, 8, 2, 8, 0, 0 };

/* 0x800F038C */
SpriteKeyframeSettings g_flutterTintKeyframeSettings[5] = {
    { 0x2E, 0x7C93, 1, 0 }, { 0x4E, 0x7C93, 1, 0 }, { 0x2E, 0x7C93, 1, 0 },
    { 0x4E, 0x7C93, 1, 0 }, { 0x2F, 0x7CD2, 1, 0 },
};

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

/* 0x800EC360 */
void FlutterSceneEffects_RiseAndAnimate(Unit *self)
{
    self->position.y -= g_flutterTintValueSteps[self->variant];
    AdvanceSceneKeyframe(self, g_flutterTintKeyframes[self->variant], &g_flutterTintKeyframeSettings[self->variant]);
}

/* 0x800EC600 */
void FlutterSceneEffects_StartWhiteFlash(Unit *self)
{
    *(signed char *)&self->spawn.settings.spawnSetting = -1;
    self->flags &= ~ENTITY_VISIBLE;
    DrawScreenTint(0xFFFFFF);
    self->state = 1;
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
