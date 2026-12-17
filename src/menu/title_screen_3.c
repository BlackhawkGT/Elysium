#include "frame_counter.h"
#include "draw_env.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "packet_tags.h"
#include "sound_names.h"
#include "main_resource_updates.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "main_draw_commands.h"

#include "audio_functions.h"
#include "audio_reverb.h"
#include "controller.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "main_flow_boot.h"
#include "title_screen.h"

/* 0x800ADE7C */
void ShowGameOverScreen(TitleScreen *screen)
{
    switch (screen->stateData.bytes.phase) {
        case 0:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS)) {
                QueueDiscFile(4);
                ++screen->stateData.bytes.phase;
            }
            break;
        case 1:
            if (!g_screenFadeDirection && g_drawBufferIndex) {
                SetScreenMode(2);
                ++screen->stateData.bytes.phase;
            }
            break;
        case 2:
            if (g_discRequestFlags & DISC_REQUESTS_QUEUED)
                break;
            StartScreenFade(FADE_CLEAR, 0);
            FinishAudioResourceTransfers();
            ApplyReverbPreset(1);
            PlaySoundAlways(MUSIC_GAME_OVER);
            screen->fade = 0;
            ++screen->stateData.bytes.phase;
        case 3:
            screen->fade += 2;
            if (screen->fade > 128) {
                screen->fade = 128;
                screen->timer = (3 - g_ticksPerFrame) << 8;
                ++screen->stateData.bytes.phase;
            }
            DrawGameOverScreen(screen);
            break;
        case 4:
            DrawGameOverScreen(screen);
            screen->timer--;
            if (screen->timer == 0 || (g_controller0Pressed & (PAD_START | CONFIRM_BUTTON | CANCEL_BUTTON))) {
                StartScreenFade(FADE_DIM_TO_BLACK_SLOW, 0);
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
                screen->stateData.stateAndPhase = 0;
                screen->unusedExitWord = 0;
            }
    }
}

/* The Japanese difficulty cursor sits 24 pixels farther right. */
#if MML2_REGION_JP
#define DIFFICULTY_CURSOR_X 208
#else
#define DIFFICULTY_CURSOR_X 184
#endif

/* 0x800AE794 */
void DrawDifficultyMenu(TitleScreen *title)
{
    GameplayState *state;
    uint32_t *firstPacket;
    uint32_t *packet;
    uint32_t *ot;
    uint32_t brightness;
    uint32_t top;
    int highest;
    if (DrawTitleUI(title, TITLE_UI_DIFFICULTY)) /* native UI */
        return; /* native UI */
    if (g_screenWipeActive)
        return;
    state = &g_gameplayState;
    highest = state->highestDifficultyCleared;
    if (highest > 3)
        highest = 3;
    brightness = title->fade;
    packet = g_nextPacket;
    brightness = (brightness << 16) | (brightness << 8) | brightness;
    ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xC, 1, 0);
    ((DR_MODE *)packet)->code[1] = 0;
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
    firstPacket = packet;
    packet += GPU_PACKET_WORDS(DR_MODE);
    /* The list moves down one row for each difficulty that is still locked. */
    top = (3 - highest) * 20;
    if (!title->difficultyCursor)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 0, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 120, 0x7C83);
#if MML2_REGION_JP
    PRIM_XY((SPRT *)packet, 0) = ((top + 272) << 16) | 256;
    PRIM_WH((SPRT *)packet) = GPU_WH(128, 40);
#else
    PRIM_XY((SPRT *)packet, 0) = ((top + 272) << 16) | 260;
    PRIM_WH((SPRT *)packet) = GPU_WH(120, 40);
#endif
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
#if MML2_REGION_JP
    if (title->difficultyCursor == 1)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(128, 0, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(128, 120, 0x7C83);
    PRIM_XY((SPRT *)packet, 0) = ((top + 312) << 16) | 272;
    PRIM_WH((SPRT *)packet) = GPU_WH(96, 40);
#else
    if (title->difficultyCursor == 1)
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 40, 0x7C80);
    else
        PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 160, 0x7C83);
    PRIM_XY((SPRT *)packet, 0) = ((top + 312) << 16) | 224;
    PRIM_WH((SPRT *)packet) = GPU_WH(192, 40);
#endif
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
    if (state->highestDifficultyCleared > 1) {
#if MML2_REGION_JP
        if (title->difficultyCursor == 2)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 40, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 160, 0x7C83);
        PRIM_XY((SPRT *)packet, 0) = ((top + 352) << 16) | 240;
        PRIM_WH((SPRT *)packet) = GPU_WH(160, 40);
#else
        if (title->difficultyCursor == 2)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(120, 0, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(120, 120, 0x7C83);
        PRIM_XY((SPRT *)packet, 0) = ((top + 352) << 16) | 256;
        PRIM_WH((SPRT *)packet) = GPU_WH(128, 40);
#endif
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    if (state->highestDifficultyCleared > 2) {
        if (title->difficultyCursor == 3)
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 80, 0x7C80);
        else
            PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(0, 200, 0x7C83);
#if MML2_REGION_JP
        PRIM_XY((SPRT *)packet, 0) = ((top + 392) << 16) | 248;
        PRIM_WH((SPRT *)packet) = GPU_WH(160, 40);
#else
        PRIM_XY((SPRT *)packet, 0) = ((top + 392) << 16) | 216;
        PRIM_WH((SPRT *)packet) = GPU_WH(208, 40);
#endif
        PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
        ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
        packet += GPU_PACKET_WORDS(SPRT);
    }
    ((DR_MODE *)packet)->code[0] = GPU_DRAW_MODE(0xA, 1, 0);
    ((DR_MODE *)packet)->code[1] = 0;
    ((DR_MODE *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
    packet += GPU_PACKET_WORDS(DR_MODE);
    PRIM_XY((SPRT *)packet, 0) = ((rcossin_tbl[(g_frameCounter << 6 & 0xfc0) * 2] >> 10) + DIFFICULTY_CURSOR_X) |
                                 ((title->difficultyCursor * 40 +
                                   (title->slideFrom - title->difficultyCursor) * title->slideFrames * 10 + 276 + top)
                                  << 16);
    PRIM_UV((SPRT *)packet) = GPU_UV_CLUT(224, 0, 0x7C01);
    PRIM_WH((SPRT *)packet) = GPU_WH(32, 32);
    PRIM_RGBC((SPRT *)packet) = brightness | GPU_SPRITE_COLOR;
    ((SPRT *)packet)->tag = PACKET_TAG(packet + GPU_PACKET_WORDS(SPRT), GPU_PACKET_WORDS(SPRT) - 1);
    packet += GPU_PACKET_WORDS(SPRT);
    ot = &g_currentDrawBuffer->orderingTable[TITLE_ORDERING_TABLE_SLOT];
    g_nextPacket = packet;
    ((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag =
        (((SPRT *)(packet - GPU_PACKET_WORDS(SPRT)))->tag & 0xff000000) | (*ot & 0xffffff);
    *ot = (*ot & 0xff000000) | PACKET_ADDRESS(firstPacket);
}
