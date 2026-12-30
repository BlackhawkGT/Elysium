#ifndef MML2_AUDIO_STATE_H
#define MML2_AUDIO_STATE_H

#include "scalar_types.h"

typedef union AudioWords {
    uintptr_t whole;
    struct {
        uint16_t lo;
        uint16_t hi;
    } words;
    struct {
        int16_t x;
        int16_t y;
    } position;
} AudioWords;

typedef union AudioTail {
    uint32_t whole;
    struct {
        uint16_t value;
        uint8_t mode;
        uint8_t unused;
    } fields;
} AudioTail;

typedef struct AudioCommand {
    uint16_t opcode;
    uint16_t argument;
    AudioWords volumeOffset;
    AudioWords pair8;
    AudioTail tail;
} AudioCommand;

typedef struct AudioState {
    uint32_t unusedStopWord;
    uint16_t masterVolumeLeft;
    uint16_t masterVolumeRight;
    uint16_t cdVolumeLeft;
    uint16_t cdVolumeRight;
    uint32_t sequenceKeyOn;
    uint32_t sequenceKeyOff;
    uint32_t sequenceReverbOn;
    uint32_t sequenceReverbOff;
    uint32_t keyOn;
    uint32_t keyOff;
    uint32_t reverbOn;
    uint32_t reverbOff;
    int32_t timerEventHandle;
    signed char effectsVolume;
    signed char musicVolume;
    signed char streamVolume; /* scales the audio streamed from the disc; it stays at 127 */
    uint8_t listenerFormat;
    int16_t channelLevels[6];
    signed char appliedMusicVolume;
    signed char reverbPreset;
    uint8_t playbackFlags;
    uint8_t battleMusicSound;
    uint8_t _44[4];
    AudioCommand commandRecord;
} AudioState;

typedef struct SoundBankRecord {
    uint8_t tag;
    uint8_t instrumentCount;
    uint8_t volume;
    uint8_t mode;
    void *data;
} SoundBankRecord;

struct SampleBankRecord;

typedef struct StreamCommandTrack {
    uint8_t pan;
    uint8_t sourceIndex;
    uint8_t _02;
    uint8_t note;
    uint8_t volume;
    uint8_t sourceVolume;
    uint16_t pitchBend;
    struct SampleBankRecord *source;
} StreamCommandTrack;

typedef union SequenceEventCursor {
    uint16_t whole;
    struct {
        uint8_t batchSize;
        uint8_t index;
    } bytes;
} SequenceEventCursor;

struct StreamCommandVoice {
    uint8_t channel;
    uint8_t priority;
    uint8_t mode;
    uint8_t volumeOffset;
    const uint8_t *command;
    const uint8_t *loopStart;
    uint32_t trackIndex;
    uint32_t lastEvent;
    uint32_t nextEventDelay; /* in ticks */
    int32_t eventTimer;
    SequenceEventCursor eventCursor;
    uint8_t eventCount;
    uint8_t loopPhase;
    uint8_t loopCount;
    uint8_t loopForever;
    uint8_t parameterNumber;
    uint8_t parameterNumberLow; /* stays zero: the reader skips the low parameter control */
    int32_t tickLength;         /* in nanoseconds */
    int32_t tickTimer;
    uint32_t ticksPerBeat;
    const uint8_t *commandStart;
    uint16_t fadeTrackMask;
    signed char fadeChannel;
    uint8_t _37;
    StreamCommandTrack tracks[16];
};

typedef union FadeControl {
    uint16_t whole;
    struct {
        uint8_t kind;
        uint8_t phase;
    } bytes;
} FadeControl;

struct ChannelFade {
    uint8_t active;
    uint8_t channel;
    FadeControl control;
    int16_t step;
    int16_t target;
    int16_t delay;
    int16_t unused;
};

extern struct StreamCommandVoice g_streamChannels[4];
extern uint32_t g_playingStreamChannels;
extern uint32_t g_audioFadeStatus;

#define AUDIO_FADE_LEVEL_REACHED 0x20

/* AudioState.playbackFlags: looping sounds also take the voice below the first looping voice. */
#define AUDIO_EXTRA_LOOPING_VOICE 0x80

/* The flags given to SetupStageAudio hold the number of the battle music in bits 8-15. */
#define AUDIO_HAS_BATTLE_MUSIC 0x4

#endif
