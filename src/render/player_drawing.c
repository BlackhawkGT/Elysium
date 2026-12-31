#include "camera_orbit.h"
#include "colors.h"
#include "game_globals.h"
#include "main_disc_buffers.h"
#include "main_draw_commands.h"
#include "main_game_loop.h"
#include "map_render_state.h"
#include "mesh.h"
#include "model_animation.h"
#include "model_drawing_work.h"
#include "packet_tags.h"
#include "player_drawing.h"
#include "player_struct.h"
#include "pose.h"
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
