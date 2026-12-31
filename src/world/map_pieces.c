#include "angles.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "collision_cell_tests.h"
#include "entity.h"
#include "entity_allocators.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_cell_flags.h"
#include "map_cell_grid.h"
#include "map_piece.h"
#include "map_piece_data.h"
#include "map_piece_functions.h"
#include "map_piece_views.h"
#include "map_render_state.h"
#include "map_streams.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "runtime_stage_records.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "world_functions.h"

/* 0x800BFD8C */
void SpawnMapPieceExplosionCluster(MapPiece *piece, MapPieceDef *definition)
{
    Model *model;
    uint32_t width;
    uint32_t height;
    /* The fourth halfword is written by GetMapPiecePointPosition. */
    uint16_t position[4];

    model = CreateCommonModel();
    if (model != 0) {
        GetMapPiecePointPosition(piece, definition, (short *)position, (int *)&width, (int *)&height);
        model->flags = ENTITY_ACTIVE;
        model->type = 8;
        model->variant = 0;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = position[0];
        model->position.components.y.parts.units = position[1];
        model->position.components.z.parts.units = position[2];
        model->spawn.values.spawnValue = (short)((int)(width + height) >> 1);
        model->spawn.values.spawnValue2 = ((piece->state & 3) + 1) * 8;
    }
}

/* 0x800BF840 */
void SpawnMapPieceBrokenMapPiece(MapPiece *piece, MapPieceDef *definition)
{
    Model *model;
    int spawnValue;
    uint16_t z;
    struct {
        uint16_t v[4];
        uint32_t a;
        uint32_t b;
    } st;

    model = CreateCommonModel();
    if (model != 0) {
        GetMapPiecePointPosition(piece, definition, (short *)st.v, (int *)&st.a, (int *)&st.b);
        model->type = 0xc;
        model->flags |= ENTITY_ACTIVE;
        model->variant = definition->breakEffect & 0xf;
        model->spawnFlags |= SPAWN_LATE_UPDATE;
        model->position.components.x.parts.units = st.v[0];
        model->position.components.y.parts.units = st.v[1];
        model->position.components.z.parts.units = st.v[2];
        model->spawn.pieceDefinition = definition;
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 8;
            model->variant = 0;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = st.v[0];
            model->position.components.y.parts.units = st.v[1];
            spawnValue = ((int)st.a + (int)st.b * 2) >> 1;
            z = st.v[2];
            model->spawn.values.spawnValue = spawnValue + 0x20;
            model->position.components.z.parts.units = z;
            model->spawn.values.spawnValue2 = ((piece->state & 3) + 1) * 4;
        }
    }
}

/* 0x800BFA24 */
void SpawnMapPieceDebris(MapPiece *piece, MapPieceDef *point)
{
    Model *debris;
    int count;
    int countFromSize;
    int width;
    int height;
    /* The position helper also clears the fourth halfword. */
    short center[4];
    GetMapPiecePointPosition(piece, point, center, &width, &height);
    countFromSize = ((width + height) >> 7) + 1;
    count = countFromSize + (piece->state & 3);
    width++;
    height = (height >> 1) + 1;
    do {
        debris = CreateCommonModel();
        if (debris == 0) {
            return;
        }
        debris->flags = 1;
        debris->type = 9;
        debris->variant = count & 3;
        debris->spawnFlags |= 2;
        debris->rotation.pitch = -(NEXT_RANDOM2() & 0x3ff);
        debris->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
        debris->position.components.y.parts.units = center[1] + ((short)NEXT_RANDOM2() % (height * 2) - height);
        debris->position.components.x.value =
            -rcossin_tbl[(debris->rotation.heading & ANGLE_MASK) * 2] * (width - (NEXT_RANDOM2() & 0x1f)) * 16;
        debris->position.components.z.value =
            -*(rcossin_tbl + (debris->rotation.heading & ANGLE_MASK) * 2 + 1) * (width - (NEXT_RANDOM2() & 0x1f)) * 16;
        debris->position.components.x.parts.units += center[0];
        debris->position.components.z.parts.units += center[2];
        debris->moveHeading = 1280 - (NEXT_RANDOM2() & 0xff);
    } while (--count > 0);
    debris = CreateCommonModel();
    if (debris != 0) {
        debris->flags = 1;
        debris->type = 8;
        debris->variant = 0;
        debris->spawnFlags |= 2;
        debris->position.components.x.parts.units = center[0];
        debris->position.components.y.parts.units = center[1];
        debris->position.components.z.parts.units = center[2];
        debris->spawn.values.spawnValue = ((width + height * 2) >> 1) + 32;
        debris->spawn.values.spawnValue2 = ((piece->state & 3) + 1) * 4;
    }
    debris = CreateCommonModel();
    if (debris != 0) {
        debris->flags |= ENTITY_ACTIVE;
        debris->type = 0xc;
        debris->variant = point->breakEffect & 0xf;
        debris->spawnFlags |= SPAWN_LATE_UPDATE;
        debris->position.components.x.parts.units = center[0];
        debris->position.components.y.parts.units = center[1];
        debris->position.components.z.parts.units = center[2];
        debris->spawn.pieceDefinition = point;
    }
}

/* 0x800BF5C8 */
void ApplyDamageWithThreeBreakpoints(MapPiece *piece, MapPieceDef *definition, uint32_t *pendingHit)
{
    uint8_t damageLevel;
    short third;
    third = definition->life / 3;
    piece->life -= (short)(*pendingHit >> 16);
    *pendingHit &= 0xffff;
    if (piece->life < 0 && (piece->state & 3) < 3) {
        damageLevel = piece->state | 3;
        piece->state = damageLevel;
        g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
    } else {
        if (piece->life < third && (piece->state & 3) < 2) {
            damageLevel = piece->state & 0xfc | 2;
            piece->state = damageLevel;
            g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
        } else {
            if (piece->life >= third * 2 || (piece->state & 3) >= 1) {
                return;
            }
            damageLevel = piece->state & 0xfc | 1;
            piece->state = damageLevel;
            g_mapPieceBreakEffects[MAP_PIECE_DEF_DATA(definition)->breaking.breakEffect & 0xf](piece, definition);
        }
    }
}

extern uint16_t g_mapPieceHitCount;
extern uint32_t g_mapPieceHitQueue[64];
extern uint16_t g_mapPieceDamage[64];
extern uint16_t g_mapPieceGroupDamage[64];

typedef union MapPiecePendingHit {
    uint32_t packed;
    struct {
        uint16_t pieceIndex;
        uint16_t amount;
    } parts;
} MapPiecePendingHit;

/* 0x800BF164 */
void ClearMapPieceHits(void)
{
    MapPiecePendingHit *damage;
    uint32_t piecesLeft;
    uint32_t i;
    if ((g_mapFlags & MAP_HAS_PIECES) != 0) {
        piecesLeft = g_mapPieces->totalPieceCount;
        damage = (MapPiecePendingHit *)&g_mapPieces->pieces[piecesLeft];
        for (i = 0; i < piecesLeft; i++) {
            damage->packed = damage->parts.pieceIndex;
            damage++;
        }
        g_mapPieceHitCount = 0;
        ZeroWordRange(g_mapPieceHitQueue, g_mapPieceHitQueue + 63);
        ZeroWordRange(g_mapPieceDamage, (uint32_t *)(g_mapPieceDamage + 62));
        ZeroWordRange(g_mapPieceGroupDamage, (uint32_t *)(g_mapPieceGroupDamage + 62));
    }
}

/* 0x800BFF20 */
uint32_t GetMapPieceLife(uint32_t attr)
{
    MapPiece *mapPiece;
    if ((g_mapFlags & MAP_HAS_PIECES) == 0 || (attr & MAP_ATTR_PIECE) == 0 || (attr & MAP_ATTR_NOT_PIECE) != 0) {
        return 0;
    }
    mapPiece = &g_mapPieces->pieces[attr & MAP_ATTR_PIECE_MASK];
    {
        int idx = mapPiece->def;
        uint32_t lo = (uint16_t)mapPiece->life;
        return (uint32_t)(uint16_t)MAP_PIECE_DEF(idx)->life << 16 | lo;
    }
}

/* 0x800BFE58 */
void QueueMapPieceHit(uint32_t attr, int hit)
{
    uint32_t pieceIndex;
    MapPiece *piece;
    unsigned short breakEffect;
    if ((g_mapFlags & MAP_HAS_PIECES) != 0 && g_mapPieceHitCount != 63 && (attr & MAP_ATTR_PIECE) != 0 &&
        (attr & MAP_ATTR_NOT_PIECE) == 0 && ((attr & 0x10000) != 0 || hit < 0)) {
        pieceIndex = attr & MAP_ATTR_PIECE_MASK;
        piece = &g_mapPieces->pieces[pieceIndex];
        breakEffect = MAP_PIECE_DEF_DATA(MAP_PIECE_DEF(piece->def))->breaking.breakEffect;
        if ((int)(((uint32_t)hit >> 16) & 3) >= ((breakEffect & 0x300) >> 8)) {
            g_mapPieceHitQueue[g_mapPieceHitCount] = (uint32_t)hit << 16 | pieceIndex;
            g_mapPieceHitCount++;
        }
    }
}

/* 0x800C0044 */
void SetMapPieceState(uint32_t attr, uint32_t state)
{
    MapPiece *piece;
    MapPieceDef *definition;
    uint32_t stateCount;
    uint32_t newState;
    if ((attr & MAP_ATTR_PIECE) != 0 && (attr & MAP_ATTR_NOT_PIECE) == 0) {
        piece = &g_mapPieces->pieces[attr & MAP_ATTR_PIECE_MASK];
        definition = MAP_PIECE_DEF(piece->def);
        stateCount = definition->attributes.parts.flags & 3;
        if (stateCount != 0) {
            newState = state & 3;
            if (newState > stateCount) {
                newState = stateCount;
            }
            piece->state = (piece->state & 0xfc) | newState;
            /* The state still changes when health is depleted. */
            do {
                if (piece->life <= 0) {
                    break;
                }
                switch (stateCount) {
                    case 1:
                        if (newState != 0) {
                            goto destroyed;
                        }
                        piece->life = definition->life;
                        return;
                    case 2:
                        if (newState == 0) {
                            goto restored;
                        }
                        if (newState != 1) {
                            goto destroyed;
                        }
                        piece->life = definition->life >> 1;
                        return;
                    case 3:
                        if (newState == 1) {
                            goto oneThird;
                        }
                        if (newState == 0) {
                            goto restored;
                        }
                        if (newState == 2) {
                            goto twoThirds;
                        }
                        goto destroyed;
                }
            } while (0);
        }
    }
    return;
oneThird:
    piece->life = definition->life / 3;
    return;
twoThirds:
    /* The doubled result is stored as a halfword. */
    piece->life = (uint16_t)(definition->life / 3) << 1;
    return;
restored:
    piece->life = definition->life;
    return;
destroyed:
    piece->life = -1;
}

/* 0x800BF200 */
void ApplyMapPieceHits(void)
{
    MapPiecePendingHit *damage;
    MapPiece *piece;
    MapPieceDef *definition;
    uint32_t count;
    uint32_t i;
    uint32_t pieceDamage;
    uint32_t amount;
    uint16_t pieceIndex;
    uint16_t total;

    damage = (MapPiecePendingHit *)&g_mapPieces->pieces[g_mapPieces->totalPieceCount];
    if ((g_mapFlags & MAP_HAS_PIECES) != 0) {
        count = g_mapPieceHitCount;
        for (i = 0; i < count; i++) {
            amount = (g_mapPieceHitQueue[i] & 0xffff0000) >> 16;
            pieceIndex = g_mapPieceHitQueue[i];
            if ((damage[pieceIndex].packed & 0x800) != 0) {
                g_mapPieceGroupDamage[damage[pieceIndex].packed & 0x7ff] += amount;
            } else {
                *MapPieceDamageAt(pieceIndex) += amount;
            }
        }
        count = g_mapPieces->breakablePieceCount;
        for (i = 0; i < count; i++) {
            pieceDamage = damage[i].packed;
            if ((pieceDamage & 0x800) != 0) {
                total = g_mapPieceGroupDamage[pieceDamage & 0x7ff] + ((pieceDamage & 0xffff0000) >> 16);
            } else {
                total = ((pieceDamage & 0xffff0000) >> 16) + g_mapPieceDamage[i];
            }
            if (total > 0) {
                piece = &g_mapPieces->pieces[i];
                definition = MAP_PIECE_DEF(piece->def);
                if (definition->life > 0 && (definition->attributes.parts.flags & 3) != 0 && piece->life >= 0) {
                    damage[i].packed = damage[i].parts.pieceIndex | (uint32_t)total << 16;
                    g_mapPieceDamageHandlers[(definition->attributes.parts.flags & 3) - 1](piece, definition,
                                                                                           &damage[i].packed);
                }
            }
        }
        g_mapPieceHitCount = 0;
        ZeroWordRange(g_mapPieceHitQueue, g_mapPieceHitQueue + 63);
        ZeroWordRange(g_mapPieceDamage, (uint32_t *)(g_mapPieceDamage + 62));
        ZeroWordRange(g_mapPieceGroupDamage, (uint32_t *)(g_mapPieceGroupDamage + 62));
    }
}

/* 0x80038EF0 */
void SetMapPieceFlagBit(unsigned int piece, int on)
{
    /* Some callers pass a full map-cell attribute word. */
    MapPiece *mapPiece;
    mapPiece = &g_mapPieces->pieces[piece & MAP_ATTR_PIECE_MASK];
    if (on == 0) {
        mapPiece->state &= 0xfb;
        return;
    }
    mapPiece->state |= 4;
}

/* 0x80038E70 */
void SetMapPieceFlag(uint16_t piece, int on)
{
    MapPiece *mapPiece;
    mapPiece = &g_mapPieces->pieces[piece & MAP_ATTR_PIECE_MASK];
    if ((MAP_PIECE_DEF(mapPiece->def)->attributes.parts.flags & 1) != 0) {
        if (on == 0) {
            mapPiece->state &= 0xfe;
            return;
        }
        mapPiece->state |= 1;
    }
}

/* 0x8003901C */
void SetMapCellAttributes(int cellX, int cellZ, uint32_t texture, uint32_t upperBits)
{
    MapCell *cell;
    uint32_t attribute;
    int cellIndex;
    cellIndex = (uint32_t)g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    cell = &g_mapCells[cellIndex];
    attribute = cell->attribute;
    if ((attribute & 0x8000) != 0 && (attribute & 0x4000) != 0) {
        if ((int)texture >= 0) {
            cell->attribute = (attribute & ~0x1fu) | (texture & 0x1f);
        }
        if ((int)upperBits >= 0) {
            cell->attribute = (cell->attribute & ~0xc0u) | ((upperBits << 6) & 0xc0);
        }
    }
}

/* 0x80038F34 */
uint32_t SetMapCellPieceFlagBit(int cellX, int cellZ)
{
    uint32_t attribute;
    MapPiece *mapPiece;
    uint32_t cellIndex;
    uint32_t state;
    cellIndex = g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    attribute = g_mapCells[cellIndex].attribute;
    mapPiece = &g_mapPieces->pieces[attribute & MAP_ATTR_PIECE_MASK];
    state = mapPiece->state | 4;
    mapPiece->state = state;
    return state;
}

/* 0x80038FA8 */
uint32_t ClearMapCellPieceFlagBit(int cellX, int cellZ)
{
    uint32_t attribute;
    MapPiece *mapPiece;
    uint32_t cellIndex;
    uint32_t state;
    cellIndex = g_mapCellCountX * ((uint32_t)cellZ - g_mapCellMinZ) + ((uint32_t)cellX - g_mapCellMinX);
    attribute = g_mapCells[cellIndex].attribute;
    mapPiece = &g_mapPieces->pieces[attribute & MAP_ATTR_PIECE_MASK];
    state = mapPiece->state & 0xfb;
    mapPiece->state = state;
    return state;
}

/* 0x80038D1C */
int *GetMapPieceWorldPosition(uint16_t id, int *count, short *pos)
{
    MapPiece *piece;
    uint32_t *entry;
    int y;

    piece = &g_mapPieces->pieces[id & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    y = -((MapCellData *)g_mapCells)[g_mapCellCountX * (piece->cellZ - g_mapCellMinZ) + (piece->cellX - g_mapCellMinX)]
                .cornerHeights.heights[2] *
            16 +
        1024;
    pos[1] = y - ((piece->drawTile & 0x7f00) >> 4);
    pos[0] = (piece->cellX << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00);
    pos[2] = (piece->cellZ << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00);
    entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
    *count = entry[1] >> 16 & 0xff;
    return (int *)(g_mapPieceDefs + (entry[0] >> 16));
}

/* 0x80038BC8 */
int *GetMapCellSurfacePoint(int x, int z, int *count, ShortVector *pos)
{
    MapCellData *cell;
    MapPiece *piece;
    uint32_t *entry;
    int y;

    cell = &((MapCellData *)g_mapCells)[g_mapCellCountX * (z - g_mapCellMinZ) + (x - g_mapCellMinX)];
    piece = &g_mapPieces->pieces[cell->cell.attribute & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    y = -cell->cornerHeights.heights[2] * 16 + 1024;
    pos->y = y - ((piece->drawTile & 0x7f00) >> 4);
    pos->x = ((short)x << 9) + ((entry[1] & 0x10000000) ? -0x7e00 : -0x7f00);
    pos->z = ((short)z << 9) + ((entry[1] & 0x20000000) ? -0x7e00 : -0x7f00);
    entry = g_mapPieceDefs + (entry[2] & 0xffff) + (piece->state & 3) * 3;
    *count = entry[1] >> 16 & 0xff;
    return (int *)&g_mapPieceDefs[entry[0] >> 16];
}

/* 0x800BFF94 */
uint32_t GetMapPieceDefinitionWord(uint32_t cell)
{
    MapPiece *piece;
    uint32_t *entry;
    uint32_t value;
    if ((g_mapFlags & MAP_HAS_PIECES) == 0 || (cell & (MAP_ATTR_PIECE | MAP_ATTR_NOT_PIECE)) != MAP_ATTR_PIECE) {
        return 0;
    }
    piece = &g_mapPieces->pieces[cell & MAP_ATTR_PIECE_MASK];
    entry = &g_mapPieceDefs[piece->def * 3 + 1];
    value = *entry;
    /* The return value places health in the upper half. */
    value = (value << 16) | (value >> 16);
    return value;
}

/* 0x800C000C */
int GetMapCellPieceFlags(uint32_t cell)
{
    MapPiece *piece;
    if ((cell & MAP_ATTR_PIECE) && !(cell & MAP_ATTR_NOT_PIECE)) {
        piece = &g_mapPieces->pieces[cell & MAP_ATTR_PIECE_MASK];
        return piece->state & 3;
    }
    return -1;
}
