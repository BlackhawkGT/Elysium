#include "game_platform/trace/watches.h"

// Windows only; elsewhere nothing is watched
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <tlhelp32.h>

#include <cstdint>
#include <iterator>

namespace {

uintptr_t g_seedDraws[4096][4];
int g_seedDrawCount = 0;
bool g_watchingSeed = false;

LONG WINAPI note_seed_draw(EXCEPTION_POINTERS* exception)
{
    if (exception->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP) {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (g_watchingSeed && g_seedDrawCount < int(std::size(g_seedDraws))) {
        uintptr_t* where = g_seedDraws[g_seedDrawCount++];
        where[1] = where[2] = where[3] = 0;
#if defined(_M_IX86)
        const CONTEXT* context = exception->ContextRecord;
        const NT_TIB* tib = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
        const uintptr_t low = uintptr_t(tib->StackLimit), high = uintptr_t(tib->StackBase);
        where[0] = context->Eip;
        uintptr_t frame = context->Ebp;
        for (int i = 1; i < 4 && frame >= low && frame + 8 <= high && !(frame & 3); ++i) {
            const uint32_t* words = reinterpret_cast<const uint32_t*>(frame);
            where[i] = words[1];
            if (words[0] <= frame) {
                break;
            }
            frame = words[0];
        }
#elif defined(_M_X64)
        // Without frame pointers each caller is found from the function's unwind information
        CONTEXT context = *exception->ContextRecord;
        where[0] = context.Rip;
        for (int i = 1; i < 4; ++i) {
            DWORD64 image = 0;
            PRUNTIME_FUNCTION function = RtlLookupFunctionEntry(context.Rip, &image, nullptr);
            if (function) {
                void* handler_data = nullptr;
                DWORD64 frame = 0;
                RtlVirtualUnwind(UNW_FLAG_NHANDLER, image, context.Rip, function, &context, &handler_data, &frame,
                                 nullptr);
            } else {
                context.Rip = *reinterpret_cast<const DWORD64*>(context.Rsp);
                context.Rsp += 8;
            }
            if (!context.Rip) {
                break;
            }
            where[i] = context.Rip;
        }
#endif
    }
    return EXCEPTION_CONTINUE_EXECUTION;
}

void set_debug_registers(HANDLE thread, uintptr_t address)
{
    if (SuspendThread(thread) == DWORD(-1)) {
        return;
    }
    // Only on x86 processors; elsewhere nothing is watched
#if defined(_M_IX86) || defined(_M_X64)
    CONTEXT context{};
    context.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (GetThreadContext(thread, &context)) {
        context.Dr0 = address;
        // Breakpoint 0 on, for writes to the 4 bytes at Dr0
        context.Dr7 = (context.Dr7 & ~0xF0003u) | (address ? 0xD0001u : 0u);
        context.Dr6 = 0;
        SetThreadContext(thread, &context);
    }
#endif
    ResumeThread(thread);
}

// A thread's debug registers are set while it is suspended, so this runs on a thread of its own
DWORD WINAPI watch_every_thread(void* address)
{
    const HANDLE threads = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (threads == INVALID_HANDLE_VALUE) {
        return 1;
    }
    THREADENTRY32 thread_info{sizeof(thread_info)};
    for (BOOL more = Thread32First(threads, &thread_info); more; more = Thread32Next(threads, &thread_info)) {
        if (thread_info.th32OwnerProcessID != GetCurrentProcessId() || thread_info.th32ThreadID == GetCurrentThreadId()) {
            continue;
        }
        const DWORD access = THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_SET_CONTEXT;
        if (HANDLE thread = OpenThread(access, FALSE, thread_info.th32ThreadID)) {
            set_debug_registers(thread, uintptr_t(address));
            CloseHandle(thread);
        }
    }
    CloseHandle(threads);
    return 0;
}

}  // namespace

void watch_random_seed(void* seed)
{
    static const PVOID registration = AddVectoredExceptionHandler(1, note_seed_draw);
    (void)registration;
    g_watchingSeed = seed != nullptr;
    if (HANDLE helper = CreateThread(nullptr, 0, watch_every_thread, seed, 0, nullptr)) {
        WaitForSingleObject(helper, INFINITE);
        CloseHandle(helper);
    }
}

void take_seed_draws(std::vector<std::array<uintptr_t, 4>>& draws)
{
    draws.clear();
    for (int i = 0; i < g_seedDrawCount; ++i) {
        draws.push_back({g_seedDraws[i][0], g_seedDraws[i][1], g_seedDraws[i][2], g_seedDraws[i][3]});
    }
    g_seedDrawCount = 0;
}

#else

void watch_random_seed(void*) {}

void take_seed_draws(std::vector<std::array<uintptr_t, 4>>& draws)
{
    draws.clear();
}

#endif
