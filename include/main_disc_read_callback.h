#ifndef MML2_MAIN_DISC_READ_CALLBACK_H
#define MML2_MAIN_DISC_READ_CALLBACK_H

#include "libds.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_disc_queue_dispatch.h"

#define MAIN_DISC_READY_SECTOR_COUNT 20
extern uint8_t g_discSectorRing[MAIN_DISC_READY_SECTOR_COUNT * 2048];

void StartDiscSectorRing(uint8_t interrupt, uint8_t *result);
void StartDiscSectorDirect(uint8_t interrupt, uint8_t *result);
void ReceiveDiscSectorDirect(uint8_t interrupt, uint8_t *result, unsigned long *sector);

#endif
