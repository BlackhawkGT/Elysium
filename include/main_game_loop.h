#ifndef MML2_MAIN_GAME_LOOP_H
#define MML2_MAIN_GAME_LOOP_H

#include "ps1_libgpu.h"
#include "draw_env.h"
#include "main_video.h"
#include "runtime_startup.h"
#include "main_threads.h"
#include "main_thread_scheduler.h"
#include "main_controller_poll.h"
#include "main_exception_events.h"
#include "main_vram_upload.h"
#include "libetc.h"
#include "render_functions.h"
#include "message_functions.h"

extern uint16_t g_frameHblanks;     /* 0x800791A8 */
extern uint16_t g_frameHblanksCopy; /* 0x800791D4 */
extern uint32_t g_orderingTableBuffers[2][0x1000];
extern uint32_t g_playerOrderingTables[2][512];
extern uint8_t *g_primPacketAreas[4][2];

#define MAIN_EFFECT_PACKET_BASE FILE_MEMORY(0x801F2800u)
#define MAIN_EFFECT_PACKET_AREA_SIZE 0x6000

void CommitDirtyVramStagingRows(void);
void UpdateScreenFadeOverlay(void);
void ProcessPendingDatLoads(void);
void UpdateVibration(void);

int main(void);

#endif
