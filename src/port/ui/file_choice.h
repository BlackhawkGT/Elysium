#pragma once
// The system's file window
#include <SDL3/SDL_dialog.h>

#include <filesystem>
#include <mutex>
#include <span>
#include <string>

// Kept for the whole run of the program, since the window can answer after its menu has closed.
class FileChoice {
public:
    // Both open on the main thread only, and the filters have to last until the answer
    void open(SDL_Window* window, std::span<const SDL_DialogFileFilter> filters);
    void save(SDL_Window* window, std::span<const SDL_DialogFileFilter> filters, const char* name);
    // True once the player has answered, with the file chosen (empty when they canceled)
    bool take(std::filesystem::path& file);

private:
    static void SDLCALL on_answer(void* choice, const char* const* files, int filter);
    void forget_answer();

    std::mutex lock_;
    bool answered_ = false;
    std::string path_;
};
