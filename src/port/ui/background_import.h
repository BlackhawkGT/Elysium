#pragma once
// Imports a disc while a menu keeps drawing, through the system's file picker and then on a thread of its own
#include "platform/disc_import.h"
#include "ui/file_choice.h"

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <thread>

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

void choose_disc_image(SDL_Window* window, FileChoice& choice);
