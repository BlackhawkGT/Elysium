#include "state_tables.h"

void DrillBon_Variant2_DriveAndDescend(Actor *self, EventScene *scene);
void DrillBon_Variant2_DriveAndTurn(Actor *self, struct EventScene *context);
void DrillBon_Variant2_SpinAndDriveOff(Actor *self, EventScene *scene);

/* 0x80106BC0 */
ActorSceneFunc g_drillBonVariant2SceneMoves[] = {
    DrillBon_Variant2_DriveAndDescend,
    DrillBon_Variant2_DriveAndTurn,
    DrillBon_Variant2_SpinAndDriveOff,
};
