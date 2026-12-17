#include "main_disc_state_dispatch.h"
#include "main_disc_sector_ring.h"
#include "main_disc_queue.h"
#include "main_disc_queue_dispatch.h"
#include "main_audio_stream.h"
#include "main_disc_restart_state.h"
#include "state_tables.h"

void RunDiscSeekRequest(DiscReadState *record);
void RunDiscVoiceRequest(DiscReadState *record);
void ResumeDiscRequestWhenReady(DiscReadState *record);

/* 0x8006932C */
MainDiscStateCallback g_discStateHandlers[] = {
    StartNextDiscRequest,    ReadDiscFileSectors, RunDiscReadState,   RunDiscSeekRequest,
    RunDiscVoiceRequest,     RunDiscPauseRequest, RunDiscStopRequest, RunDiscSoundRequest,
    RunDiscAudioFadeRequest, UpdateAudioStream,   ProcessDiscRestart, ResumeDiscRequestWhenReady,
};
