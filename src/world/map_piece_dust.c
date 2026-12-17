#include "entity.h"
#include "game_functions.h"
#include "player.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "world_functions.h"

/* 0x800BF96C */
void SpawnMapPieceCrumbleDust(MapPiece *piece, MapPieceDef *definition)
{
    SmallEntity *smallEntity;
    uint16_t height;
    uint16_t z;
    struct {
        short position[4];
        int width;
        int height;
    } st;

    smallEntity = CreateSmallEntity();
    if (smallEntity != 0) {
        /* GetMapPiecePointPosition also writes the fourth halfword. */
        GetMapPiecePointPosition(piece, definition, st.position, &st.width, &st.height);
        smallEntity->type = 9;
        smallEntity->flags |= ENTITY_ACTIVE;
        smallEntity->variant = definition->breakEffect >> 4;
        smallEntity->position.x = (uint16_t)st.position[0];
        smallEntity->position.y = (uint16_t)st.position[1];
        height = st.height;
        z = st.position[2];
        smallEntity->spawn.values.spawnValue = height;
        smallEntity->spawn.values.spawnValue2 = st.width;
        CRUMBLE_DUST_DATA(smallEntity)->piece = piece;
        CRUMBLE_DUST_DATA(smallEntity)->definition = definition;
        smallEntity->position.z = z;
    }
}
