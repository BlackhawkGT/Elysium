#ifndef MML2_COLLISION_LINKS_H
#define MML2_COLLISION_LINKS_H

#include "scalar_types.h"

struct EntityBody;
extern int32_t g_modelLiveMasks[2];
void ClearCollisionLinkIfOwned(void *owner, struct EntityBody *entity);

#endif
