#include "game_platform/debug/crash_report.h"

#include "platform/program_folder.h"

#include <SDL3/SDL.h>

#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <mutex>
#include <string>

namespace {

// Also written to a file, since a program started without a console has nowhere to show its log
std::FILE* g_file = nullptr;

void say(const char* format, ...)
{
    char line[1024];
    va_list arguments;
    va_start(arguments, format);
    std::vsnprintf(line, sizeof(line), format, arguments);
    va_end(arguments);
    SDL_Log("%s", line);
    if (g_file) {
        std::fprintf(g_file, "%s\n", line);
    }
}

}  // namespace

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <crtdbg.h>
#include <dbghelp.h>

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <utility>
#include <vector>

namespace {

// Windows's debug help runs on one thread at a time
std::mutex g_debug_help;

// STATUS_ASSERTION_FAILURE, raised with the message of a failed check in a run nobody watches
constexpr DWORD kAssertionFailure = 0xC0000420;
char g_failed_check[1024];

#if defined(_DEBUG)
int failed_check(int kind, char* message, int* break_into_debugger)
{
    if (kind == _CRT_WARN) {
        return FALSE;
    }
    strncpy_s(g_failed_check, message, _TRUNCATE);
    g_failed_check[std::strcspn(g_failed_check, "\r\n")] = 0;
    *break_into_debugger = 0;
    RaiseException(kAssertionFailure, EXCEPTION_NONCONTINUABLE, 0, nullptr);
    return TRUE;
}
#endif

std::string next_to_program(const char* name)
{
    char path[MAX_PATH];
    const DWORD length = GetModuleFileNameA(nullptr, path, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) {
        return {};
    }
    std::string file(path, length);
    return file.substr(0, file.find_last_of("\\/") + 1) + name;
}

std::FILE* open_report_file()
{
    const std::string file = next_to_program("elysium-crash-report.txt");
    return file.empty() ? nullptr : std::fopen(file.c_str(), "w");
}

// Only the program's own globals go into the dump, the game's memory among them. `program` is where the program
// is loaded in the process dumped.
BOOL CALLBACK only_program_globals(PVOID program, const PMINIDUMP_CALLBACK_INPUT input, PMINIDUMP_CALLBACK_OUTPUT output)
{
    if (input->CallbackType == ModuleCallback && input->Module.BaseOfImage != DWORD64(uintptr_t(program))) {
        output->ModuleWriteFlags &= ~ModuleWriteDataSeg;
    }
    return TRUE;
}

// The program's globals, the stacks and the registers, for a debugger. A second run writes them
// (write_dump_of_other_run), since a thread paused from inside could hold a lock the writing needs.
bool write_dump(const std::string& file, EXCEPTION_POINTERS* exception)
{
    char program[MAX_PATH];
    const DWORD length = GetModuleFileNameA(nullptr, program, MAX_PATH);
    if (file.empty() || length == 0 || length >= MAX_PATH) {
        return false;
    }
    char numbers[96];
    std::snprintf(numbers, sizeof(numbers), " --write-dump %lu %lu %llx %llx ", GetCurrentProcessId(),
                  GetCurrentThreadId(), (unsigned long long)uintptr_t(exception),
                  (unsigned long long)uintptr_t(GetModuleHandleW(nullptr)));
    std::string command = std::string("\"") + program + "\"" + numbers + "\"" + file + "\"";
    STARTUPINFOA start{};
    start.cb = sizeof(start);
    PROCESS_INFORMATION run{};
    if (!CreateProcessA(program, command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &start,
                        &run)) {
        return false;
    }
    WaitForSingleObject(run.hProcess, INFINITE);
    DWORD result = 1;
    GetExitCodeProcess(run.hProcess, &result);
    CloseHandle(run.hThread);
    CloseHandle(run.hProcess);
    return result == 0;
}

// `start` is where the program was loaded in the process the address is from, 0 for this process
void describe(HANDLE process, DWORD64 address, char* out, size_t size, DWORD64 start = 0)
{
    alignas(SYMBOL_INFO) char buffer[sizeof(SYMBOL_INFO) + 256] = {};
    auto* symbol = reinterpret_cast<SYMBOL_INFO*>(buffer);
    symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
    symbol->MaxNameLen = 255;
    DWORD64 displacement = 0;
    IMAGEHLP_LINE64 line{sizeof(IMAGEHLP_LINE64)};
    DWORD line_displacement = 0;
    if (SymFromAddr(process, address, &displacement, symbol)) {
        if (SymGetLineFromAddr64(process, address, &line_displacement, &line)) {
            std::snprintf(out, size, "%s + 0x%llX (%s:%lu)", symbol->Name, displacement, line.FileName,
                          line.LineNumber);
        } else {
            std::snprintf(out, size, "%s + 0x%llX", symbol->Name, displacement);
        }
    } else {
        // A copy of the program has no debugging information, so the address is also given as the link map has it
        const auto* program = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
        const auto* headers = reinterpret_cast<const IMAGE_NT_HEADERS*>(
            program + reinterpret_cast<const IMAGE_DOS_HEADER*>(program)->e_lfanew);
        start = start ? start : DWORD64(uintptr_t(program));
        if (address >= start && address < start + headers->OptionalHeader.SizeOfImage) {
            std::snprintf(out, size, "0x%08llX (0x%08llX in the link map)", address,
                          address - start + DWORD64(headers->OptionalHeader.ImageBase));
        } else {
            std::snprintf(out, size, "0x%08llX", address);
        }
    }
}

// The functions the stack goes back through from `context`, a line each. `start` is where the program lies in
// that process (0 for this one); the first function is left out when it is `named`.
void say_callers(HANDLE process, HANDLE thread, CONTEXT context, PREAD_PROCESS_MEMORY_ROUTINE64 read, DWORD64 start,
                 DWORD64 named)
{
    STACKFRAME64 frame{};
#if defined(_M_IX86)
    const DWORD machine = IMAGE_FILE_MACHINE_I386;
    frame.AddrPC.Offset = context.Eip;
    frame.AddrFrame.Offset = context.Ebp;
    frame.AddrStack.Offset = context.Esp;
#elif defined(_M_ARM64)
    const DWORD machine = IMAGE_FILE_MACHINE_ARM64;
    frame.AddrPC.Offset = context.Pc;
    frame.AddrFrame.Offset = context.Fp;
    frame.AddrStack.Offset = context.Sp;
#else
    const DWORD machine = IMAGE_FILE_MACHINE_AMD64;
    frame.AddrPC.Offset = context.Rip;
    frame.AddrFrame.Offset = context.Rbp;
    frame.AddrStack.Offset = context.Rsp;
#endif
    frame.AddrPC.Mode = frame.AddrFrame.Mode = frame.AddrStack.Mode = AddrModeFlat;
    char where[512];
    for (int depth = 0; depth < 32; ++depth) {
        if (!StackWalk64(machine, process, thread, &frame, &context, read, SymFunctionTableAccess64,
                         SymGetModuleBase64, nullptr) ||
            frame.AddrPC.Offset == 0) {
            break;
        }
        if (depth == 0 && frame.AddrPC.Offset == named) {
            continue;
        }
        describe(process, frame.AddrPC.Offset, where, sizeof(where), start);
        say("  called from %s", where);
    }
}

LONG WINAPI report(EXCEPTION_POINTERS* exception)
{
    // The thread that crashed may be the one holding it
    std::unique_lock lock(g_debug_help, std::try_to_lock);
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    SymInitialize(process, nullptr, TRUE);
    const EXCEPTION_RECORD* crash = exception->ExceptionRecord;
    char where[512];
    describe(process, DWORD64(crash->ExceptionAddress), where, sizeof(where));
    g_file = open_report_file();
    if (crash->ExceptionCode == kAssertionFailure && g_failed_check[0]) {
        say("A check failed: %s", g_failed_check);
    } else if (crash->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && crash->NumberParameters >= 2) {
        say("The program crashed: it %s address 0x%08llX in %s",
            crash->ExceptionInformation[0] ? "wrote to" : "read from",
            (unsigned long long)crash->ExceptionInformation[1], where);
    } else {
        say("The program crashed (exception 0x%08lX) in %s", crash->ExceptionCode, where);
    }
    CONTEXT context = *exception->ContextRecord;
#if defined(_M_IX86)
    // A call through a broken function pointer lands outside the program, with the call's return address on the stack
    if (!SymGetModuleBase64(process, DWORD64(crash->ExceptionAddress))) {
        describe(process, DWORD64(*reinterpret_cast<const DWORD*>(uintptr_t(context.Esp))), where, sizeof(where));
        say("  called from %s", where);
    }
#endif
    say_callers(process, thread, context, nullptr, 0, DWORD64(crash->ExceptionAddress));
    if (write_dump(next_to_program("elysium-crash.dmp"), exception)) {
        say("The program's memory at the crash is in elysium-crash.dmp");
    }
    if (g_file) {
        std::fclose(g_file);
        g_file = nullptr;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// A dump of the program that Windows's error reporting wrote, read as the process it was taken of
struct WindowsDump {
    std::vector<uint8_t> data;
    std::vector<std::pair<DWORD64, std::pair<DWORD64, const uint8_t*>>> memory;  // start, length and bytes

    const void* stream(ULONG kind) const
    {
        PMINIDUMP_DIRECTORY directory = nullptr;
        PVOID start = nullptr;
        ULONG size = 0;
        return MiniDumpReadDumpStream(const_cast<uint8_t*>(data.data()), kind, &directory, &start, &size) ? start
                                                                                                      : nullptr;
    }

    bool read(DWORD64 address, void* out, DWORD bytes) const
    {
        for (const auto& [start, place] : memory) {
            if (address >= start && address + bytes <= start + place.first) {
                std::memcpy(out, place.second + (address - start), bytes);
                return true;
            }
        }
        return false;
    }
};

const WindowsDump* g_dump = nullptr;

BOOL CALLBACK read_dump_memory(HANDLE, DWORD64 address, PVOID out, DWORD bytes, LPDWORD read)
{
    *read = g_dump->read(address, out, bytes) ? bytes : 0;
    return *read != 0;
}

// The crashes Windows stops at once, which the program's own report never sees, as when the stack guard finds a
// local array written past its end
bool stopped_by_windows(DWORD code)
{
    return code == 0xC0000409 || code == 0xC0000374 || code == 0xC0000602 || code == 0xC00000FD;
}

// Windows's error reporting keeps its dumps in %LOCALAPPDATA%\CrashDumps. The newest one of this build, newer
// than the last report, becomes the report and goes next to the program.
void report_windows_dump()
{
    wchar_t program_path[MAX_PATH];
    const DWORD length = GetModuleFileNameW(nullptr, program_path, MAX_PATH);
    const wchar_t* folder = _wgetenv(L"LOCALAPPDATA");
    if (length == 0 || length >= MAX_PATH || !folder) {
        return;
    }
    std::error_code error;
    const std::filesystem::path program(program_path);
    const std::wstring prefix = program.filename().wstring() + L".";
    std::filesystem::path newest;
    std::filesystem::file_time_type newest_time{};
    for (std::filesystem::directory_iterator item(std::filesystem::path(folder) / L"CrashDumps", error), end;
         !error && item != end; item.increment(error)) {
        const std::wstring name = item->path().filename().wstring();
        const auto time = item->last_write_time(error);
        if (!error && name.rfind(prefix, 0) == 0 && item->path().extension() == L".dmp" && time > newest_time) {
            newest = item->path();
            newest_time = time;
        }
    }
    const std::filesystem::path report_path = program.parent_path() / L"elysium-crash-report.txt";
    const auto report_time = std::filesystem::last_write_time(report_path, error);
    if (newest.empty() || (!error && report_time >= newest_time)) {
        return;
    }
    WindowsDump dump;
    {
        std::FILE* in = _wfopen(newest.c_str(), L"rb");
        if (!in) {
            return;
        }
        std::fseek(in, 0, SEEK_END);
        dump.data.resize(size_t(std::ftell(in)));
        std::fseek(in, 0, SEEK_SET);
        const size_t got = std::fread(dump.data.data(), 1, dump.data.size(), in);
        std::fclose(in);
        if (got != dump.data.size()) {
            return;
        }
    }
    const auto* exception = static_cast<const MINIDUMP_EXCEPTION_STREAM*>(dump.stream(ExceptionStream));
    const auto* modules = static_cast<const MINIDUMP_MODULE_LIST*>(dump.stream(ModuleListStream));
    if (!exception || !modules || !stopped_by_windows(exception->ExceptionRecord.ExceptionCode) ||
        exception->ThreadContext.DataSize != sizeof(CONTEXT)) {
        return;
    }
    const auto* own = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));
    const auto* headers =
        reinterpret_cast<const IMAGE_NT_HEADERS*>(own + reinterpret_cast<const IMAGE_DOS_HEADER*>(own)->e_lfanew);
    const MINIDUMP_MODULE* module = nullptr;
    for (ULONG i = 0; i < modules->NumberOfModules; ++i) {
        const MINIDUMP_MODULE& m = modules->Modules[i];
        if (m.TimeDateStamp == headers->FileHeader.TimeDateStamp &&
            m.SizeOfImage == headers->OptionalHeader.SizeOfImage) {
            module = &m;
        }
    }
    if (!module) {
        return;
    }
    if (const auto* list = static_cast<const MINIDUMP_MEMORY_LIST*>(dump.stream(MemoryListStream))) {
        for (ULONG i = 0; i < list->NumberOfMemoryRanges; ++i) {
            const MINIDUMP_MEMORY_DESCRIPTOR& range = list->MemoryRanges[i];
            dump.memory.push_back({range.StartOfMemoryRange,
                                   {range.Memory.DataSize, dump.data.data() + range.Memory.Rva}});
        }
    }
    if (const auto* list = static_cast<const MINIDUMP_MEMORY64_LIST*>(dump.stream(Memory64ListStream))) {
        DWORD64 at = list->BaseRva;
        for (ULONG64 i = 0; i < list->NumberOfMemoryRanges; ++i) {
            const MINIDUMP_MEMORY_DESCRIPTOR64& range = list->MemoryRanges[i];
            dump.memory.push_back({range.StartOfMemoryRange, {range.DataSize, dump.data.data() + at}});
            at += range.DataSize;
        }
    }
    std::lock_guard lock(g_debug_help);
    g_dump = &dump;
    // The debug help keeps the dump's symbols under a handle of its own, any but this process's
    HANDLE process = reinterpret_cast<HANDLE>(&dump);
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME);
    SymInitialize(process, nullptr, FALSE);
    SymLoadModuleExW(process, nullptr, program_path, nullptr, module->BaseOfImage, module->SizeOfImage, nullptr, 0);
    g_file = open_report_file();
    CONTEXT context;
    std::memcpy(&context, dump.data.data() + exception->ThreadContext.Rva, sizeof(context));
    const MINIDUMP_EXCEPTION& crash = exception->ExceptionRecord;
    char where[512];
    describe(process, crash.ExceptionAddress, where, sizeof(where), module->BaseOfImage);
    if (crash.ExceptionCode == 0xC0000409 && crash.NumberParameters >= 1 && crash.ExceptionInformation[0] == 2) {
        say("Windows stopped the program (exception 0xC0000409) when the stack guard found a local array written past "
            "its end. The guard ran in %s, called from the function that wrote past the array:", where);
    } else {
        say("Windows stopped the program (exception 0x%08lX) in %s", crash.ExceptionCode, where);
    }
    say_callers(process, nullptr, context, read_dump_memory, module->BaseOfImage, crash.ExceptionAddress);
    SymCleanup(process);
    g_dump = nullptr;
    if (CopyFileW(newest.c_str(), (program.parent_path() / L"elysium-crash.dmp").c_str(), FALSE)) {
        say("Windows's dump of the crash is in elysium-crash.dmp");
    }
    if (g_file) {
        std::fclose(g_file);
        g_file = nullptr;
    }
}

}  // namespace

void install_crash_report([[maybe_unused]] bool unattended)
{
    SetUnhandledExceptionFilter(report);
#if defined(_DEBUG)
    if (unattended) {
        _CrtSetReportHook2(_CRT_RPTHOOK_INSTALL, failed_check);
    }
#endif
    report_windows_dump();
}

bool write_memory_dump(const std::string& file)
{
    return write_dump(file, nullptr);
}

int write_dump_of_other_run(int count, char** arguments)
{
    if (count != 5) {
        return 1;
    }
    const DWORD process_id = DWORD(std::strtoul(arguments[0], nullptr, 10));
    const DWORD thread_id = DWORD(std::strtoul(arguments[1], nullptr, 10));
    auto* const exception = reinterpret_cast<EXCEPTION_POINTERS*>(uintptr_t(std::strtoull(arguments[2], nullptr, 16)));
    auto* const program = reinterpret_cast<PVOID>(uintptr_t(std::strtoull(arguments[3], nullptr, 16)));
    const char* const file = arguments[4];
    HANDLE process = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, process_id);
    if (!process) {
        return 1;
    }
    HANDLE out = CreateFileA(file, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (out == INVALID_HANDLE_VALUE) {
        CloseHandle(process);
        return 1;
    }
    // The exception's details lie in the other run's memory
    MINIDUMP_EXCEPTION_INFORMATION where{thread_id, exception, TRUE};
    MINIDUMP_CALLBACK_INFORMATION callback{only_program_globals, program};
    const BOOL written = MiniDumpWriteDump(process, process_id, out,
                                           MINIDUMP_TYPE(MiniDumpWithDataSegs | MiniDumpWithIndirectlyReferencedMemory),
                                           exception ? &where : nullptr, nullptr, &callback);
    CloseHandle(out);
    CloseHandle(process);
    if (!written) {
        DeleteFileA(file);
    }
    return written ? 0 : 1;
}

// The debug information is let go again afterwards, so a running game doesn't keep a new build from replacing it
std::string describe_address(const void* address)
{
    std::lock_guard lock(g_debug_help);
    HANDLE process = GetCurrentProcess();
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    const bool symbols = SymInitialize(process, nullptr, TRUE) != FALSE;
    char where[512];
    describe(process, DWORD64(uintptr_t(address)), where, sizeof(where));
    if (symbols) {
        SymCleanup(process);
    }
    return where;
}

std::vector<std::string> function_names(const std::vector<uintptr_t>& addresses)
{
    std::lock_guard lock(g_debug_help);
    HANDLE process = GetCurrentProcess();
    SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    const bool symbols = SymInitialize(process, nullptr, TRUE) != FALSE;
    std::vector<std::string> names;
    for (const uintptr_t address : addresses) {
        alignas(SYMBOL_INFO) char buffer[sizeof(SYMBOL_INFO) + 256] = {};
        auto* symbol = reinterpret_cast<SYMBOL_INFO*>(buffer);
        symbol->SizeOfStruct = sizeof(SYMBOL_INFO);
        symbol->MaxNameLen = 255;
        DWORD64 displacement = 0;
        char name[300];
        if (symbols && SymFromAddr(process, DWORD64(address), &displacement, symbol)) {
            std::snprintf(name, sizeof(name), displacement ? "%s + 0x%llX" : "%s", symbol->Name, displacement);
        } else {
            std::snprintf(name, sizeof(name), "0x%08llX", static_cast<unsigned long long>(address));
        }
        names.emplace_back(name);
    }
    if (symbols) {
        SymCleanup(process);
    }
    return names;
}

std::string describe_addresses(const std::vector<uintptr_t>& addresses)
{
    std::lock_guard lock(g_debug_help);
    HANDLE process = GetCurrentProcess();
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
    const bool symbols = SymInitialize(process, nullptr, TRUE) != FALSE;
    std::string text;
    char where[512], line[600];
    for (const uintptr_t address : addresses) {
        describe(process, address, where, sizeof(where));
        std::snprintf(line, sizeof(line), "where %llx = %s\n", static_cast<unsigned long long>(address), where);
        text += line;
    }
    if (symbols) {
        SymCleanup(process);
    }
    return text;
}

#else
#include <cxxabi.h>
#include <dlfcn.h>
#include <execinfo.h>
#include <signal.h>
#include <sys/ucontext.h>
#include <unistd.h>

#include <cstdlib>
#include <cstring>

namespace {

// Worked out when the report is installed, since little may be done once the program has crashed
char g_report_path[4096];
// A crash from running out of stack still needs room to report it
alignas(16) char g_report_stack[64 * 1024];

// Names come from the program's exported symbols; without one, the address is also given from the start of the
// program or library, for addr2line
void describe(const void* address, char* out, size_t size)
{
    Dl_info info{};
    if (dladdr(address, &info) && info.dli_sname) {
        int status = 0;
        char* readable = abi::__cxa_demangle(info.dli_sname, nullptr, nullptr, &status);
        std::snprintf(out, size, "%s + 0x%llX", status == 0 && readable ? readable : info.dli_sname,
                      static_cast<unsigned long long>(uintptr_t(address) - uintptr_t(info.dli_saddr)));
        std::free(readable);
    } else if (info.dli_fname) {
        const char* file = std::strrchr(info.dli_fname, '/');
        std::snprintf(out, size, "0x%llX (0x%llX in %s)", static_cast<unsigned long long>(uintptr_t(address)),
                      static_cast<unsigned long long>(uintptr_t(address) - uintptr_t(info.dli_fbase)),
                      file ? file + 1 : info.dli_fname);
    } else {
        std::snprintf(out, size, "0x%llX", static_cast<unsigned long long>(uintptr_t(address)));
    }
}

const void* crash_address(const void* context)
{
    const auto* state = static_cast<const ucontext_t*>(context);
#if defined(__APPLE__) && defined(__x86_64__)
    return reinterpret_cast<const void*>(state->uc_mcontext->__ss.__rip);
#elif defined(__APPLE__) && defined(__aarch64__)
    return reinterpret_cast<const void*>(state->uc_mcontext->__ss.__pc);
#elif defined(__x86_64__)
    return reinterpret_cast<const void*>(state->uc_mcontext.gregs[REG_RIP]);
#elif defined(__aarch64__)
    return reinterpret_cast<const void*>(state->uc_mcontext.pc);
#else
    // Other processors give no address, so the report names 0x0 and lists the calls that led there
    (void)state;
    return nullptr;
#endif
}

void report(int signal, siginfo_t* info, void* context)
{
    g_file = g_report_path[0] ? std::fopen(g_report_path, "w") : nullptr;
    char where[512];
    describe(crash_address(context), where, sizeof(where));
    if (signal == SIGSEGV || signal == SIGBUS) {
        say("The program crashed: it couldn't reach address 0x%llX in %s",
            static_cast<unsigned long long>(uintptr_t(info->si_addr)), where);
    } else {
        say("The program crashed (%s) in %s", strsignal(signal), where);
    }
    // The first frames are this function and the system's return from it
    void* frames[40];
    const int count = backtrace(frames, 40);
    for (int i = 2; i < count; ++i) {
        describe(frames[i], where, sizeof(where));
        say("  called from %s", where);
    }
    if (g_file) {
        std::fclose(g_file);
        g_file = nullptr;
    }
    // Ends the program the way it would have without the report
    ::signal(signal, SIG_DFL);
    raise(signal);
}

}  // namespace

void install_crash_report(bool)
{
#if defined(__SANITIZE_ADDRESS__)
    return;  // AddressSanitizer reports a crash with the whole stack
#endif
    if (const std::string folder = program_folder(); !folder.empty()) {
        std::snprintf(g_report_path, sizeof(g_report_path), "%selysium-crash-report.txt", folder.c_str());
    }
    stack_t room{};
    room.ss_sp = g_report_stack;
    room.ss_size = sizeof(g_report_stack);
    sigaltstack(&room, nullptr);
    struct sigaction action{};
    action.sa_sigaction = report;
    action.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&action.sa_mask);
    for (const int signal : {SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT}) {
        sigaction(signal, &action, nullptr);
    }
}

// A dump of the program's memory is the system's core dump here
bool write_memory_dump(const std::string&)
{
    return false;
}

int write_dump_of_other_run(int, char**)
{
    return 1;
}

std::string describe_address(const void* address)
{
    char where[512];
    describe(address, where, sizeof(where));
    return where;
}

std::vector<std::string> function_names(const std::vector<uintptr_t>& addresses)
{
    std::vector<std::string> names;
    for (const uintptr_t address : addresses) {
        char where[512];
        describe(reinterpret_cast<const void*>(address), where, sizeof(where));
        names.emplace_back(where);
    }
    return names;
}

std::string describe_addresses(const std::vector<uintptr_t>& addresses)
{
    std::string text;
    char where[512], line[600];
    for (const uintptr_t address : addresses) {
        describe(reinterpret_cast<const void*>(address), where, sizeof(where));
        std::snprintf(line, sizeof(line), "where %llx = %s\n", static_cast<unsigned long long>(address), where);
        text += line;
    }
    return text;
}
#endif
