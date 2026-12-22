#include "game_platform/game_loop.h"

#include "game_platform/debug/crash_report.h"
#include "game_platform/debug/debug_window.h"
#include "game_platform/debug/drawing_report.h"
#include "game_platform/files/game_data.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/game_frame.h"
#include "game_platform/files/game_import.h"
#include "game_platform/files/save_cards.h"
#include "game_platform/game_input.h"
#include "game_platform/sound/game_music.h"
#include "game_platform/sound/game_sound.h"
#include "ps1_library/sound_library.h"
#include "game_platform/text/game_text.h"
#include "game_platform/text/message_text.h"
#include "game_platform/screens/options_page.h"
#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/debug/spawn_menu.h"
#include "game_platform/text/subtitles.h"
#include "game_platform/debug/tour.h"
#include "game_platform/trace/trace.h"
#include "game_platform/debug/warp_menu.h"
#include "audio/audio_output.h"
#include "audio/sound_requests.h"
#include "audio/music.h"
#include "audio/mixer.h"
#include "input/controller.h"
#include "platform/data_folder.h"
#include "platform/file_writing.h"
#include "platform/log_file.h"
#include "platform/program_folder.h"
#include "platform/settings.h"
#include "psp/psp_options.h"
#include "renderer/display.h"
#include "renderer/vulkan_renderer.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <utility>
#include <vector>

#include "game_platform/game_objects.h"
#include "game_platform/text/text_tables.h"

extern "C" {
int g_groundDetail;  // every tile near the camera with its quarter textures
#include "message_window.h"
#include "message_flags.h"
#include "game_globals.h"
#include "controller.h"
#include "message_data.h"
#include "audio_voice_parameters.h"
}

namespace {

// Puts the settings the game and its drawing read in use, with the PS1's look where an improvement is off
void use_settings(const Settings& settings)
{
    game_display::set_original_look(!settings.precise_3d, !settings.straight_textures, !settings.depth_buffer,
                               !settings.smooth_fog, !settings.sharper_effects, !settings.precise_colors);
    g_fartherView = settings.far_view ? 1 : 0;
    g_groundDetail = settings.ground_detail ? 1 : 0;
    g_underwaterAt30 = settings.underwater_30fps ? 1 : 0;
    g_fixOriginalBugs = settings.bug_fixes ? 1 : 0;
    sound_library::set_voices_setting(settings.voice_volume * 127 / 100);
    subtitles::use(settings.subtitles);
    message_text::use_sharp_letters(settings.sharp_letters);
}

// While fast forwarding, how long game frames run between two frames
constexpr Uint64 kFastForwardTime = 20'000'000;

// How far behind its schedule the loop falls before it carries on from now
constexpr Uint64 kFarBehind = 200'000'000;

// How long the screen the window is on shows a frame, in nanoseconds; 0 when it doesn't say
double refresh_of(SDL_Window* window)
{
    const SDL_DisplayMode* mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window));
    return mode && mode->refresh_rate > 0 ? 1e9 / double(mode->refresh_rate) : 0.0;
}

// The time a frame shows the game at. It goes up by whole screen refreshes, drawn toward the clock, since the loop
// wakes a millisecond or so early or late.
double frame_time(double now, double refresh, double& last)
{
    if (refresh <= 0 || last <= 0) {
        return last = now;
    }
    const double refreshes = std::max(1.0, std::round((now - last) / refresh));
    const double time = last + refreshes * refresh;
    const double off = now - time;
    return last = std::abs(off) > refresh ? now : time + off / 16;
}

// Each game frame lasts as many of the PS1's screen refreshes as the game sets (2 at 30 FPS)
Uint64 game_frame_ns()
{
    return Uint64(game_frame_length() * 1e9 / GAME_REFRESH_RATE);
}

void log_failed_write(const std::string& why)
{
    SDL_Log("%s", why.c_str());
}

void start_debug_menus()
{
    warp_menu::load(program_folder() + "elysium-warp-spots.txt");
    spawn_menu::turn_on();
}

class GameLoop {
public:
    GameLoop(SDL_Window* window, VulkanRenderer& renderer, GameOptions& options, input::SdlInputSource& input_source,
             input::Controller& controller);
    GameLoop(const GameLoop&) = delete;
    GameLoop& operator=(const GameLoop&) = delete;
    void run();

private:
    void use_languages();
    void start_sound();
    void set_fast_forward(bool on);
    // The staff roll's song stays where it is while the game's time doesn't run
    void hold_song(bool held);
    void fit_to_window();
    void draw_at_scale();
    void pace_frames();
    void connect_options_page();
    void put_in_use();
    // Saved without what this run's switches changed
    void settings_changed();
    void load_controls();
    // True when the window changed size
    bool take_events();
    bool take_event(const SDL_Event& event);
    void take_mouse(const SDL_Event& event);
    void take_key(const SDL_KeyboardEvent& key);
    void write_reports();
    void hold_mouse();
    void run_frame(bool finish);
    void mix_in_game_time();
    void take_setting_changes();
    void carry_on_if_far_behind(Uint64 now);
    void draw_between_frames(bool game_waits);
    void run_after_showing(bool game_waits);
    bool next_screenshot();

    SDL_Window* const window_;
    VulkanRenderer& renderer_;
    GameOptions& options_;
    Settings& settings_;
    input::SdlInputSource& input_source_;
    input::Controller& controller_;
    Language text_in_use_{}, voices_in_use_{}, maps_in_use_{};

    audio::Mixer mixer_;
    music::Music music_{mixer_, CalculateSoundNotePitch};
    audio::SoundRequests sound_requests_;
    audio::SampleStore samples_;
    audio::AudioOutput output_{sound_requests_, music_, mixer_};
    // Mixed in the game's time and written as 16-bit stereo at 44100 Hz, with no header
    std::FILE* mix_file_ = nullptr;
    std::vector<int16_t> mix_;
    bool without_device_ = false;
    bool fast_forward_ = false;
    double silent_frames_ = 0;  // sample frames owed to the mixer, as play_silently makes them
    bool song_held_ = false;

    const double ticks_per_ms_ = double(SDL_GetPerformanceFrequency()) / 1000.0;
    Uint64 next_game_frame_ = 0;
    // Frames between the game's frames show its 3D partway between the last two game frames. The tools that count the
    // game's frames, and a frame rate of 30 or less, show one frame a game frame.
    bool frames_between_ = false;
    // Without vsync a frame's time is the clock's, and without a frame rate of its own the loop waits for the
    // screen's refresh rate (60 if it doesn't say).
    double refresh_ns_ = 0, last_frame_ = 0;
    Uint64 frame_period_ = 0, next_frame_ = 0;
    Uint64 game_frame_start_ = 0, game_frame_length_ = 1;
    bool resized_ = false;  // the window changed size, and is drawn at its new size on the first frame it keeps it
    bool running_ = true;
    Uint64 before_update_ = 0, after_sound_ = 0;
    bool ran_game_frame_ = false;

    Settings in_use_;
    Display fullscreen_;
    FileWriter settings_writer_;
    std::filesystem::path controls_file_;
    FileWriter controls_writer_;
    int f11_presses_ = 0;
    int screenshots_taken_ = 0;
};

GameLoop::GameLoop(SDL_Window* window, VulkanRenderer& renderer, GameOptions& options,
                   input::SdlInputSource& input_source, input::Controller& controller)
    : window_(window),
      renderer_(renderer),
      options_(options),
      settings_(options.settings),
      input_source_(input_source),
      controller_(controller),
      in_use_(options.settings),
      fullscreen_(options.settings.display == Display::kWindowed ? Display::kBorderless : options.settings.display),
      settings_writer_(options.settings_file, log_failed_write),
      controls_file_(options.settings_file.parent_path() / "controls.txt"),
      controls_writer_(controls_file_, log_failed_write)
{
    use_languages();
    game_input::connect(controller_);
    debug_window::log_speed(options_.log_speed);
    start_sound();
    if (options_.fast_forward) {
        set_fast_forward(true);
    }
    fit_to_window();
    draw_at_scale();
    if (settings_.psp_prices) {
        UsePspUpgradePrices();
    }
    trace::start(options_);
    if (options_.story_tour) {
        StoryTourStart(options_.tour_frames, options_.tour_first);
    } else if (options_.tour_slot > 0) {
        TourStart(options_.tour_slot, options_.tour_frames, options_.tour_first);
    }
    game_start();
    if (settings_.debug_window) {
        start_debug_menus();
    }
    next_game_frame_ = game_frame_start_ = SDL_GetTicksNS();
    pace_frames();
    subtitles::load();
    use_settings(settings_);
    load_controls();
    connect_options_page();
    game_import::connect(window_, options_.data_root);
    save_cards::connect(window_);
    SDL_SetHint(SDL_HINT_MOUSE_RELATIVE_CURSOR_VISIBLE, "1");  // hiding the pointer can hold up the screen
}

void GameLoop::run()
{
    Uint64 last_draw = SDL_GetPerformanceCounter();
    while (running_ && !game_quit_requested()) {
        const bool resizing = take_events();
        if (running_ && renderer_.device_lost() && options_.remake_device) {
            SDL_Log("Making the graphics device again");
            options_.remake_device();
        }
        game_input::send_vibration();
        hold_mouse();
        if (game_input::take_controls_changed()) {
            controls_writer_.save(controller_.controls_text());
        }
        if (SDL_GetWindowFlags(window_) & SDL_WINDOW_MINIMIZED) {
            hold_song(true);
            SDL_WaitEvent(nullptr);  // the game stands still until the window comes back
            next_game_frame_ = SDL_GetTicksNS();
            continue;
        }
        if (resized_ && !resizing) {
            resized_ = false;
            draw_at_scale();
        }
        if (options_.show_controller) {
            input::show_controller_in_title(window_, controller_);
        }

        const Uint64 before_draw = SDL_GetPerformanceCounter();
        before_update_ = after_sound_ = before_draw;
        ran_game_frame_ = false;
        const bool game_waits = warp_menu::holds_game() || spawn_menu::holds_game();
        hold_song(game_waits);
        if (frames_between_) {
            draw_between_frames(game_waits);
        } else {
            game_draw();
        }
        debug_window::draw(renderer_);
        warp_menu::draw(renderer_);
        spawn_menu::draw(renderer_);
        renderer_.present();
        if (renderer_.screenshot_done() && !next_screenshot()) {
            break;
        }
        run_after_showing(game_waits);
        const double game_ms = double(after_sound_ - before_update_) / ticks_per_ms_;
        game_display::note_rendering_time(renderer_.rendering_ms());
        debug_window::note_frame({double(before_draw - last_draw) / ticks_per_ms_, game_ms, renderer_.showing_ms(),
                                  renderer_.waited_ms(), ran_game_frame_});
        last_draw = before_draw;
        sound_library::send();
    }
    game_import::stop();
    game_sound::disconnect();
    close_log_file(mix_file_);
    drawing_report::finish();
    trace::finish();
}

void GameLoop::use_languages()
{
    const std::vector<text_tables::OpenBox> boxes = text_tables::remember_boxes();
    game_data::use_languages(settings_.text, settings_.voices, settings_.maps);
    text_tables::use(game_data::text_language() == Language::kEnglish);
    // The Japanese version starts with furigana on; the US version never shows them
    g_gameplayState.messageRubyEnabled = game_data::text_language() == Language::kJapanese ? 1 : 0;
    text_tables::reopen_boxes(boxes);
    text_in_use_ = settings_.text;
    voices_in_use_ = settings_.voices;
    maps_in_use_ = settings_.maps;
}

void GameLoop::start_sound()
{
    game_sound::connect(sound_requests_);
    sound_library::connect(&sound_requests_, &samples_, &mixer_);
    game_music::connect(&sound_requests_, &samples_);
    mix_file_ = options_.mix_file.empty() ? nullptr : open_log_file(options_.mix_file.string());
    if (!options_.mix_file.empty() && !mix_file_) {
        SDL_Log("The mix can't be written to %s", options_.mix_file.string().c_str());
    }
    without_device_ = options_.no_sound || mix_file_;
    std::string audio_error;
    if (options_.no_sound) {
        SDL_Log("No sound: Elysium --no-sound");
    } else if (mix_file_) {
        SDL_Log("No sound: the mix goes to %s", options_.mix_file.string().c_str());
    } else if (!output_.open(audio_error)) {
        SDL_Log("No sound: %s", audio_error.c_str());
        without_device_ = true;
    }
}

void GameLoop::set_fast_forward(bool on)
{
    fast_forward_ = on;
    // The mix written to a file keeps its sound
    const bool silent = on && !mix_file_;
    sound_requests_.set_main_volume(silent ? 0 : 16383, silent ? 0 : 16383);
    output_.hold(on);
}

void GameLoop::hold_song(bool held)
{
    if (held != song_held_) {
        song_held_ = held;
        sound_requests_.hold_songs(held);
        sound_library::send();
    }
}

void GameLoop::fit_to_window()
{
    int width = 0, height = 0;
    SDL_GetWindowSizeInPixels(window_, &width, &height);
    const bool wide = settings_.widescreen && height > 0;
    game_display::set_screen_shape(wide ? width : 4, wide ? height : 3);
}

void GameLoop::draw_at_scale()
{
    int scale_x = 1, scale_y = 1;
    draw_scales(window_, settings_, scale_x, scale_y);
    std::string problem;
    if (!renderer_.game().set_scale(scale_x, scale_y, problem)) {
        SDL_Log("Can't draw at %d x %d times the PS1's resolution: %s", scale_x, scale_y, problem.c_str());
    }
}

void GameLoop::pace_frames()
{
    frames_between_ = (settings_.framerate <= 0 || settings_.framerate > 30) && options_.trace.empty() &&
                      !trace::drawing_report_due() && options_.screenshot.empty();
    game_display::set_frames_between(frames_between_);
    const double screen_refresh = refresh_of(window_);
    refresh_ns_ = settings_.vsync ? screen_refresh : 0.0;
    frame_period_ = settings_.framerate > 0 ? 1'000'000'000ull / Uint64(std::min(settings_.framerate, 1000))
                    : settings_.vsync       ? 0
                                            : Uint64(screen_refresh > 0 ? screen_refresh : 1e9 / 60);
    next_frame_ = SDL_GetTicksNS();
}

void GameLoop::connect_options_page()
{
    options_page::connect(settings_, screen_resolutions(window_), screen_resolution(window_),
                          renderer_.newest_renderer());
}

void GameLoop::put_in_use()
{
    const Settings before = in_use_;
    in_use_ = settings_;
    const bool resolution = settings_.width != before.width || settings_.height != before.height;
    if (settings_.display != before.display || (settings_.display == Display::kFullscreen && resolution)) {
        show_window(window_, settings_);
        renderer_.request_resize();
    }
    fullscreen_ = settings_.display == Display::kWindowed ? fullscreen_ : settings_.display;
    if (settings_.renderer != before.renderer && options_.change_renderer) {
        const Renderer wanted = std::min(settings_.renderer, renderer_.newest_renderer());
        options_.change_renderer(wanted);
        if (renderer_.renderer() != wanted) {
            // It couldn't be made, so the setting goes back to the one in use
            settings_.renderer = in_use_.renderer = options_.in_file.renderer = renderer_.renderer();
        }
    }
    renderer_.set_vsync(settings_.vsync);
    fit_to_window();
    draw_at_scale();
    pace_frames();
    use_settings(settings_);
    if (settings_.psp_prices != before.psp_prices) {
        settings_.psp_prices ? UsePspUpgradePrices() : UseOriginalUpgradePrices();
    }
    if (settings_.debug_window && !before.debug_window) {
        start_debug_menus();
    }
    while (!settings_.debug_window && debug_window::shown()) {
        debug_window::toggle();
    }
    if (!settings_.debug_window && !options_.fast_forward) {
        set_fast_forward(false);
    }
    if (!settings_.debug_window) {
        drawing_report::keep_recent(false);
    }
}

void GameLoop::settings_changed()
{
    options_.in_file.take_changes(in_use_, settings_);
    put_in_use();
    settings_writer_.save(options_.in_file.file_text());
}

void GameLoop::load_controls()
{
    if (std::error_code missing; std::filesystem::exists(controls_file_, missing)) {
        std::string controls_error;
        if (!controller_.load_controls(controls_file_, controls_error)) {
            SDL_Log("The controls file isn't used: %s", controls_error.c_str());
        }
    }
}

bool GameLoop::take_events()
{
    bool resizing = false;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (take_event(event)) {
            resizing = true;
        }
    }
    return resizing;
}

bool GameLoop::take_event(const SDL_Event& event)
{
    input_source_.handle_event(event);
    if ((event.type == SDL_EVENT_MOUSE_BUTTON_UP && event.button.button == SDL_BUTTON_LEFT) ||
        event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        game_input::release();
    }
    // While another window has the focus, the mouse passing over this one does nothing in the game or its menus
    const bool mouse_event = event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
                             event.type == SDL_EVENT_MOUSE_BUTTON_UP || event.type == SDL_EVENT_MOUSE_WHEEL;
    if (mouse_event && !(SDL_GetWindowFlags(window_) & SDL_WINDOW_INPUT_FOCUS)) {
        game_input::point(0, 0, false);
        return false;
    }
    if ((event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        game_input::used(input::Device::Keyboard);
    } else if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ||
               (event.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && std::abs(event.gaxis.value) > input::kPressedAmount)) {
        game_input::used(input::Device::Gamepad);
    }
    if (settings_.debug_window) {
        // One debug menu at a time
        const bool taken = spawn_menu::is_open()  ? spawn_menu::handle(event)
                           : warp_menu::is_open() ? warp_menu::handle(event)
                                                  : warp_menu::handle(event) || spawn_menu::handle(event);
        if (taken) {
            return false;
        }
    }
    if (event.type == SDL_EVENT_QUIT) {
        running_ = false;
    } else if (event.type == SDL_EVENT_MOUSE_MOTION || event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        take_mouse(event);
    } else if (event.type == SDL_EVENT_MOUSE_WHEEL) {
        game_input::scroll(event.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -event.wheel.integer_y
                                                                           : event.wheel.integer_y);
    } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        take_key(event.key);
    } else if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        renderer_.request_resize();
        fit_to_window();
        resized_ = true;
        return true;
    } else if (event.type == SDL_EVENT_WINDOW_DISPLAY_CHANGED) {
        pace_frames();
        connect_options_page();
        resized_ = true;
        return true;
    } else if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
        // Exclusive fullscreen gives the screen up while another window is in front, and a new swapchain takes it
        // back. Only then, since a new swapchain holds a borderless window's frame up for a second.
        if ((SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN) && SDL_GetWindowFullscreenMode(window_)) {
            renderer_.request_resize();
        }
    }
    return false;
}

void GameLoop::take_mouse(const SDL_Event& event)
{
    const bool motion = event.type == SDL_EVENT_MOUSE_MOTION;
    if (motion && SDL_GetWindowRelativeMouseMode(window_)) {
        game_input::move_mouse(event.motion.xrel, event.motion.yrel);
    }
    const float density = SDL_GetWindowPixelDensity(window_);
    const float window_x = (motion ? event.motion.x : event.button.x) * density;
    const float window_y = (motion ? event.motion.y : event.button.y) * density;
    float x = 0, y = 0;
    const bool over = renderer_.window_to_display(window_x, window_y, x, y);
    game_display::display_to_frame(x, y);
    game_input::point(x, y, over);
    if (!motion && event.button.button == SDL_BUTTON_LEFT) {
        game_input::click();
    } else if (!motion && event.button.button == SDL_BUTTON_RIGHT) {
        game_input::click_back();
    }
}

void GameLoop::take_key(const SDL_KeyboardEvent& key)
{
    if (key.key == SDLK_RETURN && (key.mod & SDL_KMOD_ALT)) {
        settings_.display = settings_.display == Display::kWindowed ? fullscreen_ : Display::kWindowed;
        settings_changed();
        return;
    }
    if (key.key == SDLK_F7) {
        using game_display::SceneShapes;
        const SceneShapes now = game_display::scene_shapes();
        const SceneShapes next = now == SceneShapes::kRemade ? SceneShapes::kGame
                                 : now == SceneShapes::kGame ? SceneShapes::kRemadeExact
                                                             : SceneShapes::kRemade;
        game_display::set_scene_shapes(next);
        SDL_Log("3D: %s", game_display::scene_shapes_name(next));
        return;
    }
    if (!settings_.debug_window) {
        return;
    }
    if (key.key == SDLK_F3) {
        debug_window::toggle();
    } else if (key.key == SDLK_F5) {
        set_fast_forward(!fast_forward_);
    } else if (key.key == SDLK_F8 && options_.reset_shaders) {
        options_.reset_shaders();
    } else if (key.key == SDLK_F10) {
        const bool keep = !drawing_report::keeping_recent();
        drawing_report::keep_recent(keep);
        SDL_Log("F11 %s the frames", keep ? "now keeps" : "no longer keeps");
    } else if (key.key == SDLK_F11) {
        write_reports();
    }
}

void GameLoop::write_reports()
{
    const std::string folder = program_folder(), number = std::to_string(++f11_presses_);
    game_display::write_drawing_report(folder + "elysium-drawing-report-" + number + ".txt", 30, true);
    game_display::write_drawing_calls(folder + "elysium-drawing-calls-" + number + ".txt");
    // Linux and macOS write no file here, since the system's core dump takes its place
    write_memory_dump(folder + "elysium-memory-" + number + ".dmp");
}

void GameLoop::hold_mouse()
{
    const bool focused = (SDL_GetWindowFlags(window_) & SDL_WINDOW_INPUT_FOCUS) != 0;
    const bool debug_menu = warp_menu::is_open() || spawn_menu::is_open();
    const bool held = game_input::mouse_held() && focused && !debug_menu;
    // In a scene or a door nothing takes the pointer, so it stays hidden there too
    game_input::blank_pointer(held || (focused && !debug_menu && game_input::pointer_unused()));
    if (held != SDL_GetWindowRelativeMouseMode(window_)) {
        if (!held && focused) {
            // The pointer comes back in the middle, where it stayed while held
            int width = 0, height = 0;
            SDL_GetWindowSize(window_, &width, &height);
            SDL_WarpMouseInWindow(window_, width / 2.0f, height / 2.0f);
        }
        SDL_SetWindowRelativeMouseMode(window_, held);
    }
}

void GameLoop::run_frame(bool finish)
{
    before_update_ = SDL_GetPerformanceCounter();
    game_update();
    game_input::pointer_frame_done();
    warp_menu::note_frame();
    sound_library::send();
    // The mixer then runs in the game's time, so the sounds started meanwhile play out unheard
    if (without_device_ || fast_forward_) {
        mix_in_game_time();
    }
    if (finish) {
        game_frame_finish();
    }
    after_sound_ = SDL_GetPerformanceCounter();
    ran_game_frame_ = true;
    take_setting_changes();
}

void GameLoop::mix_in_game_time()
{
    silent_frames_ += audio::kSampleRate * game_frame_length() / GAME_REFRESH_RATE;
    const int frames = int(silent_frames_);
    silent_frames_ -= frames;
    if (mix_file_) {
        // The voice reader is waited for, so every run writes the same samples
        game_sound::wait_for_voice_reader();
        mix_.resize(size_t(frames) * 2);
        output_.mix(mix_.data(), frames);
        std::fwrite(mix_.data(), sizeof(int16_t), mix_.size(), mix_file_);
    } else {
        output_.play_silently(frames);
    }
}

void GameLoop::take_setting_changes()
{
    if (options_page::take_changes()) {
        settings_changed();
    }
    save_cards::update();
    // A disc imported from the options page changes nothing that plays until its language is chosen
    if (game_import::update()) {
        const Language text = settings_.text, voices = settings_.voices, maps = settings_.maps;
        settings_.text = text_in_use_ = game_data::text_language();
        settings_.voices = voices_in_use_ = game_data::voice_language();
        settings_.maps = maps_in_use_ = game_data::map_language();
        if (settings_.text != text || settings_.voices != voices || settings_.maps != maps) {
            settings_changed();
        }
    }
    if (settings_.text != text_in_use_ || settings_.voices != voices_in_use_ || settings_.maps != maps_in_use_) {
        use_languages();
    }
}

void GameLoop::carry_on_if_far_behind(Uint64 now)
{
    if (now - next_game_frame_ > kFarBehind) {
        next_game_frame_ = now;
        sound_library::put_song_in_game_time();
    }
}

void GameLoop::draw_between_frames(bool game_waits)
{
    if (frame_period_ > 0) {
        const Uint64 early = SDL_GetTicksNS();
        if (next_frame_ > early) {
            SDL_DelayPrecise(next_frame_ - early);
        }
        const Uint64 now = SDL_GetTicksNS();
        // A late frame keeps the schedule, so the next ones start at once until the loop catches up
        next_frame_ = now > next_frame_ + kFarBehind ? now + frame_period_ : next_frame_ + frame_period_;
    }
    Uint64 now = SDL_GetTicksNS();
    if (game_waits) {
        next_game_frame_ = std::max(next_game_frame_, now);
    } else if (fast_forward_) {
        // As many of the game's frames as go in a moment, the frame showing the last of them
        const Uint64 until = now + kFastForwardTime;
        do {
            run_frame(true);
        } while (SDL_GetTicksNS() < until);
        game_frame_length_ = game_frame_ns();
        now = next_game_frame_ = SDL_GetTicksNS();
        game_frame_start_ = now - game_frame_length_;
    } else if (now >= next_game_frame_) {
        carry_on_if_far_behind(now);
        game_frame_start_ = next_game_frame_;
        game_draw_frame_end();
        run_frame(true);
        game_frame_length_ = game_frame_ns();
        next_game_frame_ += game_frame_length_;
        now = SDL_GetTicksNS();
    }
    const double shown = frame_time(double(now), refresh_ns_, last_frame_);
    game_draw_frame(float(std::clamp((shown - double(game_frame_start_)) / double(game_frame_length_), 0.0, 1.0)));
}

void GameLoop::run_after_showing(bool game_waits)
{
    if (frames_between_ || game_waits) {
        return;
    }
    // A trace notes the frame drawn for each game frame, so fast forward draws every one then
    const bool every_frame_drawn = !options_.trace.empty();
    if (fast_forward_ && !every_frame_drawn) {
        // The next frame finishes the last game frame run here, as it does a game frame run at the game's pace
        const Uint64 until = SDL_GetTicksNS() + kFastForwardTime;
        run_frame(false);
        while (SDL_GetTicksNS() < until) {
            game_frame_finish();
            run_frame(false);
        }
        next_game_frame_ = SDL_GetTicksNS();
        return;
    }
    next_game_frame_ += game_frame_ns();
    const Uint64 now = SDL_GetTicksNS();
    if (fast_forward_) {
        next_game_frame_ = now;
    } else if (next_game_frame_ > now) {
        SDL_DelayPrecise(next_game_frame_ - now);
    } else {
        carry_on_if_far_behind(now);
    }
    run_frame(false);
}

bool GameLoop::next_screenshot()
{
    if (options_.more_screenshots <= 0) {
        return false;
    }
    std::filesystem::path next = options_.screenshot;
    next.replace_filename(options_.screenshot.stem().string() + "-" + std::to_string(++screenshots_taken_) +
                          options_.screenshot.extension().string());
    renderer_.request_screenshot(next, 0);
    --options_.more_screenshots;
    return true;
}

}  // namespace

bool run_game(SDL_Window* window, VulkanRenderer& renderer, const game_data::Discs& discs, GameOptions& options,
              std::string& error)
{
    install_crash_report(!options.trace.empty() || options.tour_slot > 0 || options.story_tour);
    game_display::connect(renderer.game());
    game_text::connect(renderer.game());
    input::SdlInputSource input_source;
    input::Controller controller(input_source);
    game_data::connect(discs, renderer.game(), options.saves);
    for (const DataFolder* disc : {discs.english, discs.japanese}) {
        if (!disc) {
            continue;
        }
        text_tables::DiscTables tables;
        if (!text_tables::read(*disc, tables, error)) {
            error = "The text can't be read: " + error;
            return false;
        }
        text_tables::add(std::move(tables));
    }
    if (!game_input::add_presses(options.presses)) {
        error = "The presses can't be read: " + options.presses;
        return false;
    }
    GameLoop loop(window, renderer, options, input_source, controller);
    loop.run();
    return true;
}
