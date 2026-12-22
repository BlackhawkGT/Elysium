#include "gemeinschaft_glyde_car_shot.h"
#include "missile_calinca_states.h"
#include "state_tables.h"

/* 0x800FD898 in DAT/ST0E01T.BIN */
CalincaMissileStateFunc g_gemeinschaftGlydeCarShotStates[] = {
    GemeinschaftGlydeCarShot_LaunchMissile,
    GemeinschaftGlydeCarShot_FlyMissile,
};
