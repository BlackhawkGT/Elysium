#include "ps1_libgpu.h"
#include "game_globals.h"
#include "gpu_primitives.h"
#include "nino_island_minimap.h"
#include "packet_tags.h"
#include "player_struct.h"
#include "world_functions.h"
#include "render_functions.h"

extern MapSpriteEntry g_ninoIslandRoom0MapSprites[13];
extern MapSpriteEntry g_ninoIslandRoom1MapSprites[9];
extern MapSpriteEntry g_ninoIslandRoom3And4MapSprites[17];
extern MapSpriteEntry g_ninoIslandRoom5MapSprites[2];
extern MapSpriteEntry g_ninoIslandRoom6MapSprites[5];
extern MapSpriteEntry g_ninoIslandRoom7To14MapSprites[5];

/* 0x80105824 */
MapSpriteEntry g_ninoIslandMinimapRoom2Sprites[3] = {
    { -48, -80, 0x4080, 32 },
    { 16, -80, 0x40C0, 32 },
    { MAP_SPRITES_END },
};

/* 0x8010590C */
MapSpriteEntry *g_ninoIslandMapSprites[15] = {
    g_ninoIslandRoom0MapSprites,     g_ninoIslandRoom1MapSprites,     g_ninoIslandRoom2MapSprites,
    g_ninoIslandRoom3And4MapSprites, g_ninoIslandRoom3And4MapSprites, g_ninoIslandRoom5MapSprites,
    g_ninoIslandRoom6MapSprites,     g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
    g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
    g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites, g_ninoIslandRoom7To14MapSprites,
};

/* 0x801059FC */
uint16_t g_ninoIslandMinimapCluts[8][2] = {
    { 0x7FC0, 0 }, { 0x7FC1, 0 }, { 0x7FC2, 0 }, { 0x7FC3, 0 },
    { 0x7FC3, 0 }, { 0x7FC4, 0 }, { 0x7FC5, 0 }, { 0x7FC6, 0 },
};

/* 0x800FB4C4 */
void DrawMinimapNinoIsland(void)
{
    ScreenRect *screenRect;
    uint32_t *ot;
    ScreenRect rect;
    uint16_t pos[2];
    uint32_t *packet;
    MapSpriteEntry *sprites;
    int playerMapY;
    int playerMapX;
    NinoIslandMinimapData *map = &g_ninoIslandMinimapState;

    if (map->map.show != 0) {
        switch (map->map.initialized) {
            case 0:
                switch (g_gameplayState.location.bytes.stage) {
                    case 0x15:
                        map->map.room = 0;
                        break;
                    case 0x16:
                        map->map.room = 1;
                        break;
                    case 0x17:
                        if (g_gameplayState.location.bytes.area >= 1) {
                            return;
                        }
                        map->map.room = 2;
                        break;
                    case 0x18:
                        if (g_gameplayState.location.bytes.area >= 3) {
                            return;
                        }
                        map->map.room = g_gameplayState.location.bytes.area + 3;
                        break;
                    case 0x19:
                        if (g_gameplayState.location.bytes.area >= 2) {
                            return;
                        }
                        map->map.room = g_gameplayState.location.bytes.area + 6;
                        break;
                    default:
                        return;
                }
                map->map.initialized++;
                break;
        }
        g_mapSpriteTexture.components.clut = g_ninoIslandMinimapCluts[map->map.room][0];
        if (map->map.room == 2) {
            SetNinoIslandMapTiles();
        }
        ot = &g_currentDrawBuffer->orderingTable[2];
        packet = g_nextPacket;
        screenRect = &g_screenModeDrawAreas[g_screenMode][g_drawBufferIndex].rectangle;
        rect.x = map->map.x;
        rect.y = screenRect->y + 24;
        rect.w = rect.h = 72;
        SetDrawArea((DR_AREA *)packet, &rect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        SetDrawMode((DR_MODE *)packet, 1, 1, 0x1e, 0);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        ((MenuBackdropTile *)packet)->color = 0x62808080;
        ((MenuBackdropTile *)packet)->xy = map->map.x | 0x180000;
        ((MenuBackdropTile *)packet)->wh = GPU_WH(72, 72);
        *packet = PACKET_TAG(packet + 4, 3);
        packet += 4;
        playerMapX = g_player.position.components.x.parts.units >> 6;
        playerMapY = -(g_player.position.components.z.parts.units >> 6);
        g_mapOriginX = playerMapX;
        g_mapOriginY = playerMapY;
        if (g_mapOriginX > 92) {
            g_mapOriginX = 92;
        } else if (g_mapOriginX < -92) {
            g_mapOriginX = -92;
        }
        if (g_mapOriginY > 92) {
            g_mapOriginY = 92;
        } else if (g_mapOriginY < -92) {
            g_mapOriginY = -92;
        }
        MinimapScroll(6, 0, 0, -0x5c, 0x5c, -0x5c, 0x5c); /* frame interpolation */
        pos[0] = -g_mapOriginX + map->map.x + 36;
        pos[1] = -g_mapOriginY + 60 + screenRect->y;
        /* The GPU draw offset positions every sprite and marker. */
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        BeginMinimapPart(packet, 0); /* frame interpolation */
        sprites = g_ninoIslandMapSprites[map->map.room];
        g_mapOriginWord = 0;
        packet = AddNinoIslandMapSprites(packet, sprites, 0x66a0a0a0);
        if (map->map.room == 2) {
            packet = AddNinoIslandMapSprites(packet, g_ninoIslandMinimapRoom2Sprites, 0x66a0a0a0);
        }
        if (map->map.room == 2) {
            if (g_gameplayState.storyProgress >= 7) {
                packet = DrawMapIcon(packet, -19, 18, 0xa);
            } else {
                packet = DrawMapIcon(packet, -60, 40, 0xa);
            }
        }
        BeginMinimapPart(packet, 1); /* frame interpolation */
        packet = DrawMapPlayerArrow(packet, playerMapX, playerMapY);
        EndMinimapPart(packet); /* frame interpolation */
        SetDrawArea((DR_AREA *)packet, screenRect);
        *packet = PACKET_TAG(packet + 3, 2);
        packet += 3;
        pos[0] = screenRect->x;
        pos[1] = screenRect->y;
        SetDrawOffset((DR_OFFSET *)packet, pos);
        *packet = *ot | 0x2000000;
        *ot = PACKET_ADDRESS(g_nextPacket);
        packet += 3;
        g_nextPacket = packet;
    }
}
