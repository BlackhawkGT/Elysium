#include "ps1_libgpu.h"
#include "ps1_libetc.h"
#include "ps1_libapi.h"
#include "main_exception_events.h"
#include "main_exception_display.h"
#include "disc_restart_task.h"

static long g_exceptionEvent;

/* 0x80012300 */
void InitializeExceptionHandler(void)
{
    long event;

    EnterCriticalSection();
    event = OpenEvent(HwCPU, EvSpTRAP, EvMdINTR, RunExceptionDisplay);
    g_exceptionEvent = event;
    EnableEvent(event);
    ExitCriticalSection();
}

/* 0x80011E74 */
long RunExceptionDisplay(void)
{
    ExceptionNameTable exceptionNames;
    uint32_t memoryAddresses[2];
    struct TCB savedThread;
    uint32_t *instruction;
    uint32_t causeIndex;
    struct TCB *thread;
    uint32_t i;
    uint32_t cause;
    int displayMode;
    int memoryBank;
    int value; /* The break code, then the register column. */

    exceptionNames = g_exceptionNames;
    thread = **(struct TCB ***)0x108;
    savedThread = *thread;
    cause = thread->reg[EXCEPTION_SAVED_CAUSE];
    instruction = (uint32_t *)thread->reg[EXCEPTION_SAVED_EPC];
    ExitCriticalSection();
    memoryBank = 0;
    memoryAddresses[0] = 0x80000000;
    memoryAddresses[1] = 0x1f800000;
    g_drawBuffers[0].draw.ofs[1] = 0;
    g_drawBuffers[0].draw.clip.y = 0;
    g_drawBuffers[0].display.disp.y = 256;
    g_drawBuffers[0].draw.isbg = 1;
    g_drawBuffers[0].draw.dtd = 1;
    g_drawBuffers[0].draw.dfe = 1;
    g_drawBuffers[1].draw.ofs[1] = 256;
    g_drawBuffers[1].draw.clip.y = 256;
    g_drawBuffers[1].display.disp.y = 0;
    g_drawBuffers[1].draw.isbg = 1;
    g_drawBuffers[1].draw.dtd = 1;
    g_drawBuffers[1].draw.dfe = 1;
    g_screenWipeActive = 0;
    g_unusedStartupByte = 1;
    displayMode = 0;
    SetDispMask(1);
    causeIndex = cause >> 2 & 0xf;
    for (;;) {
        VSync(0);
        PutDispEnv(&g_currentDrawBuffer->display);
        DrawOTagEnv((unsigned long *)(g_currentDrawBuffer->orderingTable + 7), &g_currentDrawBuffer->draw);
        PollBothControllerStates();
        g_drawBufferIndex ^= 1;
        g_currentDrawBuffer = &g_drawBuffers[g_drawBufferIndex];
        g_orderingTable = g_orderingTableBuffers[g_drawBufferIndex];
        ClearOTagR((unsigned long *)g_currentDrawBuffer->orderingTable, 8);
        ClearOTagR((unsigned long *)g_orderingTableBuffers[g_drawBufferIndex], 4096);
        g_nextPacket = (uint32_t *)(EXCEPTION_PACKET_BASE + g_drawBufferIndex * EXCEPTION_PACKET_AREA_SIZE);
        g_nextEffectPacket = (uint32_t *)(MAIN_EFFECT_PACKET_BASE + g_drawBufferIndex * MAIN_EFFECT_PACKET_AREA_SIZE);
        DrawDebugText();
        g_debugTextPage = 0;
        PrintDebugText(EXCEPTION_TEXT_POSITION(g_exceptionDisplayLabels[37]), g_exceptionDisplayLabels[37].text,
                       exceptionNames.names[causeIndex]);
        if (g_controller1.pressed & PAD_SELECT) {
            displayMode = (displayMode + 1) & 3;
        }
        if (g_controller1.pressed & PAD_TRIANGLE) {
            memoryBank ^= 1;
        }
        if (displayMode == 0) {
            if (causeIndex == EXCEPTION_CAUSE_BREAK) {
                value = *instruction >> 6;
                switch (value) {
                    case EXCEPTION_BREAK_DIVIDE_BY_ZERO:
                        PrintDebugText(EXCEPTION_TEXT_POSITION(g_exceptionDisplayLabels[38]),
                                       g_exceptionDisplayLabels[38].text);
                        break;
                    case EXCEPTION_BREAK_DIVIDE_OVERFLOW:
                        PrintDebugText(EXCEPTION_TEXT_POSITION(g_exceptionDisplayLabels[39]),
                                       g_exceptionDisplayLabels[39].text);
                        break;
                    default:
                        PrintDebugText(EXCEPTION_BREAK_POSITION, g_exceptionWordFormat, value);
                        break;
                }
            }
            PrintDebugText(EXCEPTION_EPC_POSITION, g_exceptionWordFormat, instruction);
            for (i = 0; i < 37; i++) {
                PrintDebugText(EXCEPTION_TEXT_POSITION(g_exceptionDisplayLabels[i]), g_exceptionDisplayLabels[i].text);
            }
            for (i = 0, value = 0; i < 32; i++) {
                if (i >= 20) {
                    value = 1;
                }
                PrintDebugText(((value * 20 + 7) * 8) | ((i - value * 20 + 4) << 12), g_exceptionWordFormat,
                               savedThread.reg[i]);
            }
            /* EPC, HI, LO, SR and the cause, in column 27 next to their labels. */
            PrintDebugText(0x100d8, g_exceptionWordFormat, savedThread.reg[32]);
            PrintDebugText(0x110d8, g_exceptionWordFormat, savedThread.reg[33]);
            PrintDebugText(0x120d8, g_exceptionWordFormat, savedThread.reg[34]);
            PrintDebugText(0x130d8, g_exceptionWordFormat, savedThread.reg[35]);
            PrintDebugText(0x140d8, g_exceptionWordFormat, savedThread.reg[36]);
        } else {
            ScrollDebugMemoryAddress(&memoryAddresses[memoryBank]);
            PrintDebugMemoryDump((void *)memoryAddresses[memoryBank], displayMode - 1);
        }
    }
}
