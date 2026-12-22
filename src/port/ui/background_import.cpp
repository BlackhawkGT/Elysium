#include "ui/background_import.h"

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

void choose_disc_image(SDL_Window* window, FileChoice& choice)
{
    static const SDL_DialogFileFilter filters[] = {
        {"PS1 disc images (.cue, .bin, .img, .iso)", "cue;bin;img;iso"},
        {"All files", "*"},
    };
    choice.open(window, filters);
}
