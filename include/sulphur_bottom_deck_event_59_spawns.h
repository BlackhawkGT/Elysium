#ifndef MML2_SULPHUR_BOTTOM_DECK_EVENT_59_SPAWNS_H
#define MML2_SULPHUR_BOTTOM_DECK_EVENT_59_SPAWNS_H
#include "entity_spawn.h"
#include "position_spot.h"
#include "scalar_types.h"
extern PositionSpot g_sulphurBottomDeckEvent59SpriteRowsFacingBackSpots[4];
extern PositionSpot g_sulphurBottomDeckEvent59EffectSpots[11];
extern PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot1;
extern PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot2;
extern PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot3;
extern EntitySpawn g_sulphurBottomDeckEvent59BonneDrache[1];
void SulphurBottomDeckEvent59_SpawnSmoke(PositionSpot *spot);
void SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(PositionSpot *spot);
void SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(PositionSpot *spot);
void SpawnSulphurBottomDeckScreenTint(uint32_t red, uint32_t green, uint32_t blue, uint32_t colorCode);
typedef struct SulphurBottomDeckEvent59BlastSpots {
    PositionSpot blastSpot1;
    PositionSpot blastSpot2;
} SulphurBottomDeckEvent59BlastSpots;
extern SulphurBottomDeckEvent59BlastSpots g_sulphurBottomDeckEvent59BlastSpots;
#endif
