#pragma once
/* The --trace, --dump-at and --dump-memory-at options, which write a line for each gameplay frame, a frame's
   drawing report and calls to the renderer, and the memory. */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* At the start of each gameplay frame, before the game's tasks run, where a replay stops the PS1
   (UpdateRecordedInputPlayback). Writes the game mode, play state, demo reading position and buttons. */
void WriteGameTrace(unsigned mode, unsigned play, int demoOffset, const uint16_t *pad);
/* The stage and area, the event scene, the camera, MegaMan's stage animations, the model and map buffers in use,
   and a fingerprint of the PS1 memory */
void DescribeTraceState(char *text, int size);
/* The seed of the game's rand */
unsigned int Ps1RandomSeed(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
struct GameOptions;
namespace trace {
// Opens the trace and sets up the dumps the options ask for, before the game starts
void start(const GameOptions& options);
// Names the addresses the trace noted and closes it
void finish();
// A frame's drawing report is still to be written (Elysium --dump-at)
bool drawing_report_due();
}  // namespace trace
#endif
