/* The current map collision test, in fast memory from 0x1F8000C0: the moving point and where it came from, the wall
   box it hit and the push back, and the map cells around it (ListMapCellsAroundPoint) with their extent. */
#ifndef MML2_COLLISION_TEST_H
#define MML2_COLLISION_TEST_H

#include "collision_shape.h"
#include "scalar_types.h"

#define g_collisionPoint (*(ShortVector *)FAST_MEMORY(0x1F8000C0)) /* where the mover is tested */
/* The point copied in as a whole SVECTOR, so its pad lands on the two flags after it. */
#define g_collisionPaddedPoint (*(SVECTOR *)FAST_MEMORY(0x1F8000C0))
#define g_collisionAirborne (*(signed char *)FAST_MEMORY(0x1F8000C6))
#define g_collisionOnPlatform (*(signed char *)FAST_MEMORY(0x1F8000C7))
#define g_collisionPrevious (*(ShortVector *)FAST_MEMORY(0x1F8000C8))      /* where it was before this move */
#define g_collisionMove (*(ShortVector *)FAST_MEMORY(0x1F8000D0))          /* point minus previous */
#define g_collisionWallHeading (*(int16_t *)FAST_MEMORY(0x1F8000D6))       /* the direction the wall it touches faces */
#define g_collisionWallMin (*(ShortVector *)FAST_MEMORY(0x1F8000D8))       /* the low corner of the wall box it ran into */
#define g_collisionAgainstEntity (*(signed char *)FAST_MEMORY(0x1F8000DE)) /* set while testing against an entity's shape */
#define g_collisionPushedSides (*(uint8_t *)FAST_MEMORY(0x1F8000DF))
#define g_collisionWallMax (*(ShortVector *)FAST_MEMORY(0x1F8000E0)) /* the high corner */
#define g_collisionHitShapeType (*(uint16_t *)FAST_MEMORY(0x1F8000E6))
#define g_collisionPushBack (*(ShortVector *)FAST_MEMORY(0x1F8000E8)) /* how far the walls push the point back */
/* Some code reads the push one or two halves at a time, through their own addresses. */
#define g_collisionPushBackXY (*(uint32_t *)FAST_MEMORY(0x1F8000E8))
#define g_collisionPushBackX (*(short *)FAST_MEMORY(0x1F8000E8))
#define g_collisionPushBackY (*(short *)FAST_MEMORY(0x1F8000EA))
#define g_collisionPushBackZ (*(short *)FAST_MEMORY(0x1F8000EC))
#define g_collisionAppliedPushZ (*(short *)FAST_MEMORY(0x1F8000EE))
#define g_collisionAppliedPushXY (*(uint32_t *)FAST_MEMORY(0x1F8000F0))
#define g_collisionAppliedPushX (*(short *)FAST_MEMORY(0x1F8000F0))
#define g_collisionAppliedPushY (*(short *)FAST_MEMORY(0x1F8000F2))
/* The listed cells (g_collisionCellList), with the address worked out as a number. */
#define COLLISION_CELL(index) (*(MapCell **)FAST_MEMORY_POINTER(0x1F8000F4 + ((index) << 2)))
#define g_collisionShape (*(CollisionShape *)FAST_MEMORY(0x1F800104)) /* the mover's extent (SetCollisionOffset) */
/* The extent as min and max pairs, one word each. */
#define g_collisionShapeXRange (*(uint32_t *)FAST_MEMORY(0x1F800104))
#define g_collisionShapeYRange (*(uint32_t *)FAST_MEMORY(0x1F800108))
#define g_collisionShapeZRange (*(uint32_t *)FAST_MEMORY(0x1F80010C))

#endif
