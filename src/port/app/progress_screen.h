#pragma once
// A title and a bar in the middle of the window for work done before play. A step that returns false stops it.
#include <functional>
#include <string>
#include <string_view>
#include <vector>

class VulkanRenderer;
struct SDL_Window;

using ProgressStep = std::function<bool(std::string& error)>;

// False when a step failed, with `error` saying why, or when the window was closed, with `error` empty
bool run_with_progress(SDL_Window* window, VulkanRenderer& renderer, std::string_view title,
                       const std::vector<ProgressStep>& steps, std::string& error);
