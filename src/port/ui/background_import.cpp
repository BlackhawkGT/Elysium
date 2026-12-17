#include "ui/background_import.h"

#include "platform/utf8_path.h"

#include <SDL3/SDL.h>

#include <iterator>

void BackgroundImport::start(const std::filesystem::path& image, const std::filesystem::path& data_root)
{
    if (thread.joinable()) {
        thread.join();
    }
    running = true;
    finished = false;
    cancel = false;
    done = total = 0;
    thread = std::thread([this, image, data_root] {
        disc_import::Options options;
        options.data_root = data_root;
        options.cancel = &cancel;
        options.on_progress = [this](const disc_import::Progress& p) {
            done = p.done_bytes;
            total = p.total_bytes;
        };
        result = disc_import::import_disc(image, options);
        if (after) {
            after(result);
        }
        finished = true;
    });
}

BackgroundImport::~BackgroundImport()
{
    if (thread.joinable()) {
        thread.join();
    }
}

bool FileChoice::take(std::filesystem::path& image)
{
    std::lock_guard guard(lock_);
    if (!answered_) {
        return false;
    }
    answered_ = false;
    image = utf8_path(path_);
    return true;
}

void FileChoice::on_answer(void* choice, const char* const* files, int)
{
    auto* const answer = static_cast<FileChoice*>(choice);
    std::lock_guard guard(answer->lock_);
    answer->answered_ = true;
    answer->path_ = files && files[0] ? files[0] : "";
}

void choose_disc_image(SDL_Window* window, FileChoice& choice)
{
    static const SDL_DialogFileFilter filters[] = {
        {"PS1 disc images (.cue, .bin, .img, .iso)", "cue;bin;img;iso"},
        {"All files", "*"},
    };
    {
        std::lock_guard guard(choice.lock_);
        choice.answered_ = false;
    }
    SDL_ShowOpenFileDialog(FileChoice::on_answer, &choice, window, filters, int(std::size(filters)), nullptr, false);
}
