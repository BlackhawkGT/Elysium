#include "game_functions.h"
#include "player_struct.h"
#include "saul_kada_ruins_abc.h"
#include "saul_kada_ruins_loading.h"
#include "scene_functions.h"
#include "screen_wave_steps.h"
#include "stage_event_state.h"

/* JP 0x8004B450; US 0x8004B4F0 */
void DoNothing(void *unused)
{
}

/* 0x800E8C1C */
void DoNothingForModel(Model *self)
{
}

/* 0x800E8C24 */
void DoNothingForModel2(Model *self)
{
}

/* 0x800E7A08 */
void DoNothingForModel3(Model *self)
{
}

/* 0x800EB8BC */
void DoNothingForOpaqueRecord(Actor *self)
{
}

/* 0x800EBC50 */
void DoNothingForOpaqueRecord2(Actor *self)
{
}

/* 0x800EF5F0 */
void DoNothingForSmallEntity(SmallEntity *self)
{
}

/* 0x800EAD8C */
void Gemeinschaft_TrainScenes_DoNothing(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAD94 */
void Gemeinschaft_TrainScenes_DoNothing2(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EAD9C */
void Gemeinschaft_TrainScenes_DoNothing3(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EADA4 */
void Gemeinschaft_TrainScenes_DoNothing4(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EADAC */
void Gemeinschaft_TrainScenes_DoNothing5(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800EADB4 */
void Gemeinschaft_TrainScenes_DoNothing6(Actor *self, void *data, EventScene *scene)
{
}

/* 0x800F7EA4 */
void MandaEvent1C_DoNothing(void *unused)
{
}

/* 0x800F7EAC */
void MandaEvent1C_DoNothing2(void *unused)
{
}

/* 0x800F7EB4 */
void MandaEvent1C_DoNothing3(void *unused)
{
}

/* 0x800F7EBC */
void MandaEvent1C_DoNothing4(void *unused)
{
}

/* 0x80100260 */
void MandaRuinsA_DoNothing3(SmallEntity *self)
{
}

/* 0x801029AC */
void MandaRuinsEvent1A_DoNothing2(void *unused)
{
}

/* 0x800E7B3C */
void NinoRoof_DoNothing2(StageEventState *state)
{
}

/* 0x800E7A58 */
void SaulKadaEvent5D_DoNothing(void *unused)
{
}

/* 0x800E7A60 */
void SaulKadaEvent5D_DoNothing2(void *unused)
{
}

/* 0x800E7A68 */
void SaulKadaEvent5D_DoNothing3(void *unused)
{
}

/* 0x800E7C4C */
void SaulKadaEvent5D_DoNothing4(void *unused)
{
}

/* 0x800E80C0 */
void SaulKadaEvent5E_DoNothing(void *unused)
{
}

/* 0x800E80C8 */
void SaulKadaEvent5E_DoNothing2(void *unused)
{
}

/* 0x800E79BC */
void SaulKadaRuins_DoNothing(StageEventState *state)
{
}

/* 0x800E7A54 */
void SaulKadaRuins_DoNothing2(StageEventState *state)
{
}

/* 0x800E7A5C */
void SaulKadaRuins_DoNothing3(StageEventState *state)
{
}

/* 0x800E7A64 */
void SaulKadaRuins_DoNothing4(StageEventState *state)
{
}

/* 0x800E8268 */
void SaulKadaRuins_DoNothing5(StageEventState *state)
{
}

/* 0x800E788C */
void SaulKadaRuinsE_DoNothing(StageEventState *state)
{
}

/* 0x800F2DC4 */
void Stage3AEvent_DoNothing(void *unused)
{
}

/* 0x800F2DCC */
void Stage3AEvent_DoNothing2(void *unused)
{
}

/* 0x800F2E48 */
void Stage3AEvent_DoNothing3(void *unused)
{
}

/* 0x800F2E50 */
void Stage3AEvent_DoNothing4(void *unused)
{
}

/* 0x800F2E58 */
void Stage3AEvent_DoNothing5(void *unused)
{
}

/* 0x800F2ED8 */
void Stage3AEvent_DoNothing6(void *unused)
{
}

/* 0x800F2EE0 */
void Stage3AEvent_DoNothing7(void *unused)
{
}

/* 0x800F2EE8 */
void Stage3AEvent_DoNothing8(void *unused)
{
}

/* 0x800F33E0 */
void Stage3AEvent_DoNothing9(void *unused)
{
}

/* 0x800F784C */
void SulphurBottomDeckEvent5A_DoNothing(void *unused)
{
}

/* 0x800F7854 */
void SulphurBottomDeckEvent5A_DoNothing2(void *unused)
{
}

/* 0x800F785C */
void SulphurBottomDeckEvent5A_DoNothing3(void *unused)
{
}

/* 0x800E7458 */
void DoNothingForStageArea(StageEventState *state)
{
}

/* 0x800E749C */
void DoNothingForStageArea2(StageEventState *state)
{
}

/* 0x800390B8 */
void IgnoreMapTileColor(void)
{
}

/* 0x800E78E0 */
void UpdateSaulKadaRuins_MessageTriggerArea(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaRuinsMessageTrigger, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}

void UpdateSaulKadaRuinsE_Area5(StageEventState *state)
{
    if (state->step == 0) {
        SpawnStageEntities(g_saulKadaRuinsESaulKadaRuinsMessageTrigger, 1);
        state->step++;
    }
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED)) {
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
    }
}
