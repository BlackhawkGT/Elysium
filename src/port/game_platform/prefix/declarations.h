/* The functions that the marked lines in the game code call */
#ifndef MML2_PREFIX_DECLARATIONS_H
#define MML2_PREFIX_DECLARATIONS_H

#ifndef __cplusplus
/* Where a clear of an entity's data area really ends */
void *DataAreaEnd(void *last);
/* ResetGauges' clear, which on the PS1 runs on past the gauges */
void ClearGaugesAndTheDataAfter(void);
uint16_t *MapPieceDamageAt(unsigned piece);
uint8_t *GameFlagByteToTest(uint32_t byteNumber);
struct AreaSignal;
struct AreaSignal *AreaSignalToRead(struct AreaSignal *table, int index);
struct MapPageFileRange;
struct MapPageFileRange *MapPageFileRangeOf(int file);
uint16_t MessageTextOffset(const uint8_t *table, int index);
struct EntityPosition;
const struct EntityPosition *GameFlagBytesAsPosition(unsigned flag);
/* As a warp's area loads, the free layers and the old area's collision contacts are cleared as loading a game
   clears them, and the free places are noted */
void HookPlacesLeftBeforeWarp(void);
/* Such a place is cleared as an entity takes it, so the entity doesn't start with another stage's leftovers */
void ClearPlaceLeftBeforeWarp(void *entity);
/* Bugfix for the staff roll song so that it fades properly every time */
void SetSongLevelToFull(void);
#endif

#endif
