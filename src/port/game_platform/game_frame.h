#pragma once
/* The game's start, its game frames and the frames drawn from them */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Starts the game with its setup, then its main task */
void game_start(void);
/* Finishes the frame built in the last game_update, with its fade and what was noted while it was built */
void game_frame_finish(void);
/* `progress` goes from the game frame before (0) to this one (1). Every frame draws the game frame anew. */
void game_draw_frame(float progress);
/* Before the game builds its next game frame, draws the game frame shown so far as it ends (progress 1) unless its
      last frame was that already, so its draw buffer holds the game frame's own frame */
void game_draw_frame_end(void);
/* Finishes the frame and draws it once, as the game showed it */
void game_draw(void);
/* Lets the game build its next frame */
void game_update(void);
/* Frames a second of an NTSC PS1 without interlacing, which the game never turns on
   (https://psx-spx.consoledev.net/graphicsprocessingunitgpu/#gpu-timings) */
#define GAME_REFRESH_RATE 59.826
/* How many screen refreshes at that rate a game frame lasts (2 when the game runs at 30 FPS) */
int game_frame_length(void);
extern uint8_t g_quitRequested;
int game_quit_requested(void);
int PlayerHasControl(void);
int SceneCanBeSkipped(void);
int OpenGameplayMenu(void);
int PlayingAnArea(void);
/* For a change of the text's language. The first gives the text table an open message box shows and its page's start.
   The second opens the box again on a message of another table (width in characters of columnWidth pixels). */
int OpenMessageBoxText(int box, uint8_t **table, uint8_t **page);
void ReopenMessageBox(int box, uint8_t *table, int message, int columnWidth);

#ifdef __cplusplus
}
#endif
