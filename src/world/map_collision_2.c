#include "ps1_libgte.h"
#include "angles.h"
#include "collision_functions.h"
#include "entity.h"
#include "game_functions.h"
#include "map_collision_ahead.h"
#include "map_trigger_search.h"
#include "map_collision_sweep.h"
#include <INLINE_C.H>

/* 0x80044568 */
int TestMapMoveAhead(Actor *entity, uint32_t heading, short distance)
{
    /* The GTE reads 8 bytes and keeps its intermediate vectors in aligned places on the stack. */
    struct {
        uint32_t matrix[8];
        VECTOR rotated;
        VECTOR target;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.target.x = (uint32_t)entity->position.components.x.value + ((uint32_t)work.rotated.x << 16);
    work.target.y = (uint32_t)entity->position.components.y.value + ((uint32_t)work.rotated.y << 16);
    work.target.z = (uint32_t)entity->position.components.z.value + ((uint32_t)work.rotated.z << 16);
    return TestLineMapCollision((EntityPosition *)&work.target, &entity->position.coordinates, entity->collisionShape,
                                GetEntityCollisionGroup(entity->index));
}

/* 0x80044810 */
int TestMoveAhead(Actor *entity, uint32_t heading, short distance)
{
    struct {
        uint32_t matrix[8];
        VECTOR rotated;
        VECTOR target;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.target.x = (uint32_t)entity->position.components.x.value + ((uint32_t)work.rotated.x << 16);
    work.target.y = (uint32_t)entity->position.components.y.value + ((uint32_t)work.rotated.y << 16);
    work.target.z = (uint32_t)entity->position.components.z.value + ((uint32_t)work.rotated.z << 16);
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    return SweepBoxAgainstMapCells((EntityPosition *)&work.target, &entity->position.coordinates,
                                   (signed char)entity->airborne, GetEntityCollisionGroup(entity->index));
}

/* 0x80044698 */
int TestMapLineAhead(EntityBody *entity, short *from, uint32_t heading, short distance)
{
    struct {
        int matrix[8];
        VECTOR rotated;
        VECTOR end;
        VECTOR start;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.end.x = ((uint32_t)from[0] + (uint32_t)work.rotated.x) << 16;
    work.end.y = ((uint32_t)from[1] + (uint32_t)work.rotated.y) << 16;
    work.end.z = ((uint32_t)from[2] + (uint32_t)work.rotated.z) << 16;
    work.start.x = (uint32_t)from[0] << 16;
    work.start.y = (uint32_t)from[1] << 16;
    work.start.z = (uint32_t)from[2] << 16;
    return TestLineMapCollision((EntityPosition *)&work.end, (EntityPosition *)&work.start, entity->collisionShape,
                                GetEntityCollisionGroup(entity->index));
}

/* 0x8004494C */
uint32_t SweepMapLineAhead(EntityBody *entity, short *from, uint32_t heading, short distance)
{
    struct {
        int matrix[8];
        VECTOR rotated;
        VECTOR end;
        VECTOR start;
        SVECTOR ahead;
    } work;

    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixY(heading & ANGLE_MASK, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.ahead = 0;
    work.ahead.z = -distance;
    gte_ldv0(&work.ahead);
    gte_rt();
    gte_stlvnl(&work.rotated);
    work.end.x = ((uint32_t)from[0] + (uint32_t)work.rotated.x) << 16;
    work.end.y = ((uint32_t)from[1] + (uint32_t)work.rotated.y) << 16;
    work.end.z = ((uint32_t)from[2] + (uint32_t)work.rotated.z) << 16;
    work.start.x = (uint32_t)from[0] << 16;
    work.start.y = (uint32_t)from[1] << 16;
    work.start.z = (uint32_t)from[2] << 16;
    SetCollisionOffset((uint32_t *)entity->collisionShape);
    return SweepBoxAgainstMapCells((EntityPosition *)&work.end, (EntityPosition *)&work.start,
                                   (signed char)entity->airborne, GetEntityCollisionGroup(entity->index));
}
