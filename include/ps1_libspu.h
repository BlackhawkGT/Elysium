#ifndef MML2_PS1_LIBSPU_H
#define MML2_PS1_LIBSPU_H

#include "scalar_types.h"

typedef struct SpuVolume {
    short left;
    short right;
} SpuVolume;

typedef struct SpuVoiceAttr {
    unsigned long voice;
    unsigned long mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    unsigned short pitch;
    unsigned short note;
    unsigned short sample_note;
    short envx;
    unsigned long addr;
    unsigned long loop_addr;
    long a_mode;
    long s_mode;
    long r_mode;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    unsigned short sl;
    unsigned short adsr1;
    unsigned short adsr2;
} SpuVoiceAttr;

typedef struct SpuLVoiceAttr {
    short voiceNum;
    short pad;
    SpuVoiceAttr attr;
} SpuLVoiceAttr;

typedef struct SpuReverbAttr {
    unsigned long mask;
    long mode;
    SpuVolume depth;
    long delay;
    long feedback;
} SpuReverbAttr;

typedef struct SpuExtAttr {
    SpuVolume volume;
    long reverb;
    long mix;
} SpuExtAttr;

typedef struct SpuCommonAttr {
    unsigned long mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

typedef struct SpuStVoiceAttr {
    char status;
    char pad1;
    char pad2;
    char pad3;
    long last_size;
    unsigned long buf_addr;
    uintptr_t data_addr;
} SpuStVoiceAttr;

typedef struct SpuStEnv {
    long size;
    long low_priority;
    SpuStVoiceAttr voice[24];
} SpuStEnv;

typedef void (*SpuStCallbackProc)(unsigned long channels, long event);

#define SPU_ST_ACCEPT 1
#define SPU_ST_PREPARE 4
#define SPU_ST_PLAY 6
#define SPU_ST_FINAL 8

void SpuInit(void);
void SpuQuit(void);
void SpuSetVoiceAttr(SpuVoiceAttr *settings);
void SpuNSetVoiceAttr(int voice, SpuVoiceAttr *settings);
void SpuLSetVoiceAttr(int count, SpuLVoiceAttr *updates);
void SpuSetKey(long enabled, unsigned long voices);
long SpuRGetAllKeysStatus(long first, long last, char *status);
void SpuSetVoiceVolume(int voice, short left, short right);
void SpuSetVoicePitch(int voice, unsigned short pitch);
void SpuSetVoiceStartAddr(int voice, unsigned long address);
void SpuSetVoiceADSRAttr(int voice, unsigned short attack, unsigned short decay, unsigned short sustain,
                         unsigned short release, unsigned short sustainLevel, long attackMode, long sustainMode,
                         long releaseMode);
void SpuGetVoiceEnvelope(int voice, short *envelope);
void SpuSetCommonAttr(SpuCommonAttr *settings);
long SpuSetReverb(long enabled);
long SpuSetReverbModeParam(SpuReverbAttr *settings);
long SpuReserveReverbWorkArea(long enabled);
unsigned long SpuSetReverbVoice(long enabled, unsigned long voices);
long SpuClearReverbWorkArea(long mode);
void SpuSetReverbModeDepth(short left, short right);
unsigned long SpuWrite(unsigned char *address, unsigned long bytes);
unsigned long SpuWritePartly(unsigned char *address, unsigned long bytes);
long SpuSetTransferMode(long mode);
unsigned long SpuSetTransferStartAddr(unsigned long address);
long SpuIsTransferCompleted(long wait);
SpuStEnv *SpuStInit(long mode);
long SpuStQuit(void);
long SpuStTransfer(long mode, unsigned long channels);
SpuStCallbackProc SpuStSetPreparationFinishedCallback(SpuStCallbackProc callback);
SpuStCallbackProc SpuStSetTransferFinishedCallback(SpuStCallbackProc callback);
SpuStCallbackProc SpuStSetStreamFinishedCallback(SpuStCallbackProc callback);

#endif
