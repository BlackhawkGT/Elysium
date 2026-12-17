/* The PS1 library's thread calls, on threads of the system's own with one running at a time. A handle is 0xFF000000
   plus the thread's number, 0 for the main thread, as the BIOS gives them (psx-spx, "BIOS Thread Functions"). */
#include "main_thread_initialization.h"

#include <SDL3/SDL.h>
#include <setjmp.h>
#include <stdint.h>

/* The main thread and one for each of the game's tasks, as the PS1 sets them up (US 0x80012580). A PS1 task has 1 KB
   of stack, far less than native code needs. */
enum { THREAD_COUNT = MAIN_THREAD_COUNT + 1, THREAD_STACK_SIZE = 1024 * 1024 };

typedef struct Thread {
    int open;
    int start_over;
    long (*function)();
    SDL_Semaphore *turn;
    jmp_buf beginning;
} Thread;

static Thread threads[THREAD_COUNT];
static unsigned current;

static unsigned number_of(uint32_t handle)
{
    return handle - MAIN_THREAD_HANDLE;
}

static int run_thread(void *pointer)
{
    Thread *thread = pointer;
    SDL_WaitSemaphore(thread->turn);
    setjmp(thread->beginning);
    thread->start_over = 0;
    thread->function();
    /* The game's threads end with CloseTh and never return. One that did stops as if closed. */
    thread->open = 0;
    ChangeTh(MAIN_THREAD_HANDLE);
    return 0;
}

long OpenTh(long (*function)(), unsigned long stackPointer, unsigned long globalPointer)
{
    unsigned number = 1;
    Thread *thread;
    /* Each thread has a stack of its own, so the PS1's stack place and global pointer go unused */
    (void)stackPointer;
    (void)globalPointer;
    /* The game's own thread, which opens the first task, is the main thread */
    if (threads[0].turn == NULL) {
        threads[0].open = 1;
        threads[0].turn = SDL_CreateSemaphore(0);
    }
    while (number < THREAD_COUNT && threads[number].open) {
        number++;
    }
    if (number == THREAD_COUNT) {
        return -1; /* FFFFFFFFh, the BIOS's answer when no thread is free */
    }
    thread = &threads[number];
    thread->open = 1;
    thread->function = function;
    if (thread->turn != NULL) {
        thread->start_over = 1;
    } else {
        SDL_PropertiesID properties = SDL_CreateProperties();
        SDL_Thread *made;
        thread->turn = SDL_CreateSemaphore(0);
        SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_ENTRY_FUNCTION_POINTER, (void *)run_thread);
        SDL_SetStringProperty(properties, SDL_PROP_THREAD_CREATE_NAME_STRING, "game task");
        SDL_SetPointerProperty(properties, SDL_PROP_THREAD_CREATE_USERDATA_POINTER, thread);
        SDL_SetNumberProperty(properties, SDL_PROP_THREAD_CREATE_STACKSIZE_NUMBER, THREAD_STACK_SIZE);
        made = SDL_CreateThreadWithProperties(properties);
        SDL_DestroyProperties(properties);
        if (made == NULL) {
            SDL_Log("A game task's thread can't be made: %s", SDL_GetError());
            SDL_DestroySemaphore(thread->turn);
            thread->turn = NULL;
            thread->open = 0;
            return -1;
        }
        SDL_DetachThread(made);
    }
    return (long)(MAIN_THREAD_HANDLE + number);
}

/* A closed thread waits where it stopped until OpenTh gives its number out again, and then begins anew */
int CloseTh(long handle)
{
    const unsigned number = number_of((uint32_t)handle);
    /* A task the game never opened has handle 0, which names none of these threads */
    if (number < THREAD_COUNT) {
        threads[number].open = 0;
    }
    return 1;
}

int ChangeTh(long handle)
{
    Thread *from = &threads[current];
    current = number_of(handle);
    SDL_SignalSemaphore(threads[current].turn);
    SDL_WaitSemaphore(from->turn);
    if (from->start_over) {
        longjmp(from->beginning, 1);
    }
    return 1;
}

/* The PS1 also gives each task its stack, global pointer and the BIOS's thread record here (US 0x80012580). The
   threads above keep their own, so only what the game reads is set. */
void InitializeTaskStackArena(void)
{
    int i;
    for (i = 0; i < MAIN_THREAD_COUNT; i++) {
        g_cooperativeTasks[i].flags = 0;
        g_cooperativeTasks[i].stopCallbacks = 0;
    }
    g_currentTask = g_cooperativeTasks;
}

/* The PS1 runs part of its frame on a stack in the CPU's fast memory (US 0x800158D0 and 0x800158F4). Each thread here
   keeps its own stack. */
void SwitchToFastMemoryStack(void) {}
void RestoreStack(void) {}

/* The PS1 opens an event here for the kernel's exception screen (US 0x80012300), which a native program doesn't have */
void InitializeExceptionHandler(void) {}

/* They hold off the PS1's interrupts, whose handlers never run here */
int EnterCriticalSection(void)
{
    return 0;
}

void ExitCriticalSection(void)
{
}

/* Only StopAudioTimer calls these, from ShutdownAudioHardware, which nothing calls */
long StopRCnt(unsigned long counter)
{
    (void)counter;
    return 1;
}

long DisableEvent(long event)
{
    (void)event;
    return 1;
}
