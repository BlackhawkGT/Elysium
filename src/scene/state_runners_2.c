#include "entity.h"
#include "game_functions.h"
#include "scene_effect_state_runners.h"
#include "scene_message_triggers.h"
#include "common_entity_dispatchers.h"
#include "compact_scene_work.h"
#include "scalar_types.h"
#include "units.h"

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

/* 0x800EE128 */
void CalbaniaPlainsA_DespawnSmallEntity(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x800EE2C0 */
void CalbaniaPlainsA_DespawnSmallEntity2(SmallEntity *self)
{
    RemoveSmallEntity(self);
}

/* 0x800F92A0 */
void CalbaniaPlainsB_DespawnSmallEntity(SmallEntity *self)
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

/* 0x800ED3F8 */
void TutorialHints_StartDialogueNow(SmallEntity *trigger)
{
    StartDialogueAndSetFlag(trigger);
}

extern void (*g_fogFaderStates[])(Unit *self, FogFaderWork *data);

/* 0x800F68A8 */
void UpdateFogFader(Unit *self)
{
    g_fogFaderStates[self->state](self, (FogFaderWork *)&self->data);
}

extern UnitDataFunc g_screenWaveStates[];

/* 0x800EDF30 */
void UpdateScreenWave(Unit *self)
{
    g_screenWaveStates[self->state](self, &self->data);
}

extern StreamUnitFunc g_risingSpriteStreamStates[];

/* 0x800FA034 */
void UpdateRisingSpriteStream(Unit *self)
{
    g_risingSpriteStreamStates[self->state](self, STREAM_UNIT_DATA(self));
}

extern CounterUnitFunc g_seraChargeSparkleMotherZoneDStates[];

/* 0x800F3298 */
void UpdateSeraChargeSparkle_MotherZoneD(Unit *self)
{
    g_seraChargeSparkleMotherZoneDStates[self->state](self, COUNTER_UNIT_DATA(self));
}

extern CounterUnitFunc g_seraTeleportFlashMotherZoneDStates[];

/* 0x800F2B44 */
void UpdateSeraTeleportFlash_MotherZoneD(Unit *self)
{
    g_seraTeleportFlashMotherZoneDStates[self->state](self, COUNTER_UNIT_DATA(self));
}

extern CounterUnitFunc g_shoebafunSparkleStates[];

/* 0x800F5BA8 */
void UpdateShoebafunSparkle(Unit *self)
{
    g_shoebafunSparkleStates[self->state](self, COUNTER_UNIT_DATA(self));
}

extern void (*g_starburstFlashNinoRoofStates[])(Unit *self, uint8_t *data);

/* 0x800F7230 */
void UpdateStarburstFlash_NinoRoof(Unit *self)
{
    g_starburstFlashNinoRoofStates[self->state](self, self->data.bytes);
}
