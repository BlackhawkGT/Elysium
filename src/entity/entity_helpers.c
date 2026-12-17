#include "ps1_libgte.h"
#include "entity_sight_check_views.h"
#include "entity_cell_marks.h"
#include "effects_small.h"
#include "entity_sight_checks.h"
#include "libgte.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "map_render_state.h"
#include "player.h"
#include "player_struct.h"
#include "sky_effects.h"
#include <INLINE_C.H>
#include "entity_link_helpers.h"
#include "reaverbot_functions.h"

/* 0x80045B94 */
int TransformPlayerRelativePoint(Actor *entity, int distance, int extraPitch, int extraHeading)
{
    Player *player = &g_player;
    struct {
        int matrix[8];
        VECTOR rotated;
        SVECTOR vec;
    } work;

    if (player->rotation.pitch < 0) {
        work.vec.x = player->rotation.pitch + (short)extraPitch;
    } else {
        work.vec.x = (short)extraPitch;
    }
    work.vec.y = player->rotation.heading + (short)extraHeading;
    work.vec.z = 0;
    work.matrix[0] = 4096;
    work.matrix[1] = 0;
    work.matrix[2] = 4096;
    work.matrix[3] = 0;
    work.matrix[4] = 4096;
    work.matrix[5] = 0;
    work.matrix[6] = 0;
    work.matrix[7] = 0;
    RotMatrixYXZ(&work.vec, (MATRIX *)work.matrix);
    gte_SetRotMatrix(work.matrix);
    gte_SetTransMatrix(work.matrix);
    *(uint32_t *)&work.vec = 0;
    work.vec.z = -(short)distance;
    gte_ldv0(&work.vec);
    gte_rt();
    gte_stlvnl(&work.rotated);
    entity->position.components.x.value =
        (uint32_t)player->position.components.x.value + ((uint32_t)work.rotated.x << 16);
    entity->position.components.y.value =
        (uint32_t)player->position.components.y.value + ((uint32_t)work.rotated.y << 16);
    entity->position.components.z.value =
        (uint32_t)player->position.components.z.value + ((uint32_t)work.rotated.z << 16);
    return player->rotation.pitch;
}

/* A point past the draw distance counts as off screen. */
/* 0x80045044 */
int IsOffScreenAndFar(const EntityPosition *position, uint32_t distance)
{
    int distance3D;
    struct {
        SVECTOR screen;
        uint32_t depth;
    } work;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    work.screen.x = position->x.parts.units;
    work.screen.y = position->y.parts.units;
    work.screen.z = position->z.parts.units;
    gte_ldv0(&work.screen);
    gte_rtps();
    gte_stsxy(&work.screen);
    if ((uint16_t)work.screen.x < 320) {
        if ((uint16_t)work.screen.y < 240) {
            gte_stszotz(&work.depth);
            if (work.depth < g_drawDistance) {
                return 0;
            }
        }
    }
    distance3D = GetDistance3D(position, &g_player.position.coordinates);
    if ((uint32_t)distance3D < distance) {
        return 0;
    }
    return -1;
}

extern Actor g_actors[32];

/* 0x80045464 */
uint32_t EncodeEntityIdForLink(uint32_t index)
{
    uint32_t pool;
    pool = index & 0xe0;
    switch (pool) {
        case 32:
            return (index - ACTOR_FIRST_INDEX) * 256;
        case 96:
        case 128:
            return (index - MODEL_FIRST_INDEX) * 0x100 | 0x4000;
        default:
            return 0xffffffff;
    }
}

/* 0x800454B8 */
uint8_t *GetEntityFromLink(uint32_t link)
{
    if ((link & 0x4000) == 0) {
        return (uint8_t *)(g_actors + ((link & 0x3f00) >> 8));
    }
    return (uint8_t *)&g_models[(link & 0x3f00) >> 8];
}

/* 0x80045B38 */
void ReduceMagnitudeByStep(short *valueX, short *valueZ, int stepX, int stepZ)
{
    int value;

    value = *valueX;
    if ((uint32_t)value + (uint32_t)stepX >= 2u * (uint32_t)stepX) {
        value = value < 0 ? (int32_t)((uint32_t)value + (uint32_t)stepX) : (int32_t)((uint32_t)value - (uint32_t)stepX);
    }
    *valueX = value;
    value = *valueZ;
    if ((uint32_t)value + (uint32_t)stepZ >= 2u * (uint32_t)stepZ) {
        value = value < 0 ? (int32_t)((uint32_t)value + (uint32_t)stepZ) : (int32_t)((uint32_t)value - (uint32_t)stepZ);
    }
    *valueZ = value;
}

/* 0x80045260 */
uint32_t IsInCellArea(const EntityPosition *position, const CellArea *area)
{
    int x, z;
    x = (position->x.parts.units >> 9) - (int)area->x;
    z = (position->z.parts.units >> 9) - (int)area->z;
    if ((uint32_t)(x) < (uint32_t)(int)area->width && (uint32_t)(z) < (uint32_t)(int)area->depth)
        return 1;
    return 0;
}

/* 0x800452BC */
short IsInFacingBox(short *from, short *point, uint16_t *rotation, uint32_t depth, uint32_t halfWidth)
{
    SVECTOR toPoint;
    SVECTOR boxPoint;
    MATRIX matrix;
    VECTOR scale;
    uint16_t width = halfWidth;

    toPoint.x = point[0] - from[0];
    toPoint.y = point[1] - from[1];
    toPoint.z = point[2] - from[2];
    scale.z = 4096;
    scale.y = 4096;
    scale.x = 4096;
    TransposeMatrix((MATRIX *)rotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    ApplyMatrixSV(&matrix, &toPoint, &boxPoint);
    if ((boxPoint.x < 0 ? -boxPoint.x : boxPoint.x) < (int)(width & 0xffff) &&
        (boxPoint.y < 0 ? -boxPoint.y : boxPoint.y) < (int)(width & 0xffff) &&
        (uint32_t)-boxPoint.z < (depth & 0xffff) + (width & 0xffff))
        return 1;
    return 0;
}

/* 0x80044E14 */
SmallEntity *StartSightCheck(Actor *entity, uint32_t height, const PartPosition *from, uint32_t range,
                             uint32_t targetAndPart, uint8_t *result, uint32_t maxSteps)
{
    SmallEntity *check;
    SmallEffectData *data;
    check = CreateSmallEntity();
    if (check != 0) {
        check->flags = 1;
        check->type = 7;
        check->variant = 0;
        check->spawnFlags = check->spawnFlags | entity->spawnFlags & 7;
        ((SightCheckData *)check)->position.from = *from;
        check->extra.height = (int16_t)height;
        check->spawn.values.spawnValue = (int16_t)range;
        check->spawn.settings.spawnSetting3 = (uint8_t)maxSteps;
        check->spawn.settings.spawnSetting4 = entity->index;
        data = &((SightCheckData *)check)->work.data;
        ((SightCheckData *)check)->state.result = result;
        data->extra.sight.targetZData.attachment.entity = (uint8_t)targetAndPart;
        data->extra.sight.targetZData.attachment.part = (uint8_t)(targetAndPart >> 16);
        data->extra.sight.targetZData.attachment.speed = (int16_t)((range & 0xffff0000u) >> 12);
        *result = SIGHT_CHECK_STARTED;
    }
    return check;
}

/* 0x800453F0 */
int MarkEntityCell(int index, uint32_t cell)
{
    unsigned int i;
    uint32_t bits;
    uint32_t mask;
    uint32_t *slot;
    uint32_t key;
    mask = 0x80000000;
    bits = g_usedEntityCellMarks;
    slot = g_entityCellMarks;
    i = 31;
    key = (~cell & 0xff) << 16;
    do {
        if ((int)bits < 0) {
            bits <<= 1;
            mask >>= 1;
            slot++;
        } else {
            *slot = (uint32_t)index << 24 | key;
            g_usedEntityCellMarks |= mask;
            return -1;
        }
    } while (i-- > 0);
    return 0;
}

/* 0x80045800 */
uint32_t FindEntityInNearbyCells(EntityBody *entity, void *out, int level)
{
    int half;
    uint32_t x;
    uint32_t z;
    uint32_t c0;
    uint32_t c1;
    uint32_t c2;
    uint32_t c3;
    uint32_t mask;
    uint32_t *ep;
    uint32_t m;
    uint32_t t;
    half = (int)(0x100U << level) >> 1;
    level = ~level & 0xff;
    ep = g_entityCellMarks;
    x = (entity->position.coordinates.x.parts.units - half) & 0xff00;
    z = ((uint32_t)(entity->position.coordinates.z.parts.units - half) >> 8) & 0xff;
    c0 = x | z;
    c1 = (x + 0x100) | z;
    c2 = x | (z + 1);
    c3 = (x + 0x100) | (z + 1);
    x = entity->index << 24;
    mask = level << 8 | level;
    for (half = g_usedEntityCellMarks; half != 0; half <<= 1, ep++) {
        if (half < 0) {
            z = *ep;
            m = z & 0xff0000;
            m = (m >> 8 | m >> 16) & mask;
            if (x != (z & 0xff000000)) {
                t = z & m;
                if ((c0 & m) == t) {
                    return StoreEntityLink(out, z);
                }
                if ((c1 & m) == t) {
                    return StoreEntityLink(out, z);
                }
                if ((c2 & m) == t) {
                    return StoreEntityLink(out, z);
                }
                if ((c3 & m) == t) {
                    return StoreEntityLink(out, z);
                }
            }
        }
    }
    return 0;
}

/* 0x80045904 */
int ChooseRelativeMoveDirection(Actor *mover, uint16_t *link)
{
    int direction;
    EntityBody *entity;
    int delta;
    int dx;
    int dz;
    int targetSpeedSquared;
    int speedSquared;
    int faster;

    direction = *link;
    speedSquared = mover->velocity.x * mover->velocity.x + mover->velocity.z * mover->velocity.z;
    entity = (EntityBody *)GetEntityFromLink(direction & 0xffffffc1);
    dx = (entity->position.components.x.parts.units - entity->previousPosition.x.parts.units) * 16;
    dz = (entity->position.components.z.parts.units - entity->previousPosition.z.parts.units) * 16;
    targetSpeedSquared = dx * dx + dz * dz;
    delta = ShortestAngleDelta12(mover->rotation.heading, entity->rotation.heading);
    if (delta + 512U < 1024) {
        direction = 2;
        faster = speedSquared > targetSpeedSquared;
        if (faster) {
            direction = RELATIVE_MOVE_SLOW_DOWN;
        }
    } else if (delta + 1536U > 3072) {
        direction = RELATIVE_MOVE_FLANK;
    } else {
        faster = speedSquared > targetSpeedSquared;
        direction = RELATIVE_MOVE_SLOW_DOWN;
        if (faster) {
            direction = RELATIVE_MOVE_SPEED_UP;
        }
    }
    if (targetSpeedSquared == 0) {
        direction = RELATIVE_MOVE_FLANK;
    }
    if (mover->index > entity->index) {
        direction ^= 0x1e;
        direction |= 0x20;
    }
    *link |= direction;
    return direction;
}
