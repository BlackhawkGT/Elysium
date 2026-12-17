#ifndef MML2_ENTITY_SIGHT_CHECKS_H
#define MML2_ENTITY_SIGHT_CHECKS_H

#include "player_struct.h"
#include "struct_copies.h"

/* Bits of the result byte a sight check fills in. BLOCKED means the line hit the map. */
#define SIGHT_CHECK_BLOCKED 0x01
#define SIGHT_CHECK_DONE 0x40
#define SIGHT_CHECK_STARTED 0x80

SmallEntity *StartSightCheck(Actor *entity, uint32_t height, const PartPosition *from, uint32_t range,
                             uint32_t targetAndPart, uint8_t *result, uint32_t maxSteps);
SmallEntity *StartSightCheckToPlayer(Actor *entity, uint32_t height, const PartPosition *from, uint32_t range,
                                     uint8_t *result, uint32_t maxSteps);

#endif
