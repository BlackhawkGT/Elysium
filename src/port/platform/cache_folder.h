#pragma once
// The system's usual folder for files the program makes for itself and could make again, like its compiled shaders.
// Each folder is made when first asked for.
#include <filesystem>

std::filesystem::path cache_folder();
// The folder in it for the compiled shaders and the pipelines' cache
std::filesystem::path shader_cache_folder();
