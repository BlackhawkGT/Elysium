#ifndef MML2_ENTITY_LINK_HELPERS_H
#define MML2_ENTITY_LINK_HELPERS_H

#include "scalar_types.h"

uint32_t EncodeEntityIdForLink(uint32_t index);
uint32_t StoreEntityLink(uint16_t *link, uint32_t sphereId);

#endif
