#ifndef MML2_STAGE_FUNCTIONS_H
#define MML2_STAGE_FUNCTIONS_H

#include "callbacks.h"

#include "handler_tables.h"
#include "scalar_types.h"
#include "stage_event_state.h"

struct Actor;
struct EntityBody;
struct Model;

uint8_t *SpawnCountedFrongel(short *placement, uint8_t variant, int setting, int countingGroup);

int SpawnAndPlaceActor(void *settings, void *placement, struct Actor **spawnedActor);
int PlaceRollAtYosyonkeEntrance(struct EntityBody *actor);

typedef struct CalincaAreaEventState {
    uint8_t state;
    uint8_t pad1;
    short timer;
    struct Actor *ents[3];
} CalincaAreaEventState;

struct SmallEntity *SpawnGlydesBaseMessageTrigger(uint8_t variant, uint16_t message);
struct Model *SpawnGlydesBaseGateKey(int itemIndex);

struct FlaggedEntitySpawn;
struct Actor *SpawnPlacedActor(struct FlaggedEntitySpawn *spawn, signed char untracked);
uint32_t PlaceActorAtYosyonkeEntrance(struct EntityBody *actor);
int NinoShipDock_PlayBannerDialogue(StageEventState *state);

void SetNinoRoofCenterPieces(int pieceState);

typedef union StageEventWords {
    StageEventState state;
    struct {
        uint16_t stepAndSubStep;
        uint16_t phaseAndSubPhase;
    } pairs;
} StageEventWords;

#define STAGE_EVENT_DATA(state) ((StageEventWords *)(state))

int SpawnActorFromSpawnList(void *settings, void *placement);

uint8_t *SpawnCountedGlydeDrache(short *placement, int variant, int setting, int setting2, int setting3,
                                 short *targetSpot, int countingGroup);
int DefensePlatformA_PlayBannerDialogue(StageEventState *state);
int DefensePlatformB_PlayBannerDialogue(StageEventState *state);

int ServbotMoleSpawner_SpawnMole(void *self, short *position);

int Kimotoma_PlayDialogue(StageEventState *state);

int InsertBestTime(void *unused);

void SpawnActorsByAliveCount(struct SmallEntity *self);

struct SpawnSpot;
uint8_t *SpawnCountedGlydeDracheAtPoint(int kind, int setting, struct SpawnSpot *rec, int countingGroup);

extern StageAreaUpdate g_guildRuinsLayout1AreaUpdates[];
extern StageAreaUpdate g_guildRuinsLayout2AreaUpdates[];
extern StageAreaUpdate g_guildRuinsLayout3AreaUpdates[];

extern StageAreaUpdate *g_pokteMayorsHomeAreaUpdates[];

int KimotomaA_PlayBannerDialogue(StageEventState *state);

void RaceCourse_RunStep(struct SmallEntity *self);

uint32_t PlaySaulKadaRuinsB_MissionStart(struct StageEventState *state, int message);
void EnablePlayerDampeningByStage(void);

#endif
