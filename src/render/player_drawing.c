#include "camera_orbit.h"
#include "colors.h"
#include "game_globals.h"
#include "main_disc_buffers.h"
#include "main_draw_commands.h"
#include "main_game_loop.h"
#include "map_cell_drawing.h"
#include "map_render_state.h"
#include "mesh.h"
#include "model_animation.h"
#include "model_drawing_work.h"
#include "packet_tags.h"
#include "player_drawing.h"
#include "player_struct.h"
#include "pose.h"
#include "sine_cosine_table.h"
#include <INLINE_C.H>

#define MODEL_BUFFER_ANIMATIONS 0x80000000u
#define MODEL_BUFFER_MESHES 0x40000000u

/* 0x8002303C */
void SelectActorRenderBuffer(void)
{
    Player *player = &g_player;
    if (g_modelBufferIndex == 0) {
        g_modelData = (uint8_t *)MAIN_DISC_MODEL_BUFFER_0;
    } else {
        g_modelData = (uint8_t *)MAIN_DISC_MODEL_BUFFER_1;
    }
    for (;;) {
        if ((*(uint32_t *)g_modelData & MODEL_BUFFER_ANIMATIONS) != 0) {
            player->stageAnimations = g_modelData;
            g_modelData = (uint8_t *)((uint32_t *)g_modelData + ((*(uint32_t *)g_modelData & 0x3fffffff) >> 2));
        } else if ((*(uint32_t *)g_modelData & MODEL_BUFFER_MESHES) != 0) {
            player->stageMeshes = (uint8_t *)((uint32_t *)g_modelData + 1);
            g_modelData = (uint8_t *)((uint32_t *)g_modelData + ((*(uint32_t *)g_modelData & 0x3fffffff) >> 2));
        } else {
            break;
        }
    }
    player->appliedTint = 0xffffffff;
    player->otherHandMesh = 0;
    player->handMesh = 0;
}

/* The fog level goes in the upper halfword of the draw flags. */
/* 0x800230EC */
void DrawPlayer(void)
{
    Player *player = &g_player;
    int inView;
    if ((g_screenWipeActive == 0) && (((signed char)player->flags & player->engineFlags & ENGINE_DRAW) != 0)) {
        inView = SetupPlayerRenderTransform(player);
        if (inView != 0) {
            g_modelWork.drawFlags.value = g_mapFogLevels[g_modelDepthStart + 0x100U >> 7];
            if (g_modelWork.drawFlags.value != 0) {
                g_modelWork.drawFlags.value--;
            }
            g_modelWork.drawFlags.value = (uint32_t)((int32_t)g_modelWork.drawFlags.value >> 1) << 16;
            if ((g_modelWork.drawFlags.value & MODEL_DRAW_FOG_LEVEL) == 0) {
                g_modelWork.drawFlags.value |= 1;
            }
            g_modelDefaultColor = COLOR_NEUTRAL;
            DrawPlayerModel(player);
            HookModelPackets(player, (g_modelDrawFlags >> 16) & 7); /* frame interpolation */
        }
    }
}

/* 0x800231C4 */
unsigned int SetupPlayerRenderTransform(Player *player)
{
    int i;
    int first;
    int end;
    int last;
    uint32_t *packet;
    int z;
    packet = g_playerOrderingTables[g_drawBufferIndex];
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&player->partPositions);
    gte_rtps();
    gte_stszotz(&z);
    if (z > g_drawDistance) {
        return 0;
    }
    z -= 256;
    g_modelDepthStart = z;
    first = z + 1;
    end = z + 511;
    last = end + 1;
    if (first >= 0) {
        addPrims(&SceneOrderingTable(g_drawBufferIndex)[first], packet + first - z - 1, packet); /* farther view */
    }
    for (i = first; i < end; i++) {
        if (i >= 0) {
            addPrims(&SceneOrderingTable(g_drawBufferIndex)[i], &packet[i - z], &packet[i - z]); /* farther view */
        }
    }
    if (last >= 0) {
        addPrims(&SceneOrderingTable(g_drawBufferIndex)[last], packet + 511, packet + end - z); /* farther view */
    }
    return 1;
}

/* 0x8002A488 */
void DrawMapCellRows(uint32_t minX, uint32_t maxX, uint32_t minZ, uint32_t maxZ)
{
    int inNearRange;
    int cameraCell;
    int16_t spot[4];
    int row;
    int col;
    int col0;
    int col1;
    int distance;
    int startSlope;
    int endSlope;
    if (((g_cameraState.rotation.angles.yaw - ANGLE_45) & 0x800) != 0) {
        startSlope = viewEdgeSlope1;
        endSlope = viewEdgeSlope2;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 65;
    } else {
        startSlope = viewEdgeSlope2;
        endSlope = viewEdgeSlope1;
        distance = (g_cameraPosition.x + 256) / 512 - minX + 62;
    }
    cameraCell = (g_cameraPosition.z + 256) / 512;
    spot[1] = ((((SinCosPair *)rcossin_tbl)[-g_cameraState.rotation.angles.pitch & ANGLE_MASK].s *
                (g_mapVisibilityHeightScale + 1)) >>
               4) +
              g_cameraPosition.y;
    spot[3] = 400;
    for (row = minX; (uint32_t)row <= maxX; row++, distance--) {
        col0 = ViewEdgeBound(distance, startSlope, cameraCell + 61); /* widescreen */
        col1 = ViewEdgeBound(distance, endSlope, cameraCell + 66); /* widescreen */
        if (col0 < minZ || col0 > maxZ) {
            col0 = minZ;
        }
        if (col1 < minZ || col1 > maxZ) {
            col1 = maxZ;
        }
        if (row >= nearMinX && row <= nearMaxX) {
            inNearRange = 1;
        } else {
            inNearRange = 0;
        }
        spot[0] = (row << 9) - 0x7f00;
        for (col = col0; col <= col1; col++) {
            if (!inNearRange || col < nearMinZ || col > nearMaxZ) {
                spot[2] = (col << 9) - 0x7f00;
                g_currentMapCell = &g_mapCells[g_mapCellCountX * (col - g_mapCellMinZ) + (row - g_mapCellMinX)];
                if (*(int16_t *)g_currentMapCell < 0) {
                    DrawMapCellTiles(row, col, *(int16_t *)g_currentMapCell, spot);
                }
            }
        }
    }
}
