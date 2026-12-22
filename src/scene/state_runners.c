#include "common_entity_dispatchers.h"
#include "compact_scene_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_functions.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_effect_state_runners.h"
#include "scene_event_steps.h"
#include "scene_message_triggers.h"
#include "sera_black_hole_steps.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[];

extern UnitFunc g_seraBlackHoleStates[];

extern UnitFunc g_gemeinschaftGlydeCarGlowCalincaTundraBVariants[];

extern EventSceneStepFunc g_eventScene14Steps[];

extern void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data);

/* 0x800F34F0 */
void UpdateSeraBlackHole(Unit *self)
{
    g_seraBlackHoleStates[self->state](self);
}

/* 0x800ED088 */
void RunEventScene14(EventScene *scene)
{
    g_eventScene14Steps[scene->step](scene);
}

/* 0x800EE960 */
void UpdateCutsceneLightEffect(Unit *self)
{
    g_cutsceneLightEffectStates[self->subtype][self->state](self);
}

void UpdateCutsceneLightEffect_FlutterE(Unit *self)
{
    g_flutterECutsceneLightEffectStates[self->subtype][self->state](self);
}

/* 0x80052FFC */
void DespawnSmallEntity(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x80100A14 */
void DespawnSmallEntity2(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x800F61CC */
void ShowMessageNow(SmallEntity *trigger)
{
    ShowMessageAndSetFlag(trigger);
}

/* 0x800F68A8 */
void UpdateFogFader(Unit *self)
{
    g_fogFaderStates[self->state](self, (FogFaderWork *)&self->data);
}

/* 0x800FAFB0 */
void GemeinschaftGlydeCarGlow_CalincaTundraB_RunSteadyGlow(Unit *self)
{
    g_gemeinschaftGlydeCarGlowCalincaTundraBSteadyGlowStates[self->state](self);
}

/* 0x800FAF74 */
void UpdateGemeinschaftGlydeCarGlow_CalincaTundraB(Unit *self)
{
    ENTITY_HANDLER(self, g_gemeinschaftGlydeCarGlowCalincaTundraBVariants, variant)(self);
}
