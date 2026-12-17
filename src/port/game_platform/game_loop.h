#pragma once
// Runs the game in the window, at the PS1's pace.
#include "platform/settings.h"

#include <filesystem>
#include <functional>
#include <string>

struct SDL_Window;
class VulkanRenderer;
namespace game_data {
struct Discs;
}

struct GameOptions {
    std::filesystem::path data_root;       // the folder the discs are imported into
    std::filesystem::path saves;           // the folder for the saves
    Settings settings;                     // in use, the file's with this run's switches over them
    Settings in_file;                      // as settings.txt has them; a change made while playing is saved into them
    std::filesystem::path settings_file;
    bool show_controller = false;          // shows in the window title what the game reads from the controller
    std::string presses;                   // button presses for checking the game without playing
    std::filesystem::path trace;           // where to write the demo trace
    bool no_sound = false;                 // no sound device; voice clips go by with the game's frames
    std::filesystem::path mix_file;        // where to write the sound, mixed in the game's time with no sound device
    bool fast_forward = false;             // starts in fast forward (F5)
    bool log_speed = false;                // the frame rate and where a frame's time goes, in the log every 5 s
    int tour_slot = 0;                     // the save slot the game plays every area from by itself, 0 for none
    int tour_frames = 0;                   // game frames in each area
    int tour_first = 0;                    // the area it starts at, counted from 1
    bool story_tour = false;               // every area in each story state instead, from the chapters' saves
    int dump_at = -1;                      // the frame of a demo to write the drawing lists from
    int dump_at_pass = -1;                 // or of any frame, the times it comes before (-1 for only in a demo)
    int dump_memory_at = -1;               // the gameplay frame to save the memory dump at,
    int dump_memory_pass = 0;              // the times that frame comes before it
    int watch_seed_first = 10248;          // the demo frames whose random draws the trace names
    int watch_seed_last = 10272;
    std::filesystem::path screenshot;      // after the screenshot the caller asked the renderer for, this many more of
    int more_screenshots = 0;              // the frames that follow it, saved next to it as NAME-1.png, NAME-2.png, ...
    // Draws with another renderer from now on, after compiling its shaders under a progress bar
    std::function<void(Renderer wanted)> change_renderer;
    // Compiles every shader again and makes the drawing pipelines from nothing, under a progress bar
    std::function<void()> reset_shaders;
    // Makes a lost graphics device again, keeping the compiled shaders and pipelines
    std::function<void()> remake_device;
};

// Plays until the player closes the window or the game quits; false when the game can't start (`error` says why)
bool run_game(SDL_Window* window, VulkanRenderer& renderer, const game_data::Discs& discs, GameOptions& options,
              std::string& error);
