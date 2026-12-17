#include "platform/file_writing.h"

#include <fstream>
#include <system_error>
#include <utility>

bool write_whole_file(const std::filesystem::path& path, std::string_view bytes, std::string& error)
{
    std::filesystem::path partial = path;
    partial += ".new";
    {
        std::ofstream out(partial, std::ios::binary | std::ios::trunc);
        out.write(bytes.data(), std::streamsize(bytes.size()));
        out.close();
        if (!out) {
            error = path.filename().string() + " can't be written";
            return false;
        }
    }
    std::error_code renaming;
    std::filesystem::rename(partial, path, renaming);
    if (renaming) {
        error = path.filename().string() + " can't be written: " + renaming.message();
        return false;
    }
    return true;
}

FileWriter::FileWriter(std::filesystem::path path, std::function<void(const std::string&)> failed)
    : path_(std::move(path)), failed_(std::move(failed))
{
    thread_ = std::thread([this] {
        std::unique_lock lock(mutex_);
        for (;;) {
            wake_.wait(lock, [this] { return waiting_ || stopping_; });
            if (!waiting_) {
                return;
            }
            const std::string text = std::move(*waiting_);
            waiting_.reset();
            lock.unlock();
            std::string error;
            if (!write_whole_file(path_, text, error) && failed_) {
                failed_(error);
            }
            lock.lock();
        }
    });
}

FileWriter::~FileWriter()
{
    {
        std::lock_guard lock(mutex_);
        stopping_ = true;
    }
    wake_.notify_one();
    thread_.join();
}

void FileWriter::save(std::string text)
{
    {
        std::lock_guard lock(mutex_);
        waiting_ = std::move(text);
    }
    wake_.notify_one();
}
