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
#include "stage_shared_values.h"
#include "state_tables.h"
#include "units.h"

/* 0x800F0780 */
uint16_t g_flutterTintValueSteps[6] = { 10, 8, 2, 8, 0, 0 };

/* 0x800F038C */
SpriteKeyframeSettings g_flutterTintKeyframeSettings[5] = {
    { 0x2E, 0x7C93, 1, 0 }, { 0x4E, 0x7C93, 1, 0 }, { 0x2E, 0x7C93, 1, 0 },
    { 0x4E, 0x7C93, 1, 0 }, { 0x2F, 0x7CD2, 1, 0 },
};

/* 0x800EC360 */
void FlutterSceneEffects_RiseAndAnimate(Unit *self)
{
    self->position.y -= g_flutterTintValueSteps[self->variant];
    AdvanceSceneKeyframe(self, g_flutterTintKeyframes[self->variant], &g_flutterTintKeyframeSettings[self->variant]);
}
