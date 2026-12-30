#ifndef MML2_SCENE_FUNCTIONS_H
#define MML2_SCENE_FUNCTIONS_H

#include "menus.h"
#include "event_scene.h"
#include "face_animation.h"
#include "scalar_types.h"

struct AreaDoorSpot;
struct EntityFacing;
struct EntitySpawn;
struct ScheduledSpawn;
void Stage46Event31_FireCannonShell(short *position, const struct EntityFacing *rotation);
void AdvanceEventActorMotion(EventScene *scene, FaceCue *primaryKeys, FaceCue *secondaryKeys);
void RunEventSceneTimeline(EventScene *scene);
void FinishEventAfterAreaChange(EventScene *scene);
void StartPlayerAnimation53AtCue(EventScene *scene);
void OpenDoorAtCue(EventScene *scene);
void AdvanceEventScene8(EventScene *scene);

int TrySkipEventScene(void);
void RemoveEventEntity(const struct EntitySpawn *placement);

typedef struct SwirlPoint {
    short x;
    short y;
    short z;
    char w;
    char pad;
} SwirlPoint;

extern uint32_t g_unitLiveMask[2];

void RestorePlayerEquipment(void);
void StashPlayerEquipment(void);
void StartAreaTransitionWithFade(uint8_t stage, uint8_t area, const struct AreaDoorSpot *position);

struct ClearTimeSpritePosition;
void DrawEventSprite(unsigned int spriteId, unsigned int color, unsigned int layer,
                     const struct ClearTimeSpritePosition *position);

void Stage03_SetEffectSchedule(EventScene *scene, EventEffectStep *schedule, uint8_t interval);

void HideMissionBanner(void);

void ResetSceneRuntimeState(void);

void SetDifficulty(int index);

void FlutterEvent74_BuildChoiceList(DiaryMenu *menu);
void FlutterEvent74_DrawChoiceList(DiaryMenu *menu);

void SaulKadaEvent5C_PlacePlayerAndFinish(struct EventScene *scene);

void SetSpawnSchedule(struct ScheduledSpawn *schedule);
struct OpeningCrowdPlacement;
void SpawnOpeningCrowdFromList(void *scene, struct OpeningCrowdPlacement *placements);
void SpawnScheduledEntities(struct EventScene *scene);
void Stage02_ClearShrinkingScreenRect(struct EventScene *scene);
void Stage02_UpdateProjectedDepth(struct EventScene *scene);

struct Spawner;
struct Formation *PrepareRandomEncounter(struct Spawner *encounter);
int IsSpawnSpotFree(int x, int z);

int CalbaniaEvent22_RunSpawnSchedule(void);

void Stage57_DrawScreenTint(EventScene *scene);

void SpawnStage03EventStormLightning(int index);

struct PaddedShortVector;
void ForbiddenIsland_SpawnSmokePuff(struct PaddedShortVector *position, int16_t settings);

void SpawnCutsceneBattleEffectAt(unsigned short *position, unsigned char setting);

void CalbaniaEvent11_GivePiggyAndFinish(EventScene *scene);

void FlutterEvent4C_ChangeAreaAndFinish(EventScene *scene);

void CalincaEvent4F_SwapEntitiesAndFinish(EventScene *scene);

void CalincaEvent12_RemoveEntityAndFinish(EventScene *scene);

void WaitForNextFormation(struct Spawner *encounter);

void StartPlayerStandAnimation(EventScene *scene);

void CalbaniaEvent26_WalkThroughExplosions(EventScene *scene);
void MandaEvent1C_PlacePlayerAndSpawnJagdKrabbe(EventScene *scene);
void MandaEvent1C_PlayerTurnsAndRunsOff(EventScene *scene);
void MandaEvent1C_HoldPlayerFace(EventScene *scene);
void MandaEvent1C_PlayerSpeaksThenListens(EventScene *scene);
void MandaEvent1C_ListenThenPlayerSpeaks(EventScene *scene);
void MandaEvent1C_TronAndTeiselSpeak(EventScene *scene);
void ResetEventCueStep(EventScene *scene);
void SaulKadaRuinsEvent42_HoldPlayerAnimation82(EventScene *scene);
void SaulKadaRuinsEvent42_PlayerSpeaksBriefly(EventScene *scene);
void Stage03Event_CreateTenModels(EventScene *scene);
void Stage03Event_GoToArea4(EventScene *scene);
void Stage03Event_StartSlowMotionAndGoToArea1(EventScene *scene);
void Stage03Event_GoToArea2After100(EventScene *scene);
void Stage03Event_SpawnObjectAndGoToArea2(EventScene *scene);
void Stage03Event_RemoveEntitiesAndSwapModels(EventScene *scene);
void Stage03Event_GoToArea0After230(EventScene *scene);
void Stage03Event_FadeOutToBlack(EventScene *scene);
void Stage03Event_ShiftModelOnCues(EventScene *scene);
void Stage03Event_ShowEntityThenGoToArea4(EventScene *scene);
void Stage03Event_SlowMotionEffects(EventScene *scene);
void Stage03Event_SpawnUnits0FEvery4Frames(EventScene *scene);
void Stage53Event60_LoadVoiceAndChangeArea(EventScene *scene);
void Stage53Event60_ChangeToArea2(EventScene *scene);
void Stage53Event61_FadeOutThenChangeToArea1(EventScene *scene);
void Stage53Event62_WhiteOutAndChangeArea(EventScene *scene);
void SulphurBottomEvent64_SeeYouOnFlutterAndFade(EventScene *scene);

void CalincaRuinsEvent49_DoNothing(void *unused);
void CalincaRuinsEvent49_DoNothing2(void *unused);
void MandaEvent14_DoNothing(void *unused);
void MandaEvent14_DoNothing2(void *unused);
void MandaEvent14_DoNothing3(void *unused);
void MandaEvent1C_DoNothing(void *unused);
void MandaEvent1C_DoNothing2(void *unused);
void MandaEvent1C_DoNothing3(void *unused);
void MandaEvent1C_DoNothing4(void *unused);
void MandaRuinsEvent1A_DoNothing(void *unused);
void MandaRuinsEvent1A_DoNothing2(void *unused);
void SaulKadaEvent5C_RemoveUnitsOnCue2(EventScene *scene);
void SaulKadaEvent5C_RemoveUnitsOnCue3(EventScene *scene);
void SaulKadaEvent5D_DoNothing(void *unused);
void SaulKadaEvent5D_DoNothing2(void *unused);
void SaulKadaEvent5D_DoNothing3(void *unused);
void SaulKadaEvent5D_DoNothing4(void *unused);
void SaulKadaEvent5E_DoNothing(void *unused);
void SaulKadaEvent5E_DoNothing2(void *unused);
void SaulKadaRuinsEvent40_DoNothing(void *unused);
void SaulKadaRuinsEvent40_DoNothing2(void *unused);
void SaulKadaRuinsEvent40_DoNothing3(void *unused);
void SaulKadaRuinsEvent40_DoNothing4(void *unused);
void SaulKadaRuinsEvent40_DoNothing5(void *unused);
void SaulKadaRuinsEvent41_DoNothing(void *unused);
void SaulKadaRuinsEvent41_DoNothing2(void *unused);
void SaulKadaRuinsEvent42_DoNothing(void *unused);
void SaulKadaRuinsEvent42_DoNothing2(void *unused);
void SaulKadaRuinsEvent42_DoNothing3(void *unused);
void SaulKadaRuinsEvent44_DoNothing(void *unused);
void SaulKadaRuinsEvent44_DoNothing2(void *unused);
void SaulKadaRuinsEvent47_DoNothing(void *unused);
void SaulKadaRuinsEvent47_DoNothing2(void *unused);
void SaulKadaRuinsEvent47_DoNothing3(void *unused);
void SaulKadaRuinsEvent47_DoNothing4(void *unused);
void Stage03Event_DoNothing(void *unused);
void Stage03Event_DoNothing2(void *unused);
void Stage03Event_DoNothing3(void *unused);
void Stage03Event_DoNothing4(void *unused);
void Stage53Event60_DoNothing(void *unused);
void Stage53Event60_DoNothing2(void *unused);
void Stage53Event60_DoNothing3(void *unused);
void Stage53Event60_DoNothing4(void *unused);
void Stage53Event60_DoNothing5(void *unused);
void Stage53Event60_DoNothing6(void *unused);
void Stage54Event6F_Part2Cue1(void *unused);
void SulphurBottomDeckEvent5A_DoNothing(void *unused);
void SulphurBottomDeckEvent5A_DoNothing2(void *unused);
void SulphurBottomDeckEvent5A_DoNothing3(void *unused);

void CalbaniaEvent25_MovePlayerForward(EventScene *scene);
void CalbaniaEvent25_WalkInAndSwitchArea(EventScene *scene);
void CalbaniaEvent25_HidePlayerAndSignalBirdbots(EventScene *scene);
void CalbaniaEvent25_ShowPlayerAndPlaceShu(EventScene *scene);
void CalbaniaEvent25_PlayerTalksWithShu(EventScene *scene);
void CalincaEvent4E_LookAround(EventScene *scene);
void CalincaEvent4F_LookAround(EventScene *scene);
void CalincaEvent4F_WalkInAndMeetChild(EventScene *scene);
void CalincaEvent4F_HearFatherWentToRuins(EventScene *scene);
void CalincaEvent4F_AskChildAboutJoe(EventScene *scene);
void CalincaEvent4F_RollReactsAndFinish(EventScene *scene);
void CalincaRuinsEvent4A_SpawnRimblemenjiAndStartMusic(EventScene *scene);
void FlutterEvent4C_TalkAboutHelpingGramps(EventScene *scene);
void FlutterEvent4C_ExplainDropship(EventScene *scene);
void FlutterEvent4C_RecallGrampsWarningAndFinish(EventScene *scene);
void ForbiddenIslandEvent28_QuakeAndShowMessage(EventScene *scene);
void ForbiddenIslandEvent28_BlowPlayerBack(EventScene *scene);
void ForbiddenIslandEvent28_LandPlayerAmidDebris(EventScene *scene);
void ForbiddenIslandEvent28_SignalActorAndWait(EventScene *scene);
void MandaEvent1B_OpenOnTronAndSwitchArea(EventScene *scene);
void MandaEvent1B_PlayerRunsIn(EventScene *scene);
void MandaEvent1B_PlacePlayerAndWalkIn(EventScene *scene);
void MandaEvent1B_PlacePlayerAndSwitchArea(EventScene *scene);
void MandaEvent1B_HidePlayerForTronShot(EventScene *scene);
void MandaEvent1B_TronThenPlayerSpeak(EventScene *scene);
void MandaEvent1B_HidePlayerForSecondTronShot(EventScene *scene);
void MandaEvent1B_PlayerThenTronSpeak(EventScene *scene);
void MandaEvent1B_PlayerAndTronTalk(EventScene *scene);
void MandaEvent1B_HidePlayerForThirdTronShot(EventScene *scene);
void MandaEvent1B_ShowJagdKrabbeAndPlayerReplies(EventScene *scene);
void MandaEvent1B_ListenThenPlayerSpeaks(EventScene *scene);
void MandaEvent1B_HidePlayerWhileTronSpeaks(EventScene *scene);
void MandaEvent1B_PlayerAnswersAndSwitchArea(EventScene *scene);
void MandaEvent1B_HidePlayerAndDim(EventScene *scene);
void CalbaniaEvent24_PlayerTalksWithShu(EventScene *scene);
void CalbaniaEvent24_SignalBirdbot(EventScene *scene);
void CalbaniaEvent24_PlacePlayerAndSignalShu(EventScene *scene);
void CalbaniaEvent24_TurnAroundAndLeaveWithShu(EventScene *scene);
void MotherZoneEvent75_PushPlayerBackWithShaking(EventScene *scene);
void MotherZoneEvent75_PlacePlayerAndQuake(EventScene *scene);
void MotherZoneEvent75_FadeOutMusic(EventScene *scene);
void NinoEvent39_ChangeArea(EventScene *scene);
void NinoEvent39_FadeToNextAreaAndPlayVoice(EventScene *scene);
void NinoEvent39_TurnPlayerAndUnlockSkip(EventScene *scene);
void NinoEvent39_PlayerTalksThenLeaves(EventScene *scene);
void NinoEvent3A_StepForwardAndChangeArea(EventScene *scene);
void NinoEvent3A_RaisePlayerAndChangeArea(EventScene *scene);
void NinoEvent3A_HidePlayerAndChangeArea(EventScene *scene);
void NinoEvent3A_FireStreaksAndChangeArea(EventScene *scene);
void NinoEvent3A_ShowPlayerTalkingAndFadeOut(EventScene *scene);
void NinoEvent3B_SpawnNinoRoofEffect(int setting);
void NinoRuinsEvent19_StartVoice(EventScene *scene);
void NinoRuinsEvent19_ClearActorsAndPlacePlayer(EventScene *scene);
void NinoRuinsEvent19_AnimateKlaymoorAndStepBack(EventScene *scene);
void NinoRuinsEvent19_RevealBola(EventScene *scene);
void NinoRuinsEvent19_FadeOutKlaymoorAndRunForward(EventScene *scene);
void SaulKadaRuinsEvent2F_PlacePlayer(EventScene *scene);
void SulphurBottomEvent66_WalkInAndPraiseSecondKey(EventScene *scene);
void SulphurBottomEvent66_AskAboutGuildmaster(EventScene *scene);
void SulphurBottomEvent66_DescribeKimotoma(EventScene *scene);
void SulphurBottomEvent66_ReportRuinsAndFadeOut(EventScene *scene);
void SulphurBottomEvent67_WalkInAndHearThreeKeysDown(EventScene *scene);
void SulphurBottomEvent67_TalkAboutLastKey(EventScene *scene);
void SulphurBottomEvent67_TalkAboutAttackersManpower(EventScene *scene);
void SulphurBottomEvent67_ProtectCityFirstAndFade(EventScene *scene);

#endif
