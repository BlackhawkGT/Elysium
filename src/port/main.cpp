// Makes sure the game's data has been imported from the player's disc, then plays the game.
// Builds without the game code draw a test image with PS1 drawing commands instead.
//
//   Elysium [switches]
// A switch overrides its setting in settings.txt for one run.
//   --data FOLDER          where the imported data lives (by default the data folder next to the program)
//   --scale N              draw at N times the PS1's resolution (by default the scale the resolution gives)
//   --windowed             start in a window (Alt+Enter switches while playing)
//   --renderer NAME        render with vulkan-1.2, vulkan-1.3 or vulkan-1.4
//   --show-controller      shows in the window title what the game would read from the controller
//   --no-debug-window      F3 doesn't show the debug window
//   --ps1-aspect           the PS1's 4:3 (widescreen off)
//   --ps1-vertices         3D corners on the PS1's whole pixels (precise-3d off)
//   --ps1-textures         textures without perspective, and parts of the frame drawn again at the PS1's resolution
//                          (straight-textures off)
//   --ps1-order            the 3D in the PS1's drawing order, without a depth test (depth-buffer off)
//   --ps1-distance         the PS1's view distance and detail levels (far-view off)
//   --ps1-fog              the PS1's fog in steps of a whole polygon or model (smooth-fog off)
//   --ps1-rings            rings and round glows in the game's 64 steps around (sharper-effects off)
//   --ps1-colors           colors cut off to whole levels as the PS1 cuts them (precise-colors off)
//   --ps1-letters          the text in the game's own glyphs (sharp-letters off)
//   --ps1-framerate        the game's own 30 FPS on screen, without frames between game frames
//   --underwater-30fps     30 FPS underwater, as in the PSP version (the PS1 drops to 20 there)
//   --psp-prices           the PSP version's weapon upgrade prices
//   --screenshot FILE [N]  saves the Nth frame (default 90) to a PNG file and quits
//   --more-screenshots N   with --screenshot, also saves the N frames after it (NAME-1.png, ...)
//   --press BUTTON@N,...   presses a button in the game's frame N
//   --trace FILE [use-settings] writes MegaMan, the other characters, the camera and the random seeds in each
//                          gameplay frame, for comparing with the PS1 or another build. It plays with the PS1's
//                          settings (4:3, 30 FPS, the PS1's graphics and view distance, no PSP changes and no bug
//                          fixes), or with use-settings those of settings.txt and the other switches
//   --dump-at FRAME[#N]    writes the drawing lists of a demo from its frame FRAME on (the game's frame counter);
//                          with #N, of any frame FRAME, its N+1th time
//   --dump-memory-at FRAME[#N] saves the program's memory at the gameplay frame FRAME (with #N, its N+1th time) to
//                          elysium-memory-at-FRAME.dmp (FRAME-N.dmp) next to the program
//   --watch-seed FIRST[-LAST] with --trace, notes every write of the game's random seed in those demo frames, with
//                          the function and 3 of its callers (10248-10272 without it), on Windows only
//   --no-sound             plays without a sound device; voice clips go by with the game's frames
//   --write-mix FILE       plays without a sound device and writes the mix, made in the game's time, to FILE as
//                          16-bit stereo at 44100 Hz with no header
//   --fast-forward         starts in fast forward (F5); with --trace each frame is still drawn, only without waiting
//   --log-speed            writes the frame rate and where a frame's time goes into the log every 5 seconds
//   --tour SLOT[:FRAMES[:FIRST]] loads that save and warps into every area, FRAMES game frames in each
//   --story-tour FRAMES[:FIRST] shows every area in each of its story states, from the saves of each chapter
#include "app/launcher.h"
#include "app/progress_screen.h"
#include "game_platform/game_loop.h"
#include "input/controller.h"
#include "platform/built_in_files.h"
#include "platform/data_folder.h"
#include "platform/log_file.h"
#include "platform/portable_math.h"
#include "platform/program_folder.h"
#include "platform/settings.h"
#include "platform/utf8_path.h"
#include "renderer/display.h"
#include "renderer/shaders.h"
#include "renderer/vulkan_renderer.h"
#if ELYSIUM_WITH_GAME
#include "game_platform/debug/crash_report.h"
#include "game_platform/files/game_data.h"
#endif

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

#if !ELYSIUM_WITH_GAME
void draw_test_image(GameRenderer& renderer, float seconds, bool first_frame)
{
    if (first_frame) {
        std::vector<uint16_t> checkers(16 * 16);
        for (int i = 0; i < 16 * 16; ++i) {
            checkers[size_t(i)] = ((i / 16 / 4 + i % 16 / 4) & 1) ? 0x7FFF : 0x001F;
        }
        renderer.upload({640, 0, 16, 16}, checkers.data());
    }
    renderer::List list;
    const renderer::Rect frame{0, 0, renderer::kFrameWidth, renderer::kFrameHeight};
    list.frame(frame, 1, 1);
    list.area(frame);
    list.clear(frame, 0x402010);  // dark blue (red is the low byte)
    renderer::Shape triangle;  // red, green and blue at its corners, turning
    const float angle = seconds * 0.8f;
    for (int k = 0; k < 3; ++k) {
        const float a = angle + float(k) * 2.0944f;
        triangle.corners[k].x = float(int(160 + 90 * portable_math::cos(a)));
        triangle.corners[k].y = float(int(120 + 90 * portable_math::sin(a)));
        triangle.corners[k].color = 0xFFu << (8 * k);
    }
    triangle.depth.whole_pixels = true;
    list.shape(triangle);
    renderer::Shape sprite;  // the checkers from the 15-bit texture page at x 640
    sprite.kind = renderer::ShapeKind::kSprite;
    sprite.corner_count = 1;
    sprite.texture = renderer::Texture::kAsItIs;
    sprite.page = 10 | 2 << 7;
    sprite.width = sprite.height = 16;
    sprite.corners[0] = {16, 16, 1, 0x808080};
    list.shape(sprite);
    renderer::Shape tile = sprite;  // a brighter, see-through rectangle added to what lies under it
    tile.texture = renderer::Texture::kNone;
    tile.blend = 2;
    tile.width = 60;
    tile.height = 40;
    tile.corners[0] = {240, 170, 1, 0x404040};
    list.shape(tile);
    renderer.draw(list);
}
#endif

void show_error(SDL_Window* window, const std::string& message)
{
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "%s", message.c_str());
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Elysium", message.c_str(), window);
}

// Compiles the shaders a renderer doesn't have yet, the game's and a mod's, under a progress bar ending in `last`
bool generate_shaders(SDL_Window* window, VulkanRenderer& renderer, Renderer wanted, const ProgressStep& last,
                      std::string& error)
{
    const shaders::Target target = VulkanDevice::shader_target(wanted);
    std::vector<ProgressStep> steps;
    for (const shaders::Shader& shader : shaders::left_to_compile(target)) {
        steps.push_back(
            [shader, target](std::string& step_error) { return shaders::compile(shader, target, step_error); });
    }
    if (steps.empty()) {
        return last(error);
    }
    steps.push_back(last);
    return run_with_progress(window, renderer, "Generating Shaders", steps, error);
}

bool prepare_game(SDL_Window* window, VulkanRenderer& renderer, std::string& error)
{
    return generate_shaders(window, renderer, renderer.renderer(),
                            [&renderer](std::string& step_error) { return renderer.prepare_game(step_error); }, error);
}

#if ELYSIUM_WITH_GAME
// With `again` the device is made again at the same version; the one in use stays when the other can't be made
void change_renderer(SDL_Window* window, VulkanRenderer& renderer, Renderer wanted, bool again)
{
    bool lost = false;
    const ProgressStep change = [&](std::string& step_error) {
        lost = !(again ? renderer.remake_device(step_error) : renderer.set_renderer(wanted, step_error));
        return !lost;
    };
    std::string error;
    if (generate_shaders(window, renderer, wanted, change, error)) {
        return;
    }
    if (lost || (renderer.device_lost() && !error.empty())) {
        // No device could be made again, so nothing can be drawn any more
        show_error(window, "Vulkan could not start: " + error);
        finish_log_files();
        std::_Exit(1);
    }
    if (error.empty()) {
        // The progress bar took the window's closing, which the game still has to see
        SDL_Event quit{};
        quit.type = SDL_EVENT_QUIT;
        SDL_PushEvent(&quit);
    } else {
        SDL_Log("%s isn't used: %s", renderer_name(wanted), error.c_str());
    }
}

void reset_shaders(SDL_Window* window, VulkanRenderer& renderer)
{
    renderer.wait_for_drawing();
    shaders::forget_compiled();
    renderer.forget_pipeline_cache();
    change_renderer(window, renderer, renderer.renderer(), true);
}
#endif

// The window is hidden first, while still fullscreen, since SDL takes a window out of fullscreen before destroying it
void close_window(SDL_Window* window, VulkanRenderer& renderer)
{
    renderer.wait_for_drawing();
    SDL_HideWindow(window);
    renderer.shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
}

// The file is written again so new settings show up, unless it has a mistake
void load_settings(GameOptions& options)
{
    options.settings_file = utf8_path(program_folder()) / "settings.txt";
    std::string problems;
    options.in_file.load(options.settings_file, problems);
    if (!problems.empty()) {
        SDL_Log("%s", problems.c_str());
    } else if (!options.in_file.save(options.settings_file)) {
        SDL_Log("settings.txt can't be written");
    }
    options.settings = options.in_file;
}

struct SettingSwitch {
    const char* name;
    bool Settings::*setting;
    bool on;
};
constexpr SettingSwitch kSettingSwitches[] = {
    {"--no-debug-window", &Settings::debug_window, false},
    {"--ps1-aspect", &Settings::widescreen, false},
    {"--ps1-vertices", &Settings::precise_3d, false},
    {"--ps1-textures", &Settings::straight_textures, false},
    {"--ps1-order", &Settings::depth_buffer, false},
    {"--ps1-distance", &Settings::far_view, false},
    {"--ps1-fog", &Settings::smooth_fog, false},
    {"--ps1-rings", &Settings::sharper_effects, false},
    {"--ps1-colors", &Settings::precise_colors, false},
    {"--ps1-letters", &Settings::sharp_letters, false},
    {"--underwater-30fps", &Settings::underwater_30fps, true},
    {"--psp-prices", &Settings::psp_prices, true},
};

void read_frame(const char* text, int& frame, int& pass)
{
    frame = std::atoi(text);
    if (const char* hash = std::strchr(text, '#')) {
        pass = std::atoi(hash + 1);
    }
}

void read_switches(int argc, char** argv, GameOptions& options, int& screenshot_frame)
{
    Settings& settings = options.settings;
    bool use_settings = false;
    for (int i = 1; i < argc; ++i) {
        auto is = [&](const char* name) { return !std::strcmp(argv[i], name); };
        auto takes = [&](const char* name) { return is(name) && i + 1 < argc; };
        if (takes("--data")) {
            options.data_root = utf8_path(argv[++i]);
        } else if (takes("--scale")) {
            settings.scale = std::atoi(argv[++i]);
        } else if (takes("--screenshot")) {
            options.screenshot = utf8_path(argv[++i]);
            if (i + 1 < argc && std::atoi(argv[i + 1]) > 0) {
                screenshot_frame = std::atoi(argv[++i]);
            }
        } else if (takes("--more-screenshots")) {
            options.more_screenshots = std::atoi(argv[++i]);
        } else if (is("--windowed")) {
            settings.display = Display::kWindowed;
        } else if (takes("--renderer")) {
            if (!read_renderer(argv[++i], settings.renderer)) {
                SDL_Log("--renderer takes vulkan-1.2, vulkan-1.3 or vulkan-1.4, not %s", argv[i]);
            }
        } else if (is("--show-controller")) {
            options.show_controller = true;
        } else if (is("--ps1-framerate")) {
            settings.framerate = 30;
        } else if (takes("--press")) {
            options.presses = argv[++i];
        } else if (takes("--trace")) {
            options.trace = utf8_path(argv[++i]);
            if (i + 1 < argc && !std::strcmp(argv[i + 1], "use-settings")) {
                use_settings = true;
                ++i;
            }
        } else if (takes("--dump-at")) {
            read_frame(argv[++i], options.dump_at, options.dump_at_pass);
        } else if (takes("--dump-memory-at")) {
            read_frame(argv[++i], options.dump_memory_at, options.dump_memory_pass);
        } else if (takes("--watch-seed")) {
            const char* frames = argv[++i];
            options.watch_seed_first = options.watch_seed_last = std::atoi(frames);
            if (const char* last = std::strchr(frames, '-')) {
                options.watch_seed_last = std::atoi(last + 1);
            }
        } else if (is("--no-sound")) {
            options.no_sound = true;
        } else if (takes("--write-mix")) {
            options.mix_file = utf8_path(argv[++i]);
        } else if (is("--fast-forward")) {
            options.fast_forward = true;
        } else if (is("--log-speed")) {
            options.log_speed = true;
        } else if (takes("--tour")) {
            const char* tour = argv[++i];
            options.tour_slot = std::atoi(tour);
            if (const char* frames = std::strchr(tour, ':')) {
                options.tour_frames = std::atoi(frames + 1);
                if (const char* first = std::strchr(frames + 1, ':')) {
                    options.tour_first = std::atoi(first + 1);
                }
            }
        } else if (takes("--story-tour")) {
            const char* tour = argv[++i];
            options.story_tour = true;
            options.tour_frames = std::atoi(tour);
            if (const char* first = std::strchr(tour, ':')) {
                options.tour_first = std::atoi(first + 1);
            }
        } else {
            for (const SettingSwitch& setting_switch : kSettingSwitches) {
                if (is(setting_switch.name)) {
                    settings.*setting_switch.setting = setting_switch.on;
                }
            }
        }
    }
    if (!options.trace.empty() && !use_settings) {
        settings.widescreen = false;
        settings.framerate = 30;
        settings.set_graphics(false);
        settings.underwater_30fps = false;
        settings.psp_prices = false;
        settings.bug_fixes = false;
    }
    options.saves = options.data_root.parent_path() / "saves";
}

// Shown once it has its mode, so the first swapchain is made for the window's own size
SDL_Window* open_window(const Settings& settings)
{
    int window_width = 1280, window_height = 960;
    if (const SDL_DisplayMode* mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay())) {
        window_height = mode->h * 2 / 3;
        window_width = settings.widescreen ? mode->w * 2 / 3 : window_height * 4 / 3;
    }
    SDL_WindowFlags window_flags = SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN;
#if defined(__APPLE__)
    // macOS doesn't look in the program's folder for MoltenVK; Windows and Linux use the graphics driver's Vulkan
    if (const std::string folder = program_folder(); !folder.empty()) {
        const std::string molten_vk = folder + "libMoltenVK.dylib";
        if (SDL_GetPathInfo(molten_vk.c_str(), nullptr)) {
            SDL_SetHint(SDL_HINT_VULKAN_LIBRARY, molten_vk.c_str());
        }
    }
    window_flags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;
#endif
    SDL_Window* window = SDL_CreateWindow("Elysium", window_width, window_height, window_flags);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not create the window: %s", SDL_GetError());
        return nullptr;
    }
#ifndef _WIN32
    // Windows gives the window the program file's icon, at each of its sizes
    if (const std::span<const uint8_t> file = built_in_files::find("icon/icon.png"); !file.empty()) {
        if (SDL_Surface* icon = SDL_LoadPNG_IO(SDL_IOFromConstMem(file.data(), file.size()), true)) {
            SDL_SetWindowIcon(window, icon);
            SDL_DestroySurface(icon);
        }
    }
#endif
    show_window(window, settings);
    SDL_ShowWindow(window);
    SDL_SyncWindow(window);
    return window;
}

#if ELYSIUM_WITH_GAME
// False when the game can't start, after saying why
bool play_game(SDL_Window* window, VulkanRenderer& renderer, GameOptions& options)
{
    DataFolder english_disc, japanese_disc;
    game_data::Discs discs;
    std::string english_error, japanese_error;
    if (english_disc.open(options.data_root, Region::Us, english_error)) {
        discs.english = &english_disc;
    }
    if (japanese_disc.open(options.data_root, Region::Japan, japanese_error)) {
        discs.japanese = &japanese_disc;
    }
    if (!discs.english && !discs.japanese) {
        show_error(window, english_error);
        return false;
    }
    options.change_renderer = [window, &renderer](Renderer wanted) {
        change_renderer(window, renderer, wanted, false);
    };
    options.reset_shaders = [window, &renderer] { reset_shaders(window, renderer); };
    options.remake_device = [window, &renderer] { change_renderer(window, renderer, renderer.renderer(), true); };
    std::string error;
    if (!run_game(window, renderer, discs, options, error)) {
        show_error(window, error);
        return false;
    }
    return true;
}
#else
void show_test_image(SDL_Window* window, VulkanRenderer& renderer, GameOptions& options)
{
    input::SdlInputSource input_source;
    input::Controller controller(input_source);
    const Uint64 started = SDL_GetTicks();
    bool first_frame = true;
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            input_source.handle_event(event);
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_RETURN &&
                       (event.key.mod & SDL_KMOD_ALT)) {
                Settings& settings = options.settings;
                settings.display = settings.display == Display::kWindowed ? Display::kBorderless : Display::kWindowed;
                show_window(window, settings);
            } else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                renderer.request_resize();
            }
        }
        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED) {
            SDL_WaitEvent(nullptr);
            continue;
        }
        if (options.show_controller) {
            input::show_controller_in_title(window, controller);
        }
        draw_test_image(renderer.game(), float(SDL_GetTicks() - started) / 1000.0f, first_frame);
        first_frame = false;
        renderer.present();
        if (renderer.screenshot_done()) {
            running = false;
        }
    }
}
#endif

}  // namespace

int main(int argc, char** argv)
{
#if ELYSIUM_WITH_GAME
    if (argc > 1 && !std::strcmp(argv[1], "--write-dump")) {
        return write_dump_of_other_run(argc - 2, argv + 2);
    }
#endif
    // The logs' threads write what is left before the program ends, however it returns
    struct LogsFinished {
        ~LogsFinished() { finish_log_files(); }
    } logs_finished;
    GameOptions options;
    options.data_root = default_data_root();
    load_settings(options);
    int screenshot_frame = 90;
    read_switches(argc, argv, options, screenshot_frame);

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not start SDL: %s", SDL_GetError());
        return 1;
    }
    SDL_Window* window = open_window(options.settings);
    if (!window) {
        return 1;
    }
    VulkanRenderer renderer;
    renderer.set_vsync(options.settings.vsync);
    std::string error;
    int scale_x = 1, scale_y = 1;
    draw_scales(window, options.settings, scale_x, scale_y);
    if (!renderer.init(window, options.settings.renderer, scale_x, scale_y, error)) {
        show_error(window, "Vulkan could not start: " + error);
        close_window(window, renderer);
        return 1;
    }
    if (!options.screenshot.empty()) {
        renderer.request_screenshot(options.screenshot, screenshot_frame);
    }

    std::string data_problem;
    const bool have_data = DataFolder::is_imported(options.data_root, Region::Us, &data_problem) ||
                           DataFolder::is_imported(options.data_root, Region::Japan, &data_problem);
    if (!have_data && run_launcher(window, renderer, options.data_root, data_problem) == LauncherResult::Quit) {
        close_window(window, renderer);
        return 0;
    }
    // Without an error, the window was closed while the shaders were made
    if (!prepare_game(window, renderer, error)) {
        if (!error.empty()) {
            show_error(window, "Vulkan could not start: " + error);
        }
        close_window(window, renderer);
        return error.empty() ? 0 : 1;
    }
#if ELYSIUM_WITH_GAME
    const int exit_code = play_game(window, renderer, options) ? 0 : 1;
#else
    show_test_image(window, renderer, options);
    const int exit_code = 0;
#endif
    close_window(window, renderer);
    return exit_code;
}
