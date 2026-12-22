#include "effect_sprite.h"
#include "entity.h"
#include "flutter_scene_effects.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "unit_hit_spheres.h"
#include "units.h"

/* 0x800EC8A8 */
void FlutterSceneEffects_StartArcAndBounce(Unit *self)
{
    FlutterSceneEffectData *effectData = (FlutterSceneEffectData *)&self->data;
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(effectData, &self->data.words[3]);
    effectData->size = g_arcAndBounceStartValues[self->variant];
    effectData->framesLeft = g_arcAndBounceKeyframes[self->variant * 16].frames;
    self->state = 1;
}
