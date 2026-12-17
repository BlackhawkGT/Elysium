#include "ps1_libgpu.h"
#include "game_globals.h"
#include "race_course_callbacks.h"
#include "race_state.h"
#include "stage_data.h"
#include "race_time_display.h"
#include "stage_shared_values.h"
#include "packet_tags.h"
#include "render_functions.h"

/* 0x800E76F0 */
void UpdateRaceCourse(SmallEntity *course)
{
    g_raceCountdown = (RaceCountdownSprite *)course->data.bytes;
    g_raceSpeedDisplay = (RaceSpeedDisplay *)course->data.bytes;
    g_raceCourseData = (RaceCourseWork *)course->data.bytes;
    g_currentRace = &g_stageSharedValues.race;
    g_raceCourseStates[course->subtype][course->state](course);
}

/* 0x800FD160 */
void UpdateElapsedTimeDisplay(SmallEntity *display)
{
    switch (display->state) {
        case 0:
            display->state++;
            ELAPSED_TIME_DISPLAY_DATA(display)->frameTimer = 0;
            ELAPSED_TIME_DISPLAY_DATA(display)->glyphFrame = 0;
            /* fall through */
        case 1:
            DrawElapsedTime(display, *(uint32_t *)display->spawn.owner);
            break;
    }
}

/* 0x800FD1B8 */
void DrawElapsedTime(SmallEntity *display, uint32_t frames)
{
    uint32_t *packet;
    uint32_t digit;
    uint32_t digitUv;
    int firstDigit;
    int i;
    uint32_t glyphUvs[5];
    packet = g_nextPacket;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0xe, 0);
    packet[0] = PACKET_TAG(packet + 3, 2);
    packet += 3;
    firstDigit = 0;
    frames /= 30;
    digitUv = 0x3c780000;
    if (frames < 31) {
        digitUv = 0x3c380000;
    }
    digit = frames / 100;
    if (digit != 0) {
        glyphUvs[0] = (digit << 3 | 0xc000) | digitUv;
        frames -= digit * 100;
    } else {
        glyphUvs[0] = 0;
        firstDigit = 1;
    }
    digit = frames / 10;
    if (digit != 0) {
        glyphUvs[1] = (digit << 3 | 0xc000) | digitUv;
        frames -= digit * 10;
    } else if (glyphUvs[0] == 0) {
        firstDigit++;
    } else {
        glyphUvs[1] = 0xc000 | digitUv;
    }
    glyphUvs[2] = (frames << 3 | 0xc000) | digitUv;
    if (ELAPSED_TIME_DISPLAY_DATA(display)->frameTimer-- == 0) {
        ELAPSED_TIME_DISPLAY_DATA(display)->frameTimer = 1;
        if (++display->data.bytes[1] == 3) {
            ELAPSED_TIME_DISPLAY_DATA(display)->glyphFrame = 0;
        }
    }
    glyphUvs[3] = ((ELAPSED_TIME_DISPLAY_DATA(display)->glyphFrame << 4) + 0x50) | 0x3c78c000;
    glyphUvs[4] = 0x3c78d000;
    for (i = 4; i >= firstDigit; i--) {
        digit = (i << 1) | 1;
        packet[1] = 0x64808080;
        packet[2] = g_elapsedTimeGlyphs[i << 1];
        packet[3] = glyphUvs[i];
        packet[4] = g_elapsedTimeGlyphs[digit];
        packet[0] = PACKET_TAG(packet + 5, 4);
        packet += 5;
    }
    packet -= 5;
    packet[0] = PACKET_TAG(PACKET_AT(g_orderingTable[5] & 0xffffff), 4);
    packet += 5;
    g_orderingTable[5] = PACKET_ADDRESS(g_nextPacket);
    g_nextPacket = packet;
}
