#ifndef MML2_MAIN_AUDIO_STREAM_H
#define MML2_MAIN_AUDIO_STREAM_H

#include "ps1_libspu.h"
#include "main_disc_stream_buffers.h"
#include "scalar_types.h"
#include "state_tables.h"

typedef struct AudioStreamChannel {
    uint8_t _00;
    uint8_t bufferIndex;
    uint8_t bufferReady[2];
    uint32_t loadedPart;
    uint32_t playingPart;
    uint8_t endOfData[2];
    uint8_t enabled;
    uint8_t muted;
    int16_t volumeLeft;
    int16_t volumeRight;
} AudioStreamChannel;

typedef struct AudioStreamState {
    union {
        uint16_t word;
        struct {
            uint8_t state;
            uint8_t phase;
        } bytes;
    } control;
    uint8_t transferPending;
    uint8_t endOfStream;
    SpuStEnv *environment;
    AudioStreamChannel channels[2];
    uint32_t nextSector;
    uint32_t nextSizeBytes;
    uint8_t transferChannels;
    uint8_t finishedChannels;
    uint8_t stopRequested;
    uint8_t _3B;
} AudioStreamState;

/* The header at the start of an audio stream's disc sector; kind 0 ends the stream and names the next one. */
typedef struct AudioStreamSector {
    MainDiscStreamKind kind;
    uint32_t _04;
    uint32_t _08;
    uint32_t nextSectorOffset;
    uint32_t nextSizeBytes;
    uint8_t flags;
} AudioStreamSector;

#define g_audioStreamState (*(AudioStreamState *)FILE_MEMORY(0x8019E200))

typedef struct AudioStreamFile {
    uint16_t fileIndex;
    uint16_t pitch;
    uint16_t adsr1;
    uint16_t adsr2;
} AudioStreamFile;

/* A disc queue request of state 9, with the stream file and the voice settings for InitAudioStream. */
typedef struct AudioStreamRequest {
    uint8_t state;
    uint8_t step;
    uint16_t fileIndex;
    uint32_t sector;
    uint16_t pitch;
    uint16_t adsr1;
    uint16_t adsr2;
} AudioStreamRequest;

extern AudioStreamFile g_audioStreamFiles[];

struct DiscReadState;
extern void (*g_audioStreamHandlers[])(struct DiscReadState *context, AudioStreamState *state);

void InitAudioStream(struct DiscReadState *context, AudioStreamState *state);
void PrepareAudioStream(struct DiscReadState *context, AudioStreamState *state);
void ReadAudioStreamSectors(struct DiscReadState *record, AudioStreamState *state);
void AdvanceAudioStreamChannel(AudioStreamState *state, int channel);
void UpdateAudioStream(struct DiscReadState *context);
void QueueAudioStream(int index);
void StartAudioStream(struct DiscReadState *context, AudioStreamState *state);
int AudioStreamPrepareFinished(uint32_t channels, int event);
int AudioStreamTransferFinished(uint32_t channels, int event);
int AudioStreamFinished(uint32_t channels, int event);
void UpdateAudioStreamChannels(struct DiscReadState *context, AudioStreamState *state);

#endif
