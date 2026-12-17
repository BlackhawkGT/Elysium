#include "main_disc_sector_ring.h"
#include "main_disc_sector_destinations.h"
#include "main_disc_image_header.h"
#include "main_disc_image_sectors.h"
#include "main_disc_sector_memory.h"
#include "main_disc_music_sectors.h"
#include "main_disc_music_jobs.h"
#include "main_disc_payload_copy.h"
#include "main_disc_resource_completion.h"
#include "main_disc_sound_jobs.h"
#include "main_disc_stream_buffers.h"
#include "state_tables.h"
#include "scalar_types.h"

struct MainDiscSoundTransfer;

void BeginDiscSoundSector(struct MainDiscSoundTransfer *state, const MainDiscSoundSector *sector);
void BeginCompressedMultiTrackDiscMusicSector(DiscReadState *state, const MainDiscMusicSector *sector);
void BeginModelBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);
void BeginMapBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);
void BeginCompressedModelBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);
void BeginCompressedMapBufferDiscSector(DiscReadState *state, const MainDiscSector *sector);
void BeginDiscSoundJobSector(DiscReadState *state, const uint8_t *data);
void BeginCompressedBufferedDiscMusicJobSector(DiscReadState *state, const MainDiscSector *sector);
void IgnoreDiscSector(DiscReadState *state, const MainDiscSector *sector);
void IgnoreDiscSector2(DiscReadState *state, const MainDiscSector *sector);
void BeginDiscStreamSector(MainDiscStreamTransfer *state, const MainDiscStreamSector *sector);
void LoadDiscImageBlock(DiscReadState *state, unsigned long *pixels);
void ProcessDiscSoundSector(struct MainDiscSoundTransfer *state, const uint8_t *source);
void ProcessDiscMusicSector(DiscReadState *state, const uint8_t *source);

/* 0x8006935C */
/* What the first sector of each part of a disc file starts, by the part's kind. */
Handler g_discEntryBeginHandlers[] = {
    BeginMemoryDiscSector,
    BeginDirectDiscImageSector,
    BeginDiscImageSector,
    BeginCompressedMemoryDiscSector,
    BeginDiscSoundSector,
    BeginDiscMusicSector,
    BeginCompressedDiscMusicSector,
    BeginMultiTrackDiscMusicSector,
    BeginCompressedMultiTrackDiscMusicSector,
    BeginModelBufferDiscSector,
    BeginMapBufferDiscSector,
    BeginCompressedModelBufferDiscSector,
    BeginCompressedMapBufferDiscSector,
    BeginDiscSoundJobSector,
    BeginBufferedDiscMusicJobSector,
    BeginCompressedBufferedDiscMusicJobSector,
    IgnoreDiscSector,
    BeginDataBufferDiscSector,
    IgnoreDiscSector2,
    BeginCompressedDataBufferDiscSector,
    BeginDiscStreamSector,
};

/* 0x800693B0 */
/* What each later sector of a part does, by the part's kind. */
Handler g_discEntrySectorHandlers[] = {
    CopyDiscPayload,
    LoadDiscImageBlock,
    ProcessCompressedDiscImageSector,
    ProcessCompressedDiscDataSector,
    ProcessDiscSoundSector,
    ProcessDiscMusicSector,
    ProcessCompressedDiscMusicSector,
    ProcessDiscMusicSector,
    ProcessCompressedDiscMusicSector,
    CopyDiscPayload,
    CopyDiscPayload,
    ProcessCompressedDiscDataSector,
    ProcessCompressedDiscDataSector,
    ProcessDiscSoundJobSector,
    CopyDiscMusicJobSector,
    FinishDiscMusicJobSector,
    CopyDiscPayload,
    CopyDiscPayload,
    ProcessCompressedDiscDataSector,
    ProcessCompressedDiscDataSector,
    CopyDiscStreamSector,
};

/* 0x80078F70 */
uint32_t g_discRingReadIndex = 0;
