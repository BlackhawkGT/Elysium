#include "frame_counter.h"
#include "ps1_libgte.h"

#include "ps1_libgpu.h"
#include "angles.h"
#include "auto_nav.h"
#include "auto_nav_arrow_drawing.h"
#include "dialogue_event.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "packet_tags.h"
#include "render_functions.h"
#include "sky_effects.h"
#include <INLINE_C.H>

/* The arrow's screen points in fast memory, read one coordinate at a time. */
#define leftScreenX (*(int16_t *)FAST_MEMORY(0x1F800120))
#define leftScreenY (*(int16_t *)FAST_MEMORY(0x1F800122))
#define rightScreenX (*(int16_t *)FAST_MEMORY(0x1F800124))
#define rightScreenY (*(int16_t *)FAST_MEMORY(0x1F800126))
#define tipScreenX (*(int16_t *)FAST_MEMORY(0x1F800128))
#define tipScreenY (*(int16_t *)FAST_MEMORY(0x1F80012A))
#define leftMiddleX (*(int16_t *)FAST_MEMORY(0x1F80012C))
#define leftMiddleY (*(int16_t *)FAST_MEMORY(0x1F80012E))
#define rightMiddleX (*(int16_t *)FAST_MEMORY(0x1F800130))
#define rightMiddleY (*(int16_t *)FAST_MEMORY(0x1F800132))

/* 0x800C2E70 */
void DrawAutoNavArrow(void)
{
    AutoNav *autoNav = &g_autoNav;
    AutoNavArrowDrawing *drawing;
    EntityPositionData *playerPosition;
    unsigned i;
    uint32_t *packet;
    int x;
    unsigned phase;
    int z;
    int heading;
    int depth;
    if ((g_autoNav.routeState.word & 5) != 1 || autoNav->routeState.bytes.route == 0xff || g_dialogueEvent.active ||
        g_eventSceneFlags)
        return;
    playerPosition = &g_playerEntity.position;
    x = playerPosition->components.x.parts.units - ((AutoNavMarker *)autoNav->markers)[autoNav->nextMarker].x;
    z = playerPosition->components.z.parts.units - ((AutoNavMarker *)autoNav->markers)[autoNav->nextMarker].z;
    if (x * x + z * z < 224 * 224)
        return;
    drawing = &g_autoNavArrowDrawing;
    drawing->matrix.words.v[0] = 4096;
    drawing->matrix.words.v[1] = 0;
    drawing->matrix.words.v[2] = 4096;
    drawing->matrix.words.v[3] = 0;
    drawing->matrix.words.v[4] = 4096;
    drawing->matrix.words.v[5] = 0;
    drawing->matrix.words.v[6] = 0;
    drawing->matrix.words.v[7] = 0;
    heading =
        ratan2(playerPosition->components.x.parts.units - ((AutoNavMarker *)autoNav->markers)[autoNav->nextMarker].x,
               playerPosition->components.z.parts.units - ((AutoNavMarker *)autoNav->markers)[autoNav->nextMarker].z);
    RotMatrixY(heading & ANGLE_MASK, &drawing->matrix.value);
    gte_SetRotMatrix(&drawing->matrix.value);
    gte_SetTransMatrix(&drawing->matrix.value);
    drawing->corners[0].x = -48;
    drawing->corners[0].y = -96;
    drawing->corners[0].z = -80;
    drawing->corners[1].x = 48;
    drawing->corners[1].y = -96;
    drawing->corners[1].z = -80;
    drawing->corners[2].x = 0;
    drawing->corners[2].y = -96;
    drawing->corners[2].z = -224;
    for (i = 0; i < 3; i++) {
        gte_ldv0(&drawing->corners[i]);
        gte_rt();
        gte_stlvnl(&drawing->rotatedCorner);
        (drawing->corners + i)->x = (playerPosition->components.x.parts.units + drawing->rotatedCorner.x)
                                    << g_mapScaleShift;
        (drawing->corners + i)->y = (playerPosition->components.y.parts.units + drawing->rotatedCorner.y)
                                    << g_mapScaleShift;
        (drawing->corners + i)->z = (playerPosition->components.z.parts.units + drawing->rotatedCorner.z)
                                    << g_mapScaleShift;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv3(&drawing->corners[0], &drawing->corners[1], &drawing->corners[2]);
    gte_rtpt();
    gte_stsxy3(&drawing->leftScreen, &drawing->rightScreen, &drawing->tipScreen);
    gte_stsz3(&drawing->leftDepth, &drawing->rightDepth, &drawing->tipDepth);
    depth = drawing->leftDepth < drawing->rightDepth ? drawing->leftDepth : drawing->rightDepth;
    depth = depth < drawing->tipDepth ? depth >> 2 : drawing->tipDepth >> 2;
    if (depth < 1 || depth > g_drawDistance)
        return;
    leftMiddleX = (leftScreenX + tipScreenX) >> 1;
    leftMiddleY = (leftScreenY + tipScreenY) >> 1;
    rightMiddleX = (rightScreenX + tipScreenX) >> 1;
    rightMiddleY = (rightScreenY + tipScreenY) >> 1;
    switch (g_autoNavBestRouteLength) {
        case 1:
            phase = g_frameCounter << 3;
            break;
        case 2:
            phase = g_frameCounter << 2;
            break;
        default:
            phase = g_frameCounter << 1;
    }
    drawing->backColorWord.word = 0;
    drawing->middleColorWord.word = 0;
    drawing->tipColorWord.word = 0;
    drawing->tipColorWord.components.red = 0xff;
    drawing->middleColorWord.components.red = 0xff;
    drawing->backColorWord.components.red = 0xff;
    drawing->backColorWord.components.green = g_sinTable64[(phase + 32) & 63] / 57 + 103;
    drawing->middleColorWord.components.green = g_sinTable64[(phase + 16) & 63] / 57 + 103;
    drawing->tipColorWord.components.green = g_sinTable64[phase & 63] / 57 + 103;
    drawing->tipColorWord.components.blue = 0;
    drawing->middleColorWord.components.blue = 0;
    drawing->backColorWord.components.blue = 0;
    packet = g_nextPacket;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1e, 0);
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), 2);
    packet += GPU_PACKET_WORDS(DR_MODE);
    (CopyScreenPoint(&packet[18], &drawing->leftScreen), CopyScreenPoint(&packet[2], &drawing->leftScreen)); /* frame interpolation */
    (CopyScreenPoint(&packet[20], &drawing->rightScreen), CopyScreenPoint(&packet[4], &drawing->rightScreen)); /* frame interpolation */
    packet[22] = packet[6] = drawing->leftMiddle.word;
    packet[24] = packet[8] = drawing->rightMiddle.word;
    packet[17] = packet[1] = drawing->backColorWord.word | 0x3a000000;
    packet[19] = packet[3] = drawing->backColorWord.word;
    packet[21] = packet[5] = drawing->middleColorWord.word;
    packet[23] = packet[7] = drawing->middleColorWord.word;
    packet[0] = PACKET_TAG(packet + 9, 8);
    packet[16] = PACKET_TAG(packet + 25, 8);
    packet[27] = packet[11] = drawing->leftMiddle.word;
    packet[29] = packet[13] = drawing->rightMiddle.word;
    (CopyScreenPoint(&packet[31], &drawing->tipScreen), CopyScreenPoint(&packet[15], &drawing->tipScreen)); /* frame interpolation */
    packet[26] = packet[10] = drawing->middleColorWord.word | 0x32000000;
    packet[28] = packet[12] = drawing->middleColorWord.word;
    packet[30] = packet[14] = drawing->tipColorWord.word;
    packet[9] = PACKET_TAG(packet + 16, 6);
    packet[25] = g_orderingTable[depth] | 0x06000000;
    g_orderingTable[depth] = PACKET_ADDRESS(g_nextPacket);
    packet += 32;
    g_nextPacket = packet;
}
