#ifndef MML2_STAGE3A_BATTLE_SCENE_H
#define MML2_STAGE3A_BATTLE_SCENE_H

#include "position_spot.h"

extern PositionSpot g_stage3ACutsceneBattleEffectSpots[8];
extern PositionSpot g_stage3AEventPart1Cue5SpotOffsets[4];
extern PositionSpot g_stage3ACue7CutsceneBattleEffectSpots[8];
extern PositionSpot g_stage3ACue7SulphurBottomCannonShellSpots[12];

void Stage3A_SpawnCannonShell(short *position);

#endif
