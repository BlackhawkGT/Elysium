#ifndef MML2_MAIN_STATE_WORDS_H
#define MML2_MAIN_STATE_WORDS_H

#include "main_tables.h"
#include "gpu_primitives.h"

typedef union MainDiscControl {
    uint32_t word;
    struct {
        uint8_t step;
        uint8_t sectorActive;
        uint8_t entryType;
        uint8_t headerCopied;
    } bytes;
} MainDiscControl;

typedef union MainDiscHeader {
    struct {
        uint32_t destination;
        uint16_t headerBytes;
        uint16_t _06;
    } memory;
    ScreenRect image;
} MainDiscHeader;

typedef union MainDiscRegion {
    ScreenRect image;
    struct {
        uint16_t index;
        uint16_t musicId;
        uint16_t trackCount;
        uint16_t _06;
    } resource;
} MainDiscRegion;

typedef struct DiscReadState {
    MainDiscControl control;
    uint8_t state;
    uint8_t readStatus;
    uint8_t readMode;
    uint8_t _07;
    uint32_t currentSector;
    uint8_t *destination;
    uint32_t remainingBytes;
    uint32_t sectorsRemaining;
    MainDiscHeader header;
    MainDiscRegion region;
    ScreenRect imageBlock;
    uint16_t imageHeaderBytes;
    uint8_t imageMode;
    uint8_t _33;
    uint8_t syncResult[8];
    uint16_t blockBytes;
    int16_t waitFrames;
    uint32_t reportedSector;
    uint32_t startSector;
    uint8_t discStatus;
    uint8_t sectorValidated;
    uint8_t volume;
    uint8_t channel;
    uint32_t endSector;
    signed char fadeLevel;
    signed char fadeStep;
    uint8_t skipSector;
    uint8_t discReady;
    uint32_t soundSampleOffset;
    uint32_t soundHeaderOffset;
    uint32_t bufferOffset;
    union {
        struct {
            uint16_t fileIndex;
            uint16_t pendingSeekFile;
        } ids;
        int32_t both;
    } files;
    uint32_t pendingSeekOffset;
} DiscReadState;

extern DiscReadState g_discReadState; /* 0x80096910 */
union AudioListenerPosition;
extern union AudioListenerPosition *g_audioListenerPos;
extern int16_t *g_audioListenerRot;

void SetPendingDiscFileSeek(int fileIndex);
void BeginCurrentStreamFade(uint32_t step);

#endif
