#include "ui/file_choice.h"

#include "platform/utf8_path.h"

void FileChoice::open(SDL_Window* window, std::span<const SDL_DialogFileFilter> filters)
{
    forget_answer();
    SDL_ShowOpenFileDialog(on_answer, this, window, filters.data(), int(filters.size()), nullptr, false);
}

void FileChoice::save(SDL_Window* window, std::span<const SDL_DialogFileFilter> filters, const char* name)
{
    forget_answer();
    SDL_ShowSaveFileDialog(on_answer, this, window, filters.data(), int(filters.size()), name);
}

bool FileChoice::take(std::filesystem::path& file)
{
    std::lock_guard guard(lock_);
    if (!answered_) {
        return false;
    }
    answered_ = false;
    file = utf8_path(path_);
    return true;
}

void FileChoice::on_answer(void* choice, const char* const* files, int)
{
    auto* const answer = static_cast<FileChoice*>(choice);
    std::lock_guard guard(answer->lock_);
    answer->answered_ = true;
    answer->path_ = files && files[0] ? files[0] : "";
}

void FileChoice::forget_answer()
{
    std::lock_guard guard(lock_);
    answered_ = false;
}
