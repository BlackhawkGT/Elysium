#pragma once
// Writing the program's own files (settings, controls, saves, caches) so that the old file stays when a write fails
#include <condition_variable>
#include <filesystem>
#include <functional>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>

// Writes next to the old file and renames over it. False with `error` saying why when it can't be written.
bool write_whole_file(const std::filesystem::path& path, std::string_view bytes, std::string& error);

// Writes a file on a thread of its own so the game never waits for a disk to spin up. Only the latest text handed
// over is written, and the destructor waits for it. `failed` is called on that thread with why a write failed.
class FileWriter {
public:
    FileWriter(std::filesystem::path path, std::function<void(const std::string&)> failed);
    ~FileWriter();
    FileWriter(const FileWriter&) = delete;
    FileWriter& operator=(const FileWriter&) = delete;
    void save(std::string text);

private:
    std::filesystem::path path_;
    std::function<void(const std::string&)> failed_;
    std::mutex mutex_;
    std::condition_variable wake_;
    std::optional<std::string> waiting_;
    bool stopping_ = false;
    std::thread thread_;
};
