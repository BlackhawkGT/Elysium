#ifndef MML2_PLAYER_INITIALIZATION_H
#define MML2_PLAYER_INITIALIZATION_H

#include "collision_shape.h"
#include "scalar_types.h"

extern CollisionShape g_playerDefaultCollisionShape;
/* 0x80110871 - which of the three mesh sets the loaded body file holds; special weapons work only with set 0 */
#define g_playerBodyFileVariant (*(uint8_t *)FILE_MEMORY(0x80110871))

#endif
