#pragma once
// The folder the program is in, ending in a separator, or empty when SDL can't tell
#include <SDL3/SDL_filesystem.h>

#include <string>

inline std::string program_folder()
{
    const char* folder = SDL_GetBasePath();
    return folder ? folder : "";
}
