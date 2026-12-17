#ifndef MML2_MAIN_DISC_SECTOR_RING_H
#define MML2_MAIN_DISC_SECTOR_RING_H

#include "main_disc_read_callback.h"
#include "main_state_words.h"
#include "state_tables.h"

/* Both tables are indexed by the sector type minus one. The first starts a part of the file, and the second takes
   its later sectors. */
extern Handler g_discEntryBeginHandlers[];
extern Handler g_discEntrySectorHandlers[];

/* The ring of sectors in g_discSectorRing. These say which places in the ring hold a sector, the next one to read
   and the next one to fill. */
extern uint8_t g_discRingSectorReady[MAIN_DISC_READY_SECTOR_COUNT];
extern uint32_t g_discRingReadIndex;
extern uint32_t g_discRingWriteIndex;

void ReadDiscFileSectors(DiscReadState *record);
void ReceiveDiscSector(uint8_t interrupt, uint8_t *result, unsigned long *sector);

#endif
