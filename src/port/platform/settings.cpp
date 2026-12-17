#include "platform/settings.h"

#include "platform/file_writing.h"
#include "platform/name_value_lines.h"

#include <cstdlib>
#include <fstream>
#include <iterator>
#include <sstream>

namespace {

// A resolution keeps its width in `number`
struct Setting {
    const char* name;
    bool Settings::*flag;
    int Settings::*number;
    const char* help;
    int Settings::*height = nullptr;
    Display Settings::*display = nullptr;
    bool graphics = false;
    Language Settings::*language = nullptr;
    Subtitles Settings::*subtitles = nullptr;
    Renderer Settings::*renderer = nullptr;
};

constexpr const char* kDisplayWords[] = {"windowed", "borderless", "fullscreen"};
constexpr const char* kLanguageWords[] = {"english", "japanese"};
constexpr const char* kSubtitlesWords[] = {"off", "english", "japanese"};
constexpr const char* kRendererWords[] = {"vulkan-1.2", "vulkan-1.3", "vulkan-1.4"};
constexpr const char* kGraphicsWords[] = {"enhanced", "original", "custom"};

constexpr bool Settings::*kGraphicsFlags[] = {&Settings::precise_3d,   &Settings::straight_textures,
                                              &Settings::depth_buffer, &Settings::far_view,
                                              &Settings::smooth_fog,   &Settings::sharper_effects,
                                              &Settings::ground_detail, &Settings::precise_colors,
                                              &Settings::sharp_letters};

// Earlier names, which said what turns an improvement off. They are still read, the other way round.
struct OldFlag {
    const char* name;
    bool Settings::*flag;
};
constexpr OldFlag kOldFlags[] = {
    {"ps1-aspect", &Settings::widescreen},          {"ps1-vertices", &Settings::precise_3d},
    {"ps1-textures", &Settings::straight_textures}, {"ps1-order", &Settings::depth_buffer},
    {"ps1-distance", &Settings::far_view},          {"ps1-fog", &Settings::smooth_fog},
    {"ps1-rings", &Settings::sharper_effects},
};

constexpr Setting kSettings[] = {
    {"display", nullptr, nullptr, "windowed, borderless or fullscreen", nullptr, &Settings::display},
    {"vsync", &Settings::vsync, nullptr, "enable vsync"},
    {"resolution", nullptr, &Settings::width, "the resolution, like 1920x1080, 0 means the screen's",
     &Settings::height},
    {"internal-resolution", nullptr, &Settings::internal_resolution,
     "draw the game at this percent of the resolution, 50 to 200"},
    {"scale", nullptr, &Settings::scale, "scale the game's resolution, 0 means it's using the windows' scale"},
    {"widescreen", &Settings::widescreen, nullptr, "fill the screen, false keeps the original 4:3"},
    {"framerate", nullptr, &Settings::framerate,
     "maximum frame rate up to 1000, 0 means the screen's refresh rate, 30 or less disables interpolation"},
    {"graphics", nullptr, nullptr,
     "enhanced or original turns the graphics settings below all on or all off, custom leaves them", nullptr, nullptr,
     true},
    {"precise-3d", &Settings::precise_3d, nullptr, "prevent geometry and textures from wobbling"},
    {"straight-textures", &Settings::straight_textures, nullptr, "prevent textures from bending on surfaces"},
    {"depth-buffer", &Settings::depth_buffer, nullptr, "hide what is behind other things with a depth buffer"},
    {"far-view", &Settings::far_view, nullptr, "increase the view distance"},
    {"smooth-fog", &Settings::smooth_fog, nullptr, "draw smoother fog with a shader"},
    {"sharper-effects", &Settings::sharper_effects, nullptr, "draw effects in better detail"},
    {"ground-detail", &Settings::ground_detail, nullptr, "draw the ground in more detail"},
    {"precise-colors", &Settings::precise_colors, nullptr, "draw in full colors instead of cutting them off"},
    {"sharp-letters", &Settings::sharp_letters, nullptr, "draw the text in sharp letters"},
    {"renderer", nullptr, nullptr, "render with vulkan-1.2, vulkan-1.3 or vulkan-1.4", nullptr, nullptr, false, nullptr,
     nullptr, &Settings::renderer},
    {"underwater-30fps", &Settings::underwater_30fps, nullptr, "use the PSP's underwater frame rate"},
    {"psp-prices", &Settings::psp_prices, nullptr, "use the PSP's weapon upgrade prices"},
    {"bug-fixes", &Settings::bug_fixes, nullptr, "fix bugs of the original game"},
    {"voice-volume", nullptr, &Settings::voice_volume, "the cutscenes' volume, 0 to 100"},
    {"music-volume", nullptr, &Settings::music_volume, "the music's volume, 0 to 100"},
    {"effects-volume", nullptr, &Settings::effects_volume, "the sound effects' volume, 0 to 100"},
    {"reverse-camera", &Settings::reverse_camera, nullptr, "push up to look down"},
    {"buster-auto-lock-on", &Settings::buster_auto_lock_on, nullptr, "lock on with the buster without the lock-on button"},
    {"weapon-auto-lock-on", &Settings::weapon_auto_lock_on, nullptr,
     "lock on with special weapons without the lock-on button"},
    {"vibration", &Settings::vibration, nullptr, "enable controller vibration"},
    {"mono-sound", &Settings::mono_sound, nullptr, "play the sound in mono"},
    {"far-sound", &Settings::far_sound, nullptr, "use enhanced sound details"},
    {"text", nullptr, nullptr, "the language of the text, english or japanese", nullptr, nullptr, false,
     &Settings::text},
    {"voices", nullptr, nullptr, "the language of the voices, english or japanese", nullptr, nullptr, false,
     &Settings::voices},
    {"maps", nullptr, nullptr, "the language of the maps and textures, english or japanese", nullptr, nullptr, false,
     &Settings::maps},
    {"subtitles", nullptr, nullptr, "the cutscenes' subtitles: off, english or japanese", nullptr, nullptr, false,
     nullptr, &Settings::subtitles},
    {"debug", &Settings::debug_window, nullptr, "enable debugging"},
};

bool whole_number(const std::string& text)
{
    return !text.empty() && text.find_first_not_of("0123456789") == std::string::npos;
}

// "1920x1080", or "0" for none
bool read_resolution(const std::string& text, int& width, int& height)
{
    if (text == "0") {
        width = height = 0;
        return true;
    }
    const size_t x = text.find('x');
    if (x == std::string::npos || !whole_number(text.substr(0, x)) || !whole_number(text.substr(x + 1))) {
        return false;
    }
    width = std::atoi(text.substr(0, x).c_str());
    height = std::atoi(text.substr(x + 1).c_str());
    return width > 0 && height > 0;
}

template <typename Value, size_t Count>
bool read_word(const std::string& text, const char* const (&words)[Count], Value& value)
{
    for (size_t i = 0; i < Count; ++i) {
        if (text == words[i]) {
            value = Value(i);
            return true;
        }
    }
    return false;
}

}  // namespace

bool read_renderer(const std::string& word, Renderer& renderer)
{
    return read_word(word, kRendererWords, renderer);
}

const char* renderer_name(Renderer renderer)
{
    static constexpr const char* kNames[] = {"Vulkan 1.2", "Vulkan 1.3", "Vulkan 1.4"};
    return kNames[size_t(renderer)];
}

bool Settings::load(const std::filesystem::path& path, std::string& problems)
{
    std::ifstream in(path);
    if (!in) {
        return false;
    }
    // Enhanced or original sets the graphics settings whatever their own lines say, so it is used after them
    Graphics preset = Graphics::kCustom;
    name_value_lines::read(in, [&](const name_value_lines::Line& line) {
        const std::string& name = line.name;
        const std::string& value = line.value;
        const Setting* setting = nullptr;
        for (const Setting& each : kSettings) {
            if (name == each.name) {
                setting = &each;
            }
        }
        const OldFlag* old = nullptr;
        for (const OldFlag& each : kOldFlags) {
            if (name == each.name) {
                old = &each;
            }
        }
        const std::string where = "settings.txt line " + std::to_string(line.number) + ": ";
        if (old && (value == "true" || value == "false")) {
            this->*old->flag = value == "false";
        } else if (old) {
            problems += where + "\"" + value + "\" isn't a value for " + name + "\n";
        } else if (!setting) {
            problems += where + "unknown setting \"" + name + "\"\n";
        } else if (setting->graphics) {
            if (!read_word(value, kGraphicsWords, preset)) {
                problems += where + "\"" + value + "\" isn't enhanced, original or custom\n";
            }
        } else if (setting->flag && (value == "true" || value == "false")) {
            this->*setting->flag = value == "true";
        } else if (setting->display) {
            if (!read_word(value, kDisplayWords, this->*setting->display)) {
                problems += where + "\"" + value + "\" isn't windowed, borderless or fullscreen\n";
            }
        } else if (setting->language) {
            if (!read_word(value, kLanguageWords, this->*setting->language)) {
                problems += where + "\"" + value + "\" isn't english or japanese\n";
            }
        } else if (setting->subtitles) {
            if (!read_word(value, kSubtitlesWords, this->*setting->subtitles)) {
                problems += where + "\"" + value + "\" isn't off, english or japanese\n";
            }
        } else if (setting->renderer) {
            if (!read_word(value, kRendererWords, this->*setting->renderer)) {
                problems += where + "\"" + value + "\" isn't vulkan-1.2, vulkan-1.3 or vulkan-1.4\n";
            }
        } else if (setting->height) {
            if (!read_resolution(value, this->*setting->number, this->*setting->height)) {
                problems += where + "\"" + value + "\" isn't a resolution\n";
            }
        } else if (setting->number && whole_number(value)) {
            this->*setting->number = std::atoi(value.c_str());
        } else {
            problems += where + "\"" + value + "\" isn't a value for " + name + "\n";
        }
        return true;
    });
    if (preset != Graphics::kCustom) {
        set_graphics(preset == Graphics::kEnhanced);
    }
    return true;
}

std::string Settings::file_text() const
{
    std::ostringstream out;
    out << "# Mega Man Legends 2 settings.\n";
    for (const Setting& setting : kSettings) {
        out << "\n# " << setting.help << "\n" << setting.name << " = ";
        if (setting.flag) {
            out << (this->*setting.flag ? "true" : "false") << "\n";
        } else if (setting.graphics) {
            out << kGraphicsWords[size_t(graphics())] << "\n";
        } else if (setting.display) {
            out << kDisplayWords[size_t(this->*setting.display)] << "\n";
        } else if (setting.language) {
            out << kLanguageWords[size_t(this->*setting.language)] << "\n";
        } else if (setting.subtitles) {
            out << kSubtitlesWords[size_t(this->*setting.subtitles)] << "\n";
        } else if (setting.renderer) {
            out << kRendererWords[size_t(this->*setting.renderer)] << "\n";
        } else if (setting.height && this->*setting.number > 0 && this->*setting.height > 0) {
            out << this->*setting.number << "x" << this->*setting.height << "\n";
        } else if (setting.height) {
            out << "0\n";
        } else {
            out << this->*setting.number << "\n";
        }
    }
    return out.str();
}

bool Settings::save(const std::filesystem::path& path) const
{
    std::string error;
    return write_whole_file(path, file_text(), error);
}

Settings::Graphics Settings::graphics() const
{
    int on = 0;
    for (bool Settings::*flag : kGraphicsFlags) {
        on += this->*flag ? 1 : 0;
    }
    return on == int(std::size(kGraphicsFlags)) ? Graphics::kEnhanced
           : on == 0                            ? Graphics::kOriginal
                                                : Graphics::kCustom;
}

void Settings::set_graphics(bool on)
{
    for (bool Settings::*flag : kGraphicsFlags) {
        this->*flag = on;
    }
}

void Settings::take_changes(const Settings& before, const Settings& after)
{
    for (const Setting& setting : kSettings) {
        if (setting.flag && before.*setting.flag != after.*setting.flag) {
            this->*setting.flag = after.*setting.flag;
        } else if (setting.display && before.*setting.display != after.*setting.display) {
            this->*setting.display = after.*setting.display;
        } else if (setting.language && before.*setting.language != after.*setting.language) {
            this->*setting.language = after.*setting.language;
        } else if (setting.subtitles && before.*setting.subtitles != after.*setting.subtitles) {
            this->*setting.subtitles = after.*setting.subtitles;
        } else if (setting.renderer && before.*setting.renderer != after.*setting.renderer) {
            this->*setting.renderer = after.*setting.renderer;
        } else if (setting.number && (before.*setting.number != after.*setting.number ||
                                    (setting.height && before.*setting.height != after.*setting.height))) {
            this->*setting.number = after.*setting.number;
            if (setting.height) {
                this->*setting.height = after.*setting.height;
            }
        }
    }
}
