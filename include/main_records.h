#ifndef MML2_MAIN_RECORDS_H
#define MML2_MAIN_RECORDS_H

#include "scalar_types.h"
#include "libapi.h"

typedef void (*MainTaskFunction)(void);

typedef struct MainThreadExecutableInfo {
    MainTaskFunction entryPoint;
    uint32_t globalPointer;
    uint8_t *loadAddress;
    uint8_t _0C[48];
} MainThreadExecutableInfo;

typedef struct CooperativeTask {
    uint16_t flags;
    uint16_t waitFrames;
    uint8_t _04[4];
    long threadHandle;
    struct TCB *context;
    uint32_t stackPointer;
    union {
        MainThreadExecutableInfo executable;
        struct {
            uint8_t _14[0x30];
            uint32_t globalPointer;
            uint8_t _48[8];
        } saved;
    } image;
    uint8_t _50[0x10];
    uint16_t resetWords[8];
    uint8_t stopCallbacks;
    uint8_t resetBytes[0x0F];
} CooperativeTask;
/* Added to a task's flags so the scheduler skips it until it is resumed. */
#define COOPERATIVE_TASK_SUSPENDED 0x40

#endif
