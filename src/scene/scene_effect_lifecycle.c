#include "effect_sprite.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "unit_hit_spheres.h"
#include "units.h"
#include "flutter_scene_effects.h"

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
