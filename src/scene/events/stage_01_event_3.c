#include "ps1_libgpu.h"
#include "world_map_positions.h"
#include "entity.h"
#include "game_macros.h"
#include "world_map_marker_data.h"
#include "game_globals.h"
#include "libgpu.h"
#include "render_functions.h"
#include "minimap_tiles.h"
#include "packet_tags.h"
#include "world_map_setup.h"
#include "world_map_views.h"

/* 0x800E8254 */
void Stage01_PushCursorOffLinkedIcon(EventScene *scene)
{
    int distance;
    int dx;
    int dy;
    EntityBody *cursor;
    WorldMapPosition *cursorPos = &WORLD_MAP_POSITIONS(scene)->cursor;
    WorldMapPosition *linkedPos = &WORLD_MAP_POSITIONS(scene)->linked;
    /* Pushes the cursor out of the box around the linked icon. */
    distance = cursorPos->x - linkedPos->x;
    if (distance >= 0) {
        dx = 43 - distance;
    } else {
        dx = 43 - (linkedPos->x - cursorPos->x);
    }
    distance = cursorPos->z - linkedPos->z;
    if (distance >= 0) {
        dy = 19 - distance;
    } else {
        dy = 19 - (linkedPos->z - cursorPos->z);
    }
    if (dx < 0 || dy < 0) {
        return;
    }
    if (dx < dy) {
        if (cursorPos->previousX < linkedPos->x) {
            cursorPos->x -= dx;
        } else {
            cursorPos->x += dx;
        }
        cursorPos->previousX = cursorPos->x;
    } else {
        if (cursorPos->previousZ < linkedPos->z) {
            cursorPos->z -= dy;
        } else {
            cursorPos->z += dy;
        }
        cursorPos->previousZ = cursorPos->z;
    }
    cursor = WORLD_MAP(scene)->cursor;
    cursor->position.components.x.parts.units = cursorPos->x;
    cursor->position.components.z.parts.units = cursorPos->z;
}

/* 0x800E8D50 */
void Stage01_DrawBackgroundTiles(EventScene *scene)
{
    uint32_t *orderingTable;
    uint32_t *packet;
    int i;
    int j;
    WorldMapSetupData *setup = WORLD_MAP_SETUP(scene);
    orderingTable = g_orderingTable + SceneDepths() - 1; /* farther view */
    BeginFIWorldMap(&setup->cursor.initialX, setup->cursor.initialX, setup->cursor.initialZ); /* frame interpolation */
    packet = g_nextPacket;
    for (i = 0; i < 4; i++) {
        SetDrawMode((DR_MODE *)packet, 1, 1, (i * 2 + 0x15) | 0x80, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        g_mapOriginX = (!(i & 1) ? -96 : 160) - setup->cursor.initialX;
        g_mapOriginY = setup->cursor.initialZ - (i > 1 ? 0 : 256) + 120;
        g_mapSpriteTexture.components.clut = (i + 0x1f0) << 6;
        for (j = 0; j < 16; j++) {
            g_mapSpriteTexture.components.u = (j & 3) << 6;
            g_mapSpriteV = (j & 0xc) << 4;
            g_mapSpriteX = g_mapOriginX + g_mapSpriteTexture.components.u;
            g_mapSpriteY = g_mapOriginY + g_mapSpriteV;
            GPU_PACKET_FIELD(packet, TileSpritePacket, color) = 0x64808080;
            GPU_PACKET_FIELD(packet, TileSpritePacket, wh) = 0x400040;
            GPU_PACKET_FIELD(packet, TileSpritePacket, uv) = g_mapSpriteTexture.word;
            GPU_PACKET_FIELD(packet, TileSpritePacket, xy) = g_mapSpritePositionWord;
            *packet = PACKET_TAG(packet + 5, 4);
            packet += 5;
        }
    }
    packet -= 5;
    *packet = PACKET_TAG(PACKET_AT(*orderingTable & 0xffffff), 4);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
    EndFIWorldMap(); /* frame interpolation */
}
