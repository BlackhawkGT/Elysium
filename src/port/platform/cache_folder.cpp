#include "platform/cache_folder.h"

#include <cstdlib>
#include <system_error>

namespace {

std::filesystem::path system_cache_folder()
{
#if defined(_WIN32)
    if (const wchar_t* local = _wgetenv(L"LOCALAPPDATA"); local && *local) {
        return local;
    }
#elif defined(__APPLE__)
    if (const char* home = std::getenv("HOME"); home && *home) {
        return std::filesystem::path(home) / "Library" / "Caches";
    }
#else
    if (const char* xdg = std::getenv("XDG_CACHE_HOME"); xdg && *xdg) {
        return xdg;
    }
    if (const char* home = std::getenv("HOME"); home && *home) {
        return std::filesystem::path(home) / ".cache";
    }
#endif
    std::error_code error;
    return std::filesystem::temp_directory_path(error);
}

std::filesystem::path made(const std::filesystem::path& folder)
{
    std::error_code error;
    std::filesystem::create_directories(folder, error);
    return folder;
}

}  // namespace

std::filesystem::path cache_folder()
{
    return made(system_cache_folder() / "elysium");
}

std::filesystem::path shader_cache_folder()
{
    return made(cache_folder() / "shadercache");
}
