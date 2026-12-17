#ifndef MML2_SCENE_MAP_SETUP_H
#define MML2_SCENE_MAP_SETUP_H

#include "scalar_types.h"

typedef void (*SceneVoidCallback)(void);
typedef void (*SceneModeCallback)(int mode);

extern uint8_t g_stageAreaCounts[];
extern uint8_t g_stageRegions[];
extern SceneVoidCallback g_stageSetups[];
extern SceneVoidCallback g_stageFileChoosers[93];
extern SceneModeCallback g_enterAreaByStage[];
void LeaveStageFilesUnchanged(void);
void ChooseCalincaTundraAFiles(void);
void ChooseCalincaTundraBFiles(void);
void ChooseIcefieldAFiles(void);
void ChooseIcefieldBFiles(void);
void ChooseMandaRuinsBFiles(void);
void ChooseNinoShipDockFiles(void);
void ChooseNinoRoofFiles(void);
void ChooseDefensePlatformCFiles(void);
void ChooseRuminoaAFiles(void);
void ChooseRuminoaBFiles(void);
void ChooseIcefieldCFiles(void);
void ChooseCalbaniaBaseFrontFiles(void);
/* 0x800BACB0 */
void ChooseKitoVillageFiles(void);
void ChoosePokteVillageFiles(void);
void ChooseSaulKadaRuinsAFiles(void);
void ChooseSaulKadaRuinsBFiles(void);
void ChooseKimotomaAFiles(void);
void ChooseGlydesBaseAFiles(void);
void ChooseSaulKadaRuinsDFiles(void);
void ChooseNinoRuinsAFiles(void);
void ChooseStage39Files(void);
void ChooseKimotomaFFiles(void);
void ChooseFilesByStoryFlags(void);

void ChooseStageFiles(int stage);
void ResetMapMarkers(void);
void UpdateAutoNavMarker(void);
void UpdatePlayerInputState(void);

void PrepareMapData(void);
void InitializeInteractionRenderState(void);
void ResetStageEventState(int preserveReserved);
void InitializeSceneMapState(void);

#endif
