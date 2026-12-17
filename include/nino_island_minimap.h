#ifndef MML2_NINO_ISLAND_MINIMAP_H
#define MML2_NINO_ISLAND_MINIMAP_H

#include "libgpu.h"
#include "main_draw_commands.h"
#include "menu_backdrop.h"
#include "minimap_runtime_state.h"
#include "nino_island_map_sprite_data.h"
#include "world_map_marker_data.h"

typedef union NinoIslandMinimapData {
    Minimap record;
    struct {
        uint8_t flags;
        uint8_t _01;
        uint8_t room;
        uint8_t _03;
        uint8_t initialized;
        uint8_t _05[2];
        uint8_t show;
        uint16_t x;
    } map;
} NinoIslandMinimapData;

typedef struct NinoIslandMapRoom {
    int16_t originX, originY, offsetX, offsetY;
    int32_t fixedPosition;
} NinoIslandMapRoom;

extern uint16_t g_ninoIslandMinimapCluts[][2];
extern MapSpriteEntry *g_ninoIslandMapSprites[15];
extern MapSpriteEntry g_ninoIslandMinimapRoom2Sprites[3];
extern NinoIslandMapRoom g_ninoIslandMapRooms[15];
extern MapSpriteEntry g_ninoIslandMapSpritesA[17];
extern MapSpriteEntry g_ninoIslandMapSpritesB[9];
void SetNinoIslandMapTiles(void);
uint32_t *AddNinoIslandMapSprites(uint32_t *packet, MapSpriteEntry *sprites, uint32_t color);

#define g_ninoIslandMinimapState (*(NinoIslandMinimapData *)&g_minimapRuntimeState)

#endif
