#ifndef MML2_DRILL_BON_ROAMING_H
#define MML2_DRILL_BON_ROAMING_H

#include "entity.h"
#include "drill_bon.h"
#include "drill_bon_steps.h"
#include "cell_area.h"

#define DRILL_BON_LEAVING_WALL 0x40

extern CellArea g_drillBonRoamPoint1Cells;
extern DrillBonRoamPoint g_drillBonGoalPoints[2];
extern CellArea g_drillBonArmLaunchRoamPoint1Cells;
extern DrillBonRoamPoint g_drillBonArmLaunchGoalPoints[2];
void SpawnDrillBonLaunchedArmWithSound(Actor *self, short *point, EntityRotation *rotation, uint8_t variant);
void LobDrillBonProjectileAtPlayer(Actor *self, char slow);

#endif
