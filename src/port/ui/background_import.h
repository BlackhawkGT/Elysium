#pragma once
// Imports a disc while a menu keeps drawing, through the system's file picker and then on a thread of its own
#include "platform/disc_import.h"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <mutex>
#include <string>
#include <thread>

struct SDL_Window;

struct BackgroundImport {
    std::thread thread;
    std::atomic<bool> running{false};
    std::atomic<bool> finished{false};
    std::atomic<bool> cancel{false};
    std::atomic<uint64_t> done{0}, total{0};
    disc_import::Result result;
    // Runs on the import's thread when the copy has ended, before finished is set
    std::function<void(disc_import::Result&)> after;

    void start(const std::filesystem::path& image, const std::filesystem::path& data_root);
    ~BackgroundImport();
};

// Kept for the whole run of the program, since the file picker can answer after its menu has closed.
class FileChoice {
public:
    // True once the picker has answered, with the disc image chosen (empty when the player canceled)
    bool take(std::filesystem::path& image);

private:
    friend void choose_disc_image(SDL_Window* window, FileChoice& choice);
    static void on_answer(void* choice, const char* const* files, int filter);

    std::mutex lock_;
    bool answered_ = false;
    std::string path_;
};

void choose_disc_image(SDL_Window* window, FileChoice& choice);
