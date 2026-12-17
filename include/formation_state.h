#ifndef MML2_FORMATION_STATE_H
#define MML2_FORMATION_STATE_H

#include "scalar_types.h"

struct FormationSpot;

typedef struct FormationState {
    struct EncounterFormation *currentFormation;
    struct FormationSpot *formationSpotCursor;
    char *formationMemberCursor;
    uint8_t formationTiming;
    uint8_t unusedFormationSetting;
    uint8_t encounterMusicMode;
    uint8_t nextEncounterMusicMode;
    uint8_t battleMusicRequested;
} FormationState;

extern FormationState g_formationState;

#endif
