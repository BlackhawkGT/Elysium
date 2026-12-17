/* In random encounters, a stage's encounter list (g_stageEncounters) picks a formation, and the one being fought is
   g_currentFormation. */
#ifndef MML2_ENCOUNTERS_H
#define MML2_ENCOUNTERS_H

#include "entity_stats.h"
#include "scalar_types.h"

typedef struct EncounterFormation {
    uint8_t *members; /* the formation's members (g_formationMemberCursor starts here) */
    union {
        /* Bits 0-1 say how the members are placed (PrepareRandomEncounter), bits 2-3 are added to the tracking
           kind, and SpawnFormation also tests bit 0. */
        uint8_t flags;
        uint16_t pick; /* bits 4 and up are PickFormation's argument */
    } selection;
    int16_t offset;        /* how far from the player the formation is placed */
    int16_t leaveDistance; /* members farther than this from the player count as left behind */
    int16_t leaveFrames;   /* frames a left-behind member is kept (IsSpawnLeftBehind's reset) */
} EncounterFormation;

extern EntityStats **g_difficultyEntityStats[5];
extern EntityStats **g_difficultyEntityVariantStats[5];

void CopySpawnSettings(void *dst, const void *src);
void PlaceSpawnedEntity(void *dst, const void *src, int angleDelta);
void *PickRandomEncounter(void);

#endif
