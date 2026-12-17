#include "controller_button_layout.h"
#include "gpu_primitives.h"
#include "message_ids.h"
#include "texture_pages.h"
#include "colors.h"

/* 0x801E0AB8 */
void DrawControllerButtonLayout(SubScreenMenu *menu, int layout)
{
#if MML2_REGION_JP
    enum { LEFT_LABEL_X = 154 };
#else
    enum { LEFT_LABEL_X = 159 };
#endif
    uint32_t *packet = g_nextPacket;
    uint32_t *orderingTable = g_currentDrawBuffer->orderingTable + 4;
    uint32_t link;
    int x;
    int y;
    int i;
    WindowFramePiece *label;

    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet += 2;
    packet[0] = PACKET_TAG(packet + 4, 3);
    packet[1] = 0x62101010;
    packet[2] = GPU_XY(71, 55);
    packet[3] = GPU_WH(214, 94);
    packet += 4;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet[1] = GPU_DRAW_MODE(0x88, 0, 0);
    packet += 2;
    switch ((uint8_t)menu->controllerKind) {
        case 0:
            break;
        case 1:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = GPU_XY(105, 57);
            packet[3] = GPU_UV_CLUT(0, 0, 0x3fdc);
            packet[4] = GPU_WH(128, 90);
            packet += 5;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = GPU_XY(233, 76);
            packet[3] = GPU_UV_CLUT(0, 184, 0x3fdc);
            packet[4] = GPU_WH(16, 71);
            packet += 5;
            break;
        case 2:
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = GPU_XY(105, 57);
            packet[3] = GPU_UV_CLUT(0, 91, 0x3fdc);
            packet[4] = GPU_WH(128, 90);
            packet += 5;
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = GPU_XY(233, 76);
            packet[3] = GPU_UV_CLUT(16, 184, 0x3fdc);
            packet[4] = GPU_WH(16, 71);
            packet += 5;
            if (g_controller0.type == 4) {
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet[1] = 0x60505050;
                packet[2] = GPU_XY(172, 113);
                packet[3] = GPU_WH(6, 2);
                packet += 4;
                packet[0] = PACKET_TAG(packet + 4, 3);
                packet[1] = 0x60303030;
                packet[2] = GPU_XY(173, 113);
                packet[3] = GPU_WH(4, 2);
                packet += 4;
            }
            break;
    }
    packet[0] = PACKET_TAG(packet + 4, 3);
    packet[1] = 0x62101010;
    packet[2] = GPU_XY(71, 55);
    packet[3] = GPU_WH(214, 94);
    packet += 4;
    if (layout != 7 && (uint8_t)menu->controllerKind != 0) {
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
        packet += 2;
        layout -= 3;
        if (g_controller0.type == CONTROLLER_TYPE_ANALOG) {
            layout += 3;
        }
        x = LEFT_LABEL_X;
        y = 62;
        i = 0;
        do {
            label = &g_controllerButtonLabelSprites[g_controllerButtonLabels[layout].labels[i]];
            packet[0] = PACKET_TAG(packet + 5, 4);
            packet[1] = GPU_SPRITE_COLOR | COLOR_NEUTRAL;
            packet[2] = (uint32_t)y << 16 | (x - (label->w >> 1));
            packet[3] = *(uint32_t *)label;
            packet[4] = *(uint32_t *)&label->w;
            packet += 5;
            if (i & 1) {
                x = LEFT_LABEL_X;
                y += 16;
            } else {
                x = 270;
            }
            i++;
        } while (i < 9);
    }
    link = *orderingTable & 0xffffff;
    packet[1] = GPU_DRAW_MODE(SUB_SCREEN_TEXTURE_PAGE, 0, 0);
    packet[0] = link | 0x1000000;
    packet += 2;
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
    OpenMessageBox(2, g_controllerHelpMessages, MESSAGE_CONTROLLER_HELP_CHART);
}
