#include "event_scene.h"
#include "scene_event_runners.h"
#include "state_tables.h"

void PlayStageEventScene(EventScene *scene);
void PlayStage02Event(EventScene *scene);
void PlayStage03Event(EventScene *scene);
void PlayStage39Event05(EventScene *scene);
void PlayStage3AEvent(EventScene *scene);
void PlayStage01Event(EventScene *scene);
void PlayStageEventScene08(EventScene *scene);
void PlayMandaRuinsEvent09(EventScene *scene);
void PlayMandaRuinsEvent0A(EventScene *scene);
void PlayMandaRuinsEvent0B(EventScene *scene);
void PlayMandaRuinsEvent0C(EventScene *scene);
void PlayFlutterEvent0D(EventScene *scene);
void PlayMandaRuinsEvent0E(EventScene *scene);
void PlayMandaRuinsEvent0F(EventScene *scene);
void PlayCalbaniaEvent10(EventScene *scene);
void PlayCalbaniaEvent11(EventScene *scene);
void PlayCalincaEvent12(EventScene *scene);
void PlayStage1CEvent(EventScene *scene);
void PlayMandaEvent14(EventScene *scene);
void PlayNinoRuinsEvent15(EventScene *scene);
void PlayNinoRuinsEvent16(EventScene *scene);
void PlayNinoRuinsEvent17(EventScene *scene);
void PlayStage49Event(EventScene *scene);
void PlayNinoRuinsEvent19(EventScene *scene);
void PlayMandaRuinsEvent1A(EventScene *scene);
void PlayMandaEvent1B(EventScene *scene);
void PlayMandaEvent1C(EventScene *scene);
void PlayCalbaniaEvent1D(EventScene *scene);
void PlayCalbaniaEvent1E(EventScene *scene);
void PlayCalbaniaEvent1F(EventScene *scene);
void PlayCalbaniaEvent20(EventScene *scene);
void PlayCalbaniaEvent21(EventScene *scene);
void PlayCalbaniaEvent22(EventScene *scene);
void PlayCalbaniaEvent23(EventScene *scene);
void PlayCalbaniaEvent24(EventScene *scene);
void PlayCalbaniaEvent25(EventScene *scene);
void PlayCalbaniaEvent26(EventScene *scene);
void PlayCalincaEvent27(EventScene *scene);
void PlayForbiddenIslandEvent28(EventScene *scene);
void PlayForbiddenIslandEvent29(EventScene *scene);
void PlayForbiddenIslandEvent2A(EventScene *scene);
void PlayMandaEvent2B(EventScene *scene);
void PlaySaulKadaRuinsEvent2C(EventScene *scene);
void PlaySaulKadaRuinsEvent2D(EventScene *scene);
void PlaySaulKadaRuinsEvent2E(EventScene *scene);
void PlaySaulKadaRuinsEvent2F(EventScene *scene);
void PlayStageEventScene30(EventScene *scene);
void PlayStage46Event31(EventScene *scene);
void PlayNinoEvent32(EventScene *scene);
void PlayNinoEvent33(EventScene *scene);
void PlayNinoEvent34(EventScene *scene);
void PlayNinoEvent35(EventScene *scene);
void PlayNinoEvent36(EventScene *scene);
void PlayNinoEvent37(EventScene *scene);
void PlayNinoEvent38(EventScene *scene);
void PlayNinoEvent39(EventScene *scene);
void PlayNinoEvent3A(EventScene *scene);
void PlayNinoEvent3B(EventScene *scene);
void PlayStage46Event3C(EventScene *scene);
void PlayNinoEvent3D(EventScene *scene);
void PlayNinoEvent3E(EventScene *scene);
void PlayStage52Event(EventScene *scene);
void PlaySaulKadaRuinsEvent40(EventScene *scene);
void PlaySaulKadaRuinsEvent41(EventScene *scene);
void PlaySaulKadaRuinsEvent42(EventScene *scene);
void PlaySaulKadaRuinsEvent43(EventScene *scene);
void PlaySaulKadaRuinsEvent44(EventScene *scene);
void PlaySaulKadaRuinsEvent45(EventScene *scene);
void PlaySaulKadaRuinsEvent46(EventScene *scene);
void PlaySaulKadaRuinsEvent47(EventScene *scene);
void PlayCalincaRuinsEvent48(EventScene *scene);
void PlayCalincaRuinsEvent49(EventScene *scene);
void PlayCalincaRuinsEvent4A(EventScene *scene);
void PlayCalincaRuinsEvent4B(EventScene *scene);
void PlayFlutterEvent4C(EventScene *scene);
void PlayCalincaEvent4D(EventScene *scene);
void PlayCalincaEvent4E(EventScene *scene);
void PlayCalincaEvent4F(EventScene *scene);
void PlayAbandonedMineEvent50(EventScene *scene);
void PlayAbandonedMineEvent51(EventScene *scene);
void PlayAbandonedMineEvent52(EventScene *scene);
void PlayAbandonedMineEvent53(EventScene *scene);
void PlayAbandonedMineEvent54(EventScene *scene);
void PlayCalincaEvent55(EventScene *scene);
void PlayMandaEvent56(EventScene *scene);
void PlayCalbaniaEvent57(EventScene *scene);
void PlaySaulKadaEvent58(EventScene *scene);
void PlaySulphurBottomDeckEvent59(EventScene *scene);
void PlaySulphurBottomDeckEvent5A(EventScene *scene);
void PlaySulphurBottomDeckEvent5B(EventScene *scene);
void PlaySaulKadaEvent5C(EventScene *scene);
void PlaySaulKadaEvent5D(EventScene *scene);
void PlaySaulKadaEvent5E(EventScene *scene);
void PlayNinoRuinsEvent5F(EventScene *scene);
void PlayStage53Event60(EventScene *scene);
void PlayStage53Event61(EventScene *scene);
void PlayStage53Event62(EventScene *scene);
void PlaySaulKadaRuinsEvent63(EventScene *scene);
void PlaySulphurBottomEvent64(EventScene *scene);
void PlaySulphurBottomEvent65(EventScene *scene);
void PlaySulphurBottomEvent66(EventScene *scene);
void PlaySulphurBottomEvent67(EventScene *scene);
void PlayStage39Event68(EventScene *scene);
void PlayCalbaniaEvent69(EventScene *scene);
void PlayElysiumEvent(EventScene *scene);
void PlayMotherZoneEvent6B(EventScene *scene);
void PlayMotherZoneEvent6C(EventScene *scene);
void PlayMotherZoneEvent6D(EventScene *scene);
void PlayStage57Event(EventScene *scene);
void PlayStage54Event6F(EventScene *scene);
void PlayFlutterEvent70(EventScene *scene);
void PlayCalincaEvent71(EventScene *scene);
void PlayCalincaEvent72(EventScene *scene);
void PlayCalincaEvent73(EventScene *scene);
void PlayFlutterEvent74(EventScene *scene);
void PlayMotherZoneEvent75(EventScene *scene);
void PlayStage54Event76(EventScene *scene);

/* 0x800DC228 */
EventSceneStepFunc g_eventScenes[119] = {
    PlayStageEventScene,
    0,
    0,
    PlayStage02Event,
    PlayStage03Event,
    PlayStage39Event05,
    PlayStage3AEvent,
    PlayStage01Event,
    PlayStageEventScene08,
    PlayMandaRuinsEvent09,
    PlayMandaRuinsEvent0A,
    PlayMandaRuinsEvent0B,
    PlayMandaRuinsEvent0C,
    PlayFlutterEvent0D,
    PlayMandaRuinsEvent0E,
    PlayMandaRuinsEvent0F,
    PlayCalbaniaEvent10,
    PlayCalbaniaEvent11,
    PlayCalincaEvent12,
    PlayStage1CEvent,
    PlayMandaEvent14,
    PlayNinoRuinsEvent15,
    PlayNinoRuinsEvent16,
    PlayNinoRuinsEvent17,
    PlayStage49Event,
    PlayNinoRuinsEvent19,
    PlayMandaRuinsEvent1A,
    PlayMandaEvent1B,
    PlayMandaEvent1C,
    PlayCalbaniaEvent1D,
    PlayCalbaniaEvent1E,
    PlayCalbaniaEvent1F,
    PlayCalbaniaEvent20,
    PlayCalbaniaEvent21,
    PlayCalbaniaEvent22,
    PlayCalbaniaEvent23,
    PlayCalbaniaEvent24,
    PlayCalbaniaEvent25,
    PlayCalbaniaEvent26,
    PlayCalincaEvent27,
    PlayForbiddenIslandEvent28,
    PlayForbiddenIslandEvent29,
    PlayForbiddenIslandEvent2A,
    PlayMandaEvent2B,
    PlaySaulKadaRuinsEvent2C,
    PlaySaulKadaRuinsEvent2D,
    PlaySaulKadaRuinsEvent2E,
    PlaySaulKadaRuinsEvent2F,
    PlayStageEventScene30,
    PlayStage46Event31,
    PlayNinoEvent32,
    PlayNinoEvent33,
    PlayNinoEvent34,
    PlayNinoEvent35,
    PlayNinoEvent36,
    PlayNinoEvent37,
    PlayNinoEvent38,
    PlayNinoEvent39,
    PlayNinoEvent3A,
    PlayNinoEvent3B,
    PlayStage46Event3C,
    PlayNinoEvent3D,
    PlayNinoEvent3E,
    PlayStage52Event,
    PlaySaulKadaRuinsEvent40,
    PlaySaulKadaRuinsEvent41,
    PlaySaulKadaRuinsEvent42,
    PlaySaulKadaRuinsEvent43,
    PlaySaulKadaRuinsEvent44,
    PlaySaulKadaRuinsEvent45,
    PlaySaulKadaRuinsEvent46,
    PlaySaulKadaRuinsEvent47,
    PlayCalincaRuinsEvent48,
    PlayCalincaRuinsEvent49,
    PlayCalincaRuinsEvent4A,
    PlayCalincaRuinsEvent4B,
    PlayFlutterEvent4C,
    PlayCalincaEvent4D,
    PlayCalincaEvent4E,
    PlayCalincaEvent4F,
    PlayAbandonedMineEvent50,
    PlayAbandonedMineEvent51,
    PlayAbandonedMineEvent52,
    PlayAbandonedMineEvent53,
    PlayAbandonedMineEvent54,
    PlayCalincaEvent55,
    PlayMandaEvent56,
    PlayCalbaniaEvent57,
    PlaySaulKadaEvent58,
    PlaySulphurBottomDeckEvent59,
    PlaySulphurBottomDeckEvent5A,
    PlaySulphurBottomDeckEvent5B,
    PlaySaulKadaEvent5C,
    PlaySaulKadaEvent5D,
    PlaySaulKadaEvent5E,
    PlayNinoRuinsEvent5F,
    PlayStage53Event60,
    PlayStage53Event61,
    PlayStage53Event62,
    PlaySaulKadaRuinsEvent63,
    PlaySulphurBottomEvent64,
    PlaySulphurBottomEvent65,
    PlaySulphurBottomEvent66,
    PlaySulphurBottomEvent67,
    PlayStage39Event68,
    PlayCalbaniaEvent69,
    PlayElysiumEvent,
    PlayMotherZoneEvent6B,
    PlayMotherZoneEvent6C,
    PlayMotherZoneEvent6D,
    PlayStage57Event,
    PlayStage54Event6F,
    PlayFlutterEvent70,
    PlayCalincaEvent71,
    PlayCalincaEvent72,
    PlayCalincaEvent73,
    PlayFlutterEvent74,
    PlayMotherZoneEvent75,
    PlayStage54Event76,
};
