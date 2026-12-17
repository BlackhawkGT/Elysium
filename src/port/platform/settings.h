#pragma once
// The player's settings, kept in settings.txt next to the program as "name = value" lines. A command-line switch
// overrides the file for one run.

#include <cstdint>
#include <filesystem>
#include <string>

// In a window, borderless over the whole screen, or fullscreen with the screen to itself
enum class Display : uint8_t { kWindowed, kBorderless, kFullscreen };

// English from the US disc, Japanese from the Japanese disc
enum class Language : uint8_t { kEnglish, kJapanese };

enum class Subtitles : uint8_t { kOff, kEnglish, kJapanese };

// What draws the game, the oldest first
enum class Renderer : uint8_t { kVulkan12, kVulkan13, kVulkan14 };

struct Settings {
    Display display = Display::kBorderless;
    bool vsync = true;
    int scale = 0;  // times the PS1's resolution; 0 for the resolution's
    int width = 0, height = 0;  // the resolution; 0 for the screen's
    int internal_resolution = 100;  // the share of the resolution the game is drawn at, in percent
    bool widescreen = true;         // the game fills the screen's shape; otherwise the PS1's 4:3
    int framerate = 0;  // the most frames a second, up to 1000; 0 for the screen's refresh rate, 30 or less for the
                        // game's own frames
    // The graphics improvements over the PS1's look
    bool precise_3d = true;         // corners where they are, not on the PS1's whole pixels
    bool straight_textures = true;  // textures in perspective, and parts of the frame drawn again at full resolution
    bool depth_buffer = true;       // the 3D hidden by what is in front of it, not only by the game's order
    bool far_view = true;           // farther than the game's view distance
    bool smooth_fog = true;         // fog that grows smoothly with the distance, not a palette's steps
    bool sharper_effects = true;    // rings and round glows with 4 times as many steps around
    bool ground_detail = true;      // every tile near the camera with the quarter textures, not only big ones
    bool precise_colors = true;     // colors rounded to the nearest level, not cut off to the one below
    bool sharp_letters = true;      // the text in the font, not the game's glyphs
    Renderer renderer = Renderer::kVulkan14;
    bool underwater_30fps = false;
    bool psp_prices = false;
    bool bug_fixes = true;   // fix bugs of the original game
    int voice_volume = 100;  // percent
    int music_volume = 100, effects_volume = 100;  // percent
    // The game's own options, kept here so that a save doesn't change them
    bool reverse_camera = false;  // pushed up, the camera looks down
    bool buster_auto_lock_on = false;
    bool weapon_auto_lock_on = false;
    bool vibration = true;
    bool mono_sound = false;
    bool far_sound = true;  // distant sounds fade slowly and grow muffled
    // The text (messages, fonts, menus and images with writing), the voices, and the maps and the signs in the
    // world, each from that language's disc when it is imported, else from the other one
    Language text = Language::kEnglish;
    Language voices = Language::kEnglish;
    Language maps = Language::kEnglish;
    Subtitles subtitles = Subtitles::kEnglish;
    bool debug_window = false;

    // A missing file leaves the defaults. A line that can't be used is left out and described in problems.
    bool load(const std::filesystem::path& path, std::string& problems);
    std::string file_text() const;
    bool save(const std::filesystem::path& path) const;
    // Takes each setting that differs between `before` and `after` from `after`, keeping the others
    void take_changes(const Settings& before, const Settings& after);

    // The graphics improvements all on, all off (the PS1's look), or some of each
    enum class Graphics : uint8_t { kEnhanced, kOriginal, kCustom };
    Graphics graphics() const;
    void set_graphics(bool on);
};

// A renderer from its word in settings.txt and on the command line; false when it is none
bool read_renderer(const std::string& word, Renderer& renderer);
const char* renderer_name(Renderer renderer);
