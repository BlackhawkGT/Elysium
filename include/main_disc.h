#ifndef MML2_MAIN_DISC_H
#define MML2_MAIN_DISC_H

#include "main_tables.h"

typedef struct MainDiscSegment {
    uint8_t fileBankIndex;
    uint8_t sectorOffsetHigh;
    uint16_t sectorOffsetLow;
    union {
        struct {
            uint8_t flags;
            uint8_t sectorEndOffsetHigh;
            uint16_t sectorEndOffsetLow;
        } bytes;
        uint32_t word;
    } stream;
} MainDiscSegment;

/* A stage's voice clips. Several stages define their own table under each of these names, for their setup to read. */
extern MainDiscSegment g_stageVoiceClipList[];
extern MainDiscSegment g_sulphurBottomDeckStageVoiceClipList[];
extern MainDiscSegment g_stage54StageVoiceClipList[];
extern MainDiscSegment g_stage53StageVoiceClipList[];
extern MainDiscSegment g_stage49StageVoiceClipList[];
extern MainDiscSegment g_stage3AStageVoiceClipList[];
extern MainDiscSegment g_stage1CStageVoiceClipList[];
extern MainDiscSegment g_stage03StageVoiceClipList[];
extern MainDiscSegment g_motherZoneFStageVoiceClipList[];
extern MainDiscSegment g_stageVoiceClipListHigh[];
extern MainDiscSegment g_sulphurBottomDeckStageVoiceClipListHigh[];
extern MainDiscSegment g_emptyVoiceClipsHigh[];
extern MainDiscSegment g_stage54EmptyVoiceClipsHigh[];
extern MainDiscSegment g_stage49EmptyVoiceClipsHigh[];
extern MainDiscSegment g_stage3AEmptyVoiceClipsHigh[];
extern MainDiscSegment g_stage1CEmptyVoiceClipsHigh[];
extern MainDiscSegment g_motherZoneFEmptyVoiceClipsHigh[];

typedef struct MainDiscRequest {
    uint8_t state;
    uint8_t step;
    uint16_t fileIndex;
    uint32_t sector;
    /* What the last 8 bytes hold depends on the request. The queue moves them as one block. */
    union {
        struct {
            uint32_t destination;
            uint32_t sizeBytes;
        } file;
        struct {
            uint32_t readMode;
        } seek;
        struct {
            uint32_t endSector;
            uint8_t volume;
            uint8_t channel;
            uint8_t unusedHighFlag; /* bit 0x80 of the clip's flags */
            uint8_t waitForSeek;
        } voice;
        struct {
            uint32_t pitchAndAdsr1;
            uint32_t adsr2;
        } stream;
        struct {
            uint32_t step;
            uint32_t delay;
        } fade;
    } args;
} MainDiscRequest;

extern MainDiscRequest *g_discRequestWrite;
/* Startup clears all four bytes with one word store; CheckMainDiscFiles sets fileTable to the file table found on
   the disc. */
typedef union DiscFileTableSelection {
    uint32_t word;
    struct {
        uint8_t fileTable;
        uint8_t expectedFileTable;
        uint8_t _02;
        uint8_t _03;
    } bytes;
} DiscFileTableSelection;

extern DiscFileTableSelection g_discFileTableSelection; /* 0x8007907C */
#define g_discFileTableIndex (g_discFileTableSelection.bytes.fileTable)

extern uint16_t g_voiceBankFiles[];
extern uint16_t g_discReadStatus;

void QueueVoiceClipSeek(uint32_t clip);
void SetPendingVoiceClipSeek(int clip);
void QueueDiscVoiceClip(int clipAndVolume);
void FadeInDiscVoice(int clip, uint32_t step);

#endif
