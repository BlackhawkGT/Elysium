#include "platform/log_file.h"

#include <algorithm>
#include <mutex>
#include <thread>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace {

struct LogFile {
    std::FILE* writing;  // the program's end of the pipe
    std::thread writer;
};
std::mutex g_lock;
std::vector<LogFile> g_open;
std::vector<std::thread> g_closing;  // closed, still writing what is left

int read_some(int from, char* buffer, unsigned size)
{
#ifdef _WIN32
    return _read(from, buffer, size);
#else
    return int(read(from, buffer, size));
#endif
}

void close_end(int end)
{
#ifdef _WIN32
    _close(end);
#else
    close(end);
#endif
}

std::FILE* writing_end(int end)
{
#ifdef _WIN32
    return _fdopen(end, "wb");
#else
    return fdopen(end, "wb");
#endif
}

}  // namespace

std::FILE* open_log_file(const std::string& path)
{
    std::FILE* const file = std::fopen(path.c_str(), "wb");
    if (!file) {
        return nullptr;
    }
    int ends[2];
#ifdef _WIN32
    const bool piped = _pipe(ends, 1 << 24, _O_BINARY) == 0;
#else
    const bool piped = pipe(ends) == 0;
#endif
    std::FILE* const writing = piped ? writing_end(ends[1]) : nullptr;
    if (!writing) {
        if (piped) {
            close_end(ends[0]);
            close_end(ends[1]);
        }
        return file;  // written directly, then
    }
#if !defined(_WIN32) && defined(F_SETPIPE_SZ)
    // macOS keeps the system's pipe size. Where the pipe is full, the game thread waits in fwrite for the writer.
    fcntl(ends[1], F_SETPIPE_SZ, 1 << 20);
#endif
    const int reading = ends[0];
    std::lock_guard lock(g_lock);
    g_open.push_back({writing, std::thread([file, reading] {
                          char buffer[1 << 16];
                          for (int got; (got = read_some(reading, buffer, sizeof(buffer))) > 0;) {
                              std::fwrite(buffer, 1, size_t(got), file);
                              std::fflush(file);
                          }
                          std::fclose(file);
                          close_end(reading);
                      })});
    return writing;
}

void close_log_file(std::FILE* file)
{
    if (!file) {
        return;
    }
    {
        std::lock_guard lock(g_lock);
        const auto found =
            std::find_if(g_open.begin(), g_open.end(), [file](const LogFile& each) { return each.writing == file; });
        if (found != g_open.end()) {
            g_closing.push_back(std::move(found->writer));
            g_open.erase(found);
        }
    }
    std::fclose(file);
}

void finish_log_files()
{
    std::vector<LogFile> open;
    std::vector<std::thread> closing;
    {
        std::lock_guard lock(g_lock);
        open.swap(g_open);
        closing.swap(g_closing);
    }
    for (LogFile& each : open) {
        std::fclose(each.writing);
        each.writer.join();
    }
    for (std::thread& writer : closing) {
        writer.join();
    }
}

namespace {
// For a program that ends without calling finish_log_files, where a writer still running would end it with abort()
struct FinishAtEnd {
    ~FinishAtEnd() { finish_log_files(); }
} g_finish_at_end;
}  // namespace
