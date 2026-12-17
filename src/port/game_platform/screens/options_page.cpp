#include "game_platform/screens/options_page.h"

#include "game_platform/prefix/sound_range.h"

#include "game_platform/screens/controls_screen.h"
#include "game_platform/files/game_data.h"
#include "game_platform/drawing/game_display.h"
#include "game_platform/files/game_import.h"
#include "game_platform/game_frame.h"
#include "game_platform/game_input.h"
#include "game_platform/game_objects.h"
#include "game_platform/game_prefix.h"
#include "game_platform/text/game_text.h"
#include "game_platform/screens/menu_look.h"
#include "game_platform/screens/menu_words.h"
#include "game_platform/text/subtitles.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <initializer_list>
#include <string>
#include <string_view>

extern "C" {
#include "controller.h"
#include "flag_names.h"
#include "main_resource_updates.h"
#include "sound_names.h"
#include "message_script_encoding.h"
#include "texture_pages.h"
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
#include "audio_state.h"
#include "menus.h"
#include "message_flags.h"
#include "game_macros.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_tables.h"
#include "main_video.h"
#ifdef _MSC_VER
#pragma warning(pop)
#endif

extern void (*g_optionsPageSteps[])(SubScreenMenu* menu);
}

namespace {

using namespace menu_look;
using menu_words::in_text_language;

Settings* g_settings = nullptr;
bool g_changed = false;
std::vector<std::pair<int, int>> g_resolutions;  // the smallest first
std::vector<std::u16string> g_resolution_names;
std::pair<int, int> g_screen;  // the screen's own resolution, which a resolution of 0 x 0 stands for
Renderer g_newest_renderer = Renderer::kVulkan14;

// Where things are, in the frame's PS1 pixels, as on the game's page
constexpr int kTop = 38, kStep = 18, kRowsShown = 6;
// Where the rows show, inside the settings window. Rows sliding past its edges are cut off there.
constexpr int kListLeft = 16, kListTop = 34, kListWidth = 288, kListHeight = 116;
constexpr int kTabX = 19, kTabWidth = 54, kDefaultY = 164, kBackY = 182, kQuitY = 200;
constexpr int kBarLeft = 74, kBarRight = 280;
constexpr int kLabelX = 76, kPadding = 5;
constexpr int kChoicesX = 185, kListX = 153, kValuesRight = 288, kGap = 2;
constexpr int kHelpX = 102, kHelpTop = 164, kHelpStep = 16, kHelpLines = 2, kHelpWidth = 190;
constexpr int kYesX = 118, kNoX = 182, kAnswerY = 182, kAnswerWidth = 46;
constexpr int kScrollX = 290, kScrollTop = 31, kScrollHeight = 122;

enum class Kind {
    kChoices,  // each value a box, the one in use lit
    kList,     // one box showing a value, with arrows
    kNumber,   // 0 to 100 in one box, with arrows
    kAction,   // one box over the whole row, saying what it does or how far it has come
};

// Where a row's parts lie, its name's box first, then its values up to the right end, side by side for choices
struct RowPlace {
    int label_width = 0;
    int values_left = 0;
    int choice_width = 0;
    int choices = 0;
};

struct Row {
    std::u16string_view name;
    Kind kind;
    std::vector<std::u16string_view> values;
    std::vector<std::u16string_view> help;  // one for the row, or one for each value
    std::function<int()> get;
    std::function<void(int)> set;
    int fallback = 0;
    bool live = false;  // set while it is being chosen, so that it can be heard, and put back when that is canceled
    std::function<bool()> usable;              // whether it can be chosen now
    std::u16string_view unusable_help;         // why not
    int choosable = 0;                         // how many of the values can be chosen, 0 for all; the rest only show
    int unchoosable = 0;                       // how many of the last values show dimmed, with unusable_help
    std::function<std::u16string_view()> status;       // an action's words
    std::function<std::u16string_view()> status_help;  // in place of the help
    std::function<int()> progress;                     // how far an action has come, 0 to 100
    // Where its parts lie as last measured, and the text language they were measured in
    mutable RowPlace place;
    mutable int placed_in = -1;
    int count() const { return kind == Kind::kNumber ? 101 : int(values.size()); }
    int last() const { return (choosable > 0 ? choosable : count()) - 1; }
    bool can_choose() const { return !usable || usable(); }
    bool can_choose(int value) const { return can_choose() && value < count() - unchoosable; }
};

struct Page {
    std::u16string_view name;
    std::u16string_view help;
    std::vector<Row> rows;
};

// Where the cursor is, the left column, a page's settings, a setting's values, the restore defaults question or
// the quit message box
enum class Focus { kPages, kRows, kValues, kQuestion, kQuitting };

std::vector<Page> g_pages;
constexpr int kPageCount = 6, kDefaultTab = 6, kBackTab = 7, kQuitTab = 8, kTabs = 9;

// The quit question as one message in the text's encoding, ending as the game's questions do with the branch on the
// choice and the next message after each of 3 choices (0xFF for none)
// TODO: Have someone who knows Japanese check if the Japanese question is accurate.
// clang-format off
alignas(2) uint8_t g_quit_question_us[] = {
    0x02, 0x00, 0x00, 0x00,
    MESSAGE_COMMAND, MSGCMD_SET_TEXT_SPEED, 0x00,
    MESSAGE_COMMAND, MSGCMD_TYPING_SOUND_OFF,
    MESSAGE_COMMAND, MSGCMD_MOVE_AND_RESIZE_BOX, 0x00, 0x6F, 0x00, 0x63, 0x37, 0x03,
    MESSAGE_COMMAND, MSGCMD_ANIMATE_BOX_OPENING, 0x01, 0x08,
    0x24, 0x42, 0x36, 0x41, 0x4C, 0x41, 0x35, 0x32, 0x4C, 0x34, 0x2E, 0x3A, 0x32, 0x0E,  // Quit the game?
    MESSAGE_NEW_LINE, 0x4C, 0x4C, MESSAGE_COMMAND, MSGCMD_HIGHLIGHT_CHOICE, 0x00, 0x21, 0x3C,  // No
    MESSAGE_NEW_LINE, 0x4C, 0x4C, MESSAGE_COMMAND, MSGCMD_HIGHLIGHT_CHOICE, 0x01, 0x2C, 0x32, 0x40,  // Yes
    MESSAGE_COMMAND, MSGCMD_SHOW_CANCELABLE_CHOICES, 0x02, 0x06, 0x01, 0x06, 0x02,
    MESSAGE_COMMAND, MSGCMD_BRANCH_ON_CHOICE, 0x03, 0xFF, 0xFF, 0xFF,
    MESSAGE_END
};
alignas(2) uint8_t g_quit_question_japanese[] = {
    0x02, 0x00, 0x01, 0x00,
    MESSAGE_COMMAND, MSGCMD_SET_TEXT_SPEED, 0x00,
    MESSAGE_COMMAND, MSGCMD_TYPING_SOUND_OFF,
    MESSAGE_COMMAND, MSGCMD_MOVE_AND_RESIZE_BOX, 0x00, 0x5E, 0x00, 0x6B, 0x0C, 0x12,
    MESSAGE_COMMAND, MSGCMD_ANIMATE_BOX_OPENING, 0x01, 0x08,
    0xDB, 0x4F, 0xC0, 0x7C,  // ゲームを
    MESSAGE_FURIGANA, 0xF9, 0xAE, 0x03, 0xFD, 0x5B, 0x85, 0x52,  // 終 (しゅう)
    MESSAGE_FURIGANA, 0xF8, 0x82, 0x03, 0xFD, 0x77, 0x86, 0x52,  // 了 (りょう)
    0x5B, 0x6E, 0x5C, 0x55, 0x0E,  // しますか?
    MESSAGE_NEW_LINE, 0x4C,
    MESSAGE_COMMAND, MSGCMD_HIGHLIGHT_CHOICE, 0x00, 0x51, 0x51, 0x53, 0x4C,  // いいえ
    MESSAGE_COMMAND, MSGCMD_HIGHLIGHT_CHOICE, 0x01, 0x69, 0x51,  // はい
    MESSAGE_COMMAND, MSGCMD_SHOW_CANCELABLE_CHOICES, 0x02, 0x01, 0x01, 0x06, 0x01,
    MESSAGE_COMMAND, MSGCMD_BRANCH_ON_CHOICE, 0x03, 0xFF, 0xFF, 0xFF,
    MESSAGE_END
};
// clang-format on
signed char g_quit_box = -1;
int g_circle_ticks = -1;  // the game's time since Yes, in ticks, for the closing circle

// The count the game's closing circle starts from (DrawScreenWipeStyle4), larger when the frame is twice as tall
int circle_start()
{
    return (((g_screenMode + 1) >> 1) + 1) * 64 - 1;
}

// The closing circle's count in 16ths. The game counts down a count a frame, 2 ticks on the normal screen and 1
// on the large one, so it lasts 128 ticks either way.
int circle_count()
{
    const int start = circle_start();
    return std::max(0, start * 16 - g_circle_ticks * (start + 1) * 16 / 128);
}

Focus g_focus = Focus::kPages;
int g_tab = 0;   // a page, the defaults or going back
int g_page = 0;  // the page whose settings show
MenuList g_list{kTop, kStep, kRowsShown, kScrollX, kScrollTop, kScrollHeight};
int g_rows_page = -1;  // the page whose rows were drawn last
int g_value = 0, g_value_before = 0;  // the value chosen, and the one in use when the choosing began
int g_slide = 0;  // the game frames the cursor still slides after a move
bool g_yes = false;
TypedHelp g_help;
// What the help shown was worked out from, so it is worked out again only when one of these changes
struct HelpFrom {
    Focus focus = Focus::kPages;
    int tab = 0, page = 0, row = -1, value = 0;
    bool usable = false;
    int english = -1;
    const char16_t* own_help = nullptr;
    bool operator==(const HelpFrom&) const = default;
};
HelpFrom g_help_from;

// A change to settings.txt's settings, which the game loop puts in use and saves
void change(const std::function<void(Settings&)>& edit)
{
    if (g_settings) {
        edit(*g_settings);
        g_changed = true;
    }
}

const Settings kDefaults;

// The settings in use, or the defaults before the game loop connects them
const Settings& settings_in_use()
{
    return g_settings ? *g_settings : kDefaults;
}

template <typename T>
int place_of(const std::vector<T>& list, const T& value, int otherwise)
{
    const auto found = std::find(list.begin(), list.end(), value);
    return found != list.end() ? int(found - list.begin()) : otherwise;
}

const std::vector<std::u16string_view> kOnOff = {u"ON", u"OFF"};

// A switch of settings.txt; `first` is its value for the first of the two choices
Row toggle(std::u16string_view name, std::vector<std::u16string_view> values, std::vector<std::u16string_view> help,
           bool Settings::*flag, bool first)
{
    Row row{name, Kind::kChoices, std::move(values), std::move(help)};
    row.get = [flag, first] { return settings_in_use().*flag == first ? 0 : 1; };
    row.set = [flag, first](int value) { change([&](Settings& s) { s.*flag = value == 0 ? first : !first; }); };
    row.fallback = kDefaults.*flag == first ? 0 : 1;
    return row;
}

// A volume kept in settings.txt, in percent
Row volume(std::u16string_view name, std::u16string_view help, int Settings::*setting)
{
    Row row{name, Kind::kNumber, {}, {help}};
    row.get = [setting] { return settings_in_use().*setting; };
    row.set = [setting](int value) { change([&](Settings& s) { s.*setting = value; }); };
    row.fallback = kDefaults.*setting;
    row.live = true;
    return row;
}

// A setting of settings.txt that holds an enum, with its values in the enum's order
template <typename Enum>
Row enum_setting(std::u16string_view name, Kind kind, std::vector<std::u16string_view> values,
                 std::vector<std::u16string_view> help, Enum Settings::*setting)
{
    Row row{name, kind, std::move(values), std::move(help)};
    row.get = [setting] { return int(settings_in_use().*setting); };
    row.set = [setting](int value) { change([&](Settings& s) { s.*setting = Enum(value); }); };
    row.fallback = int(kDefaults.*setting);
    return row;
}

// One of a list of numbers kept in settings.txt
Row number_list(std::u16string_view name, std::vector<std::u16string_view> names, std::u16string_view help,
                std::vector<int> numbers, int Settings::*setting)
{
    Row row{name, Kind::kList, std::move(names), {help}};
    row.get = [numbers, setting] { return place_of(numbers, settings_in_use().*setting, 0); };
    row.set = [numbers, setting](int value) { change([&](Settings& s) { s.*setting = numbers[size_t(value)]; }); };
    row.fallback = place_of(numbers, kDefaults.*setting, 0);
    return row;
}

// One of the game's own options, which the game takes in as soon as it changes
Row game_option(Row row)
{
    row.set = [set = std::move(row.set)](int value) {
        set(value);
        UseGameOptions();
    };
    return row;
}

// A choice of the size the game is drawn at, which takes the place of a scale set in settings.txt
Row drawing_size(Row row)
{
    row.set = [set = std::move(row.set)](int value) {
        set(value);
        change([](Settings& s) { s.scale = 0; });
    };
    return row;
}

// A row that does something when it is chosen
Row action(std::u16string_view name, std::function<void()> act)
{
    Row row{name, Kind::kAction, {}, {}};
    row.get = [] { return 0; };
    row.set = [act = std::move(act)](int) { act(); };
    return row;
}

bool both_discs()
{
    return game_data::imported(Language::kEnglish) && game_data::imported(Language::kJapanese);
}

// A language of settings.txt; one whose disc isn't there shows the language in use
Row language(std::u16string_view name, std::vector<std::u16string_view> help, Language Settings::*setting)
{
    Row row = enum_setting(name, Kind::kChoices, {u"English", u"Japanese"}, std::move(help), setting);
    row.get = [setting] {
        const Language chosen = settings_in_use().*setting;
        return int(game_data::imported(chosen)        ? chosen
                   : setting == &Settings::text   ? game_data::text_language()
                   : setting == &Settings::voices ? game_data::voice_language()
                                                  : game_data::map_language());
    };
    row.usable = both_discs;
    row.unusable_help = game_data::imported(Language::kEnglish) ? u"Import the Japanese disc first."
                                                                 : u"Import the English disc first.";
    return row;
}

Row import_disc()
{
    Row row = action(u"Import disc", game_import::start);
    row.usable = [] { return !both_discs() && !game_import::choosing() && !game_import::copying(); };
    row.status = []() -> std::u16string_view {
        if (game_import::copying()) {
            // Put together again only when the percent or the language changes
            static std::u16string words;
            static std::pair<int, int> made_for{-1, -1};
            if (const std::pair<int, int> now{game_import::percent(), g_englishVersion}; now != made_for) {
                made_for = now;
                const std::string percent = std::to_string(now.first);
                words = in_text_language(u"Importing {}%", std::u16string(percent.begin(), percent.end()));
            }
            return words;
        }
        if (both_discs()) {
            return u"Both discs imported";
        }
        return game_data::imported(Language::kEnglish) ? u"Import Japanese disc" : u"Import English disc";
    };
    row.progress = [] { return game_import::copying() ? game_import::percent() : 0; };
    row.status_help = []() -> std::u16string_view {
        if (game_import::copying()) {
            return u"Copying the game's files from the disc.";
        }
        if (both_discs()) {
            return u"Both discs are imported.";
        }
        if (const disc_import::Result* last = game_import::last()) {
            if (last->outcome == disc_import::Outcome::AlreadyImported) {
                return last->region == Region::Us ? u"The English disc is already imported."
                                                  : u"The Japanese disc is already imported.";
            }
            using disc_import::Problem;
            switch (last->outcome == disc_import::Outcome::Failed ? last->problem : Problem::None) {
            case Problem::Unreadable:
                return u"This file can't be read as a disc image.";
            case Problem::OtherGame:
                return u"This isn't a PS1 disc of Mega Man Legends 2.";
            case Problem::OtherDisc:
                return menu_words::kOtherVersion;
            case Problem::European:
                return menu_words::kEuropeanVersion;
            case Problem::Modified:
                return menu_words::kModifiedDisc;
            case Problem::NoVoices:
                return menu_words::kLostVoices;
            case Problem::Damaged:
                return menu_words::kDamagedImage;
            case Problem::NoSpace:
                return u"There isn't enough free space.";
            case Problem::CantWrite:
                return u"The files can't be written to the data folder.";
            case Problem::None:
                break;
            }
        }
        return game_data::imported(Language::kEnglish) ? u"Import the Japanese disc."
                                                       : u"Import the English disc.";
    };
    return row;
}

int screen_index()
{
    return place_of(g_resolutions, g_screen, int(g_resolutions.size()) - 1);
}

Page controls_page()
{
    Row remapping = action(u"Remapping", controls_screen::open);
    remapping.status = [] { return std::u16string_view(u"Remapping"); };
    remapping.status_help = [] { return std::u16string_view(u"Remap the controls."); };
    Row vibration = game_option(toggle(u"Vibration", kOnOff,
                                       {u"Set controller vibration ON.", u"Set controller vibration OFF."},
                                       &Settings::vibration, true));
    vibration.set = [set = vibration.set](int value) {
        // Switched on, it shakes the controller once, as the game's own setting does
        constexpr uint32_t kShakeMotors = 0xA01, kShakeLargeMotor = 0x41EFA;
        const bool was_off = g_gameplayState.buttonSettings.values.vibrationOff != 0;
        set(value);
        if (value == 0 && was_off) {
            StartVibration(kShakeMotors, kShakeLargeMotor);
        }
    };
    const std::vector<std::u16string_view> manual_auto = {u"Manual", u"Auto"};
    const std::vector<std::u16string_view> lock_on = {u"Press the lock-on button to lock on.",
                                                      u"Lock on even when the lock-on button isn't pressed."};
    return {u"Controls",
            u"Set controller options.",
            {remapping,
             game_option(toggle(u"Camera", {u"Reverse", u"Normal"},
                                {u"Push down to look up and up to look down.",
                                 u"Push up to look up and down to look down."},
                                &Settings::reverse_camera, true)),
             game_option(toggle(u"Buster lock-on", manual_auto, lock_on, &Settings::buster_auto_lock_on, false)),
             game_option(toggle(u"Weapon lock-on", manual_auto, lock_on, &Settings::weapon_auto_lock_on, false)),
             vibration}};
}

Page sound_page()
{
    return {u"Sound",
            u"Set sound options.",
            {game_option(volume(u"Music", u"Adjust music volume.", &Settings::music_volume)),
             game_option(volume(u"Effects", u"Adjust sound effect volume.", &Settings::effects_volume)),
             volume(u"Cutscenes", u"Adjust cutscene volume.", &Settings::voice_volume),
             game_option(toggle(u"Output", {u"Stereo", u"Mono"},
                                {u"Set sound output to stereo.", u"Set sound output to monaural."},
                                &Settings::mono_sound, false)),
             game_option(toggle(u"Sound detail", {u"Detailed", u"Original"},
                                {u"Use enhanced sound details.", u"Use the original sound details."},
                                &Settings::far_sound, true))}};
}

Page display_page()
{
    Row resolution{u"Resolution", Kind::kList,
                   std::vector<std::u16string_view>(g_resolution_names.begin(), g_resolution_names.end()),
                   {u"Set the screen resolution."}};
    resolution.get = [] {
        const Settings& settings = settings_in_use();
        if (settings.width <= 0 || settings.height <= 0) {
            return screen_index();
        }
        return place_of(g_resolutions, {settings.width, settings.height}, screen_index());
    };
    resolution.set = [](int value) {
        change([value](Settings& s) {
            // The screen's own is kept as 0 x 0, so it follows the screen
            const std::pair<int, int> chosen = g_resolutions[size_t(value)];
            s.width = chosen == g_screen ? 0 : chosen.first;
            s.height = chosen == g_screen ? 0 : chosen.second;
        });
    };
    resolution.fallback = screen_index();
    resolution.usable = [] { return settings_in_use().display != Display::kWindowed; };
    resolution.unusable_help = u"In a window, the game is drawn at the window's size.";
    return {u"Display",
            u"Set display options.",
            {enum_setting(u"Screen", Kind::kList, {u"Window", u"Borderless", u"Fullscreen"},
                          {u"Play in windowed mode.", u"Play in borderless mode.", u"Play in exclusive fullscreen."},
                          &Settings::display),
             drawing_size(resolution),
             drawing_size(number_list(u"Internal resolution",
                                      {u"50%", u"75%", u"100%", u"125%", u"150%", u"175%", u"200%"},
                                      u"Set how sharp the game is drawn. 100% draws it at the resolution.",
                                      {50, 75, 100, 125, 150, 175, 200}, &Settings::internal_resolution)),
             toggle(u"Vsync", kOnOff, {u"Set vsync ON.", u"Set vsync OFF."}, &Settings::vsync, true),
             number_list(u"Frame rate",
                         {u"Match screen", u"30 FPS", u"60 FPS", u"120 FPS", u"144 FPS", u"165 FPS", u"240 FPS",
                          u"360 FPS", u"500 FPS", u"1000 FPS"},
                         u"Set the frame rate limit.", {0, 30, 60, 120, 144, 165, 240, 360, 500, 1000},
                         &Settings::framerate),
             toggle(u"Aspect ratio", {u"Fill", u"4:3"}, {u"Fill the screen.", u"Keep the original 4:3 screen shape."},
                    &Settings::widescreen, true)}};
}

Page graphics_page()
{
    // The ones the driver lacks show dimmed, and the newest it has stands for them
    Row renderer = enum_setting(u"Renderer", Kind::kList, {u"Vulkan 1.2", u"Vulkan 1.3", u"Vulkan 1.4"},
                                {u"Render with Vulkan 1.2.", u"Render with Vulkan 1.3.", u"Render with Vulkan 1.4."},
                                &Settings::renderer);
    renderer.get = [] { return int(std::min(settings_in_use().renderer, g_newest_renderer)); };
    renderer.fallback = int(std::min(kDefaults.renderer, g_newest_renderer));
    renderer.unchoosable = int(Renderer::kVulkan14) - int(g_newest_renderer);
    renderer.unusable_help = u"Your Graphics Card/Driver does not support this Renderer.";

    // All of the graphics improvements at once; Custom shows that some are on and some off
    Row graphics{u"Graphics", Kind::kList, {u"Enhanced", u"Original", u"Custom"}, {u"Set all of these at once."}};
    graphics.get = [] { return int(settings_in_use().graphics()); };
    graphics.set = [](int value) {
        const Settings::Graphics chosen = Settings::Graphics(value);
        if (chosen != Settings::Graphics::kCustom) {
            change([chosen](Settings& s) { s.set_graphics(chosen == Settings::Graphics::kEnhanced); });
        }
    };
    graphics.fallback = int(kDefaults.graphics());
    graphics.choosable = 2;

    return {u"Graphics",
            u"Set graphics options.",
            {renderer,
             graphics,
             toggle(u"3D precision", {u"Precise", u"Original"}, {u"Prevents geometry and textures from wobbling."},
                    &Settings::precise_3d, true),
             toggle(u"Straight textures", kOnOff, {u"Prevents textures from bending on surfaces."},
                    &Settings::straight_textures, true),
             toggle(u"Depth buffer", kOnOff, {u"Hide what is visible and what isn't."}, &Settings::depth_buffer, true),
             toggle(u"View distance", {u"Far", u"Original"}, {u"Increase the view distance."}, &Settings::far_view,
                    true),
             toggle(u"Fog", {u"Smooth", u"Original"}, {u"Draw smoother fog with a shader."}, &Settings::smooth_fog,
                    true),
             toggle(u"Sharper effects", kOnOff, {u"Draw effects in better detail."}, &Settings::sharper_effects, true),
             toggle(u"Ground detail", {u"Detailed", u"Original"}, {u"Draw the ground in more detail."},
                    &Settings::ground_detail, true),
             toggle(u"Color precision", {u"Precise", u"Original"},
                    {u"Draw in full colors instead of cutting them off."}, &Settings::precise_colors, true),
             toggle(u"Letters", {u"Sharp", u"Original"}, {u"Draw the text in sharp letters."}, &Settings::sharp_letters,
                    true)}};
}

Page game_page()
{
    return {u"Game",
            u"Set game options.",
            {toggle(u"Underwater", {u"PS1", u"PSP"}, {u"Play underwater at 20 FPS.", u"Play underwater at 30 FPS."},
                    &Settings::underwater_30fps, false),
             toggle(u"Upgrade prices", {u"PS1", u"PSP"},
                    {u"Use the PS1's weapon upgrade prices.", u"Use the PSP's weapon upgrade prices."},
                    &Settings::psp_prices, false),
             toggle(u"Bug fixes", kOnOff, {u"Fix bugs of the original game.", u"Keep the original game's bugs."},
                    &Settings::bug_fixes, true),
             toggle(u"Debug tools", kOnOff, {u"Use the debug tools.", u"Hide the debug tools."},
                    &Settings::debug_window, true)}};
}

Page language_page()
{
    Row subtitles_row = enum_setting(u"Subtitles", Kind::kList, {u"Off", u"English", u"Japanese"},
                                     {u"Hide the subtitles.", u"Show English subtitles.", u"Show Japanese subtitles."},
                                     &Settings::subtitles);
    subtitles_row.usable = [] {
        return subtitles::found(Subtitles::kEnglish) || subtitles::found(Subtitles::kJapanese);
    };
    subtitles_row.unusable_help = u"No subtitles were found.";
    Page page{u"Language",
              u"Set language options.",
              {language(u"Text",
                        {u"Show the text in English. This will also change the menu button layout.",
                         u"Show the text in Japanese. This will also change the menu button layout."},
                        &Settings::text),
               language(u"Voices & cutscenes",
                        {u"Play the voices and cutscenes in English.", u"Play the voices and cutscenes in Japanese."},
                        &Settings::voices),
               language(u"Maps & Textures",
                        {u"Use the English version's maps and textures.",
                         u"Use the Japanese version's maps and textures."},
                        &Settings::maps),
               subtitles_row}};
    if (!both_discs()) {
        page.rows.push_back(import_disc());
    }
    return page;
}

void make_pages()
{
    g_help_from = {};  // the new rows' help is worked out again
    g_pages = {controls_page(), sound_page(), display_page(), graphics_page(), game_page(), language_page()};
}

int tab_y(int tab)
{
    return tab == kDefaultTab ? kDefaultY : tab == kBackTab ? kBackY : tab == kQuitTab ? kQuitY : kTop + kStep * tab;
}

std::u16string_view tab_name(int tab)
{
    return in_text_language(tab < kPageCount        ? g_pages[size_t(tab)].name
                            : tab == kDefaultTab ? u"Default"
                            : tab == kBackTab    ? u"Back"
                                                 : u"Quit");
}

// Measured again only when the text language changes, since a row's words don't
RowPlace place_of(const Row& row)
{
    RowPlace& place = row.place;
    if (row.placed_in == g_englishVersion) {
        return place;
    }
    row.placed_in = g_englishVersion;
    place.label_width = int(std::ceil(text_width(in_text_language(row.name)))) + 2 * kPadding;
    const int after_label = kLabelX + place.label_width + kGap;
    if (row.kind != Kind::kChoices) {
        place.values_left = std::max(kListX, after_label);
        return place;
    }
    // Choices line up with the other rows' where they fit, else they start after the name
    const int count = row.count();
    int widest = 0;
    for (const std::u16string_view value : row.values) {
        widest = std::max(widest, int(std::ceil(text_width(in_text_language(value)))) + 2 * kPadding);
    }
    place.values_left = (kValuesRight - kChoicesX - kGap * (count - 1)) / count >= widest ? kChoicesX : after_label;
    place.choice_width = (kValuesRight - place.values_left - kGap * (count - 1)) / count;
    place.choices = count;
    return place;
}

int choice_x(const RowPlace& place, int k)
{
    return place.values_left + k * (place.choice_width + kGap);
}

// The last choice takes the pixels the division leaves over, so that it ends where the lists do
int choice_width_of(const RowPlace& place, int k)
{
    return k == place.choices - 1 ? kValuesRight - choice_x(place, k) : place.choice_width;
}

// A number is written into `digits`
std::u16string_view value_text(const Row& row, int value, std::u16string& digits)
{
    if (row.kind == Kind::kNumber) {
        const std::string number = std::to_string(value);
        digits.assign(number.begin(), number.end());
        return digits;
    }
    return in_text_language(row.values[size_t(std::clamp(value, 0, row.count() - 1))]);
}

HelpFrom help_from()
{
    HelpFrom from{g_focus, g_tab, g_page};
    from.english = g_englishVersion;
    if (g_focus == Focus::kRows || g_focus == Focus::kValues) {
        const Row& row = g_pages[size_t(g_page)].rows[size_t(g_list.row)];
        from.row = g_list.row;
        from.value = g_focus == Focus::kValues ? g_value : row.get();
        from.usable = row.can_choose();
        from.own_help = row.status_help ? row.status_help().data() : nullptr;
    }
    return from;
}

std::u16string current_help()
{
    if (g_focus == Focus::kQuestion) {
        return std::u16string(in_text_language(u"Are you sure?"));
    }
    if (g_focus == Focus::kRows || g_focus == Focus::kValues) {
        const Row& row = g_pages[size_t(g_page)].rows[size_t(g_list.row)];
        if (row.status_help) {
            return std::u16string(in_text_language(row.status_help()));
        }
        const int value = g_focus == Focus::kValues ? g_value : row.get();
        if (!row.can_choose(value)) {
            return std::u16string(in_text_language(row.unusable_help));
        }
        if (row.help.empty()) {
            return {};
        }
        return std::u16string(in_text_language(
            row.help.size() > 1 && size_t(value) < row.help.size() ? row.help[size_t(value)] : row.help[0]));
    }
    if (g_tab < kPageCount) {
        return std::u16string(in_text_language(g_pages[size_t(g_tab)].help));
    }
    if (g_tab == kDefaultTab) {
        return in_text_language(u"Restore {} options to their default settings.", tab_name(g_page));
    }
    return std::u16string(in_text_language(g_tab == kQuitTab ? u"Quit the game." : u"Close this screen."));
}

void draw(SubScreenMenu* menu)
{
    const Page& page = g_pages[size_t(g_page)];
    const int rows = int(page.rows.size());
    const int slide = g_list.slide(g_rows_page == g_page);
    g_rows_page = g_page;
    // The windows as the game's page has them, the corner of its L shape, the settings, the names and the help
    Group corners;
    corners.add({game_display::kDrawingMode | SUB_SCREEN_TEXTURE_PAGE});
    corners.sprite(16, 145, 0, 32, 32, 16, 0x7F12);
    corners.sprite(48, 145, 16, 32, 16, 16, 0x7F12);
    corners.sprite(64, 145, 0, 192, 32, 16, 0x7F12);
    corners.link(5);
    DrawMenuWindow(menu, 16, 31, 288, 122, 2);
    DrawMenuWindow(menu, 16, 32, 64, 192, 2);
    DrawMenuWindow(menu, 88, 153, 216, 64, 0);

    Group shapes;
    options_title(shapes);
    g_list.draw_scroll_bar(shapes, rows);
    for (int tab = 0; tab < kTabs; ++tab) {
        const bool chosen = (g_focus == Focus::kPages && g_tab == tab) ||
                            (g_focus == Focus::kQuestion && tab == kDefaultTab) ||
                            (g_focus == Focus::kQuitting && tab == kQuitTab);
        const bool shown = tab == g_page && g_focus != Focus::kPages;
        boxed_word(shapes, kTabX, tab_y(tab), kTabWidth, shown ? kLit : kBox, tab_name(tab),
                   shown ? kLitText : kBoxText, chosen);
    }
    CutOffRows listed(kListLeft, kListTop, kListWidth, kListHeight, slide);
    std::u16string digits;
    for (int r = g_list.first_in_view(); r < g_list.end_in_view(rows); ++r) {
        const Row& row = page.rows[size_t(r)];
        const RowPlace place = place_of(row);
        const int y = g_list.y(r);
        const bool row_chosen = g_focus == Focus::kRows && r == g_list.row;
        const bool choosing = g_focus == Focus::kValues && r == g_list.row;
        row_bar(listed, kBarLeft, kBarRight, y);
        if (row.kind == Kind::kAction) {
            const int width = kValuesRight - kLabelX;
            const bool usable = row.can_choose();
            boxed_word(listed, kLabelX, y, width, usable ? kLabel : kDim, in_text_language(row.status()),
                       usable ? kLabelText : kDimText, row_chosen);
            if (const int done = row.progress ? row.progress() : 0; done > 0) {
                listed.box(kLabelX, y, width * done / 100, kBoxHeight, kLit);
            }
            continue;
        }
        boxed_word(listed, kLabelX, y, place.label_width, kLabel, in_text_language(row.name), kLabelText,
                   row_chosen);
        const int value = row.get();
        const bool usable = row.can_choose();
        if (row.kind == Kind::kChoices) {
            for (int k = 0; k < row.count(); ++k) {
                const bool lit = k == value;
                boxed_word(listed, choice_x(place, k), y, choice_width_of(place, k), lit ? kLit : kDim,
                           in_text_language(row.values[size_t(k)]), lit ? kLitText : kDimText,
                           choosing && k == g_value);
            }
            continue;
        }
        // A list or a number shows the value in use, or the one being chosen, between arrows
        const int width = kValuesRight - place.values_left;
        const int shown = choosing ? g_value : value;
        const bool lit = row.can_choose(shown);
        boxed_word(listed, place.values_left, y, width, lit ? kLit : kDim, value_text(row, shown, digits),
                   lit ? kLitText : kDimText, choosing);
        if (usable) {
            value_arrows(place.values_left, kValuesRight, y, choosing, shown > 0, shown < row.last());
        }
    }
    listed.link();
    if (g_focus == Focus::kQuestion) {
        for (int k = 0; k < 2; ++k) {
            boxed_word(shapes, k == 0 ? kYesX : kNoX, kAnswerY, kAnswerWidth, kDim,
                       in_text_language(k == 0 ? u"Yes" : u"No"), kDimText,
                       (k == 0) == g_yes);
        }
    }
    if (const HelpFrom from = help_from(); from != g_help_from) {
        g_help_from = from;
        g_help.show(current_help());
    }
    g_help.draw(kHelpX, kHelpTop, kHelpWidth, kHelpLines, kHelpStep);
    shapes.link(4);
    if (g_focus == Focus::kQuitting && g_circle_ticks >= 0) {
        const int width_scale = (g_screenMode >> 1) + 1, height_scale = ((g_screenMode + 1) >> 1) + 1;
        BeginScreenOverlay(layer(2));
        DrawClosingCircleUI(circle_count(), circle_start(), width_scale * 160, height_scale * 120,
                            12 - (g_screenMode == 1), 320);
        EndScreenOverlay();
    }
}

void leave(SubScreenMenu* menu)
{
    PlayGameSound(SOUND_MENU_CANCEL);
    menu->navigation.menu.page = 2;
}

void choose_tab(int tab)
{
    if (tab == g_tab && g_focus == Focus::kPages) {
        return;
    }
    g_focus = Focus::kPages;
    g_tab = tab;
    if (tab < kPageCount && tab != g_page) {
        g_page = tab;
        g_list.reset();
    }
    PlayGameSound(SOUND_MENU_CURSOR);
}

void choose_row(int row, int way = 0)
{
    if (row == g_list.row && g_focus == Focus::kRows) {
        return;
    }
    g_focus = Focus::kRows;
    g_list.choose(row, way);
    PlayGameSound(SOUND_MENU_CURSOR);
}

const Row& chosen_row()
{
    return g_pages[size_t(g_page)].rows[size_t(g_list.row)];
}

// Starts choosing a value of the chosen setting, from the one in use
void start_choosing()
{
    const Row& row = chosen_row();
    if (!row.can_choose()) {
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    if (row.kind == Kind::kAction) {
        row.set(0);
        PlayGameSound(SOUND_MENU_CONFIRM);
        return;
    }
    g_focus = Focus::kValues;
    g_value = g_value_before = std::clamp(row.get(), 0, row.count() - 1);
    PlayGameSound(SOUND_MENU_CONFIRM);
}

void move_value(int value)
{
    const Row& row = chosen_row();
    if (row.kind == Kind::kChoices) {
        value = (value + row.count()) % row.count();
    } else if (value > g_value && value > row.last()) {
        return;
    } else {
        value = std::clamp(value, 0, row.last());
    }
    if (value == g_value) {
        return;
    }
    g_value = value;
    if (row.live) {
        row.set(value);
    }
    PlayGameSound(SOUND_MENU_CURSOR);
}

// The value chosen is put in use (it already is for those that are heard as they are chosen)
void confirm_value()
{
    const Row& row = chosen_row();
    if (!row.can_choose(g_value)) {
        PlayGameSound(SOUND_MENU_CANCEL);
        return;
    }
    if (g_value != row.get()) {
        row.set(g_value);
    }
    g_focus = Focus::kRows;
    PlayGameSound(SOUND_MENU_CONFIRM);
}

void cancel_value()
{
    const Row& row = chosen_row();
    if (row.live && row.get() != g_value_before) {
        row.set(g_value_before);
    }
    g_focus = Focus::kRows;
    PlayGameSound(SOUND_MENU_CANCEL);
}

void answer(bool yes)
{
    if (yes) {
        for (const Row& row : g_pages[size_t(g_page)].rows) {
            if (row.get() != row.fallback) {
                row.set(row.fallback);
            }
        }
    }
    PlayGameSound(yes ? SOUND_MENU_CONFIRM : SOUND_MENU_CANCEL);
    g_focus = Focus::kPages;
}

// Confirming in the left column opens a page's settings or the question about the defaults, or leaves
void act_on_tab(SubScreenMenu* menu)
{
    if (g_tab == kBackTab) {
        leave(menu);
        return;
    }
    if (g_tab == kQuitTab) {
        g_quit_box = OpenMessageBox(-1, g_englishVersion ? g_quit_question_us : g_quit_question_japanese, 0);
        if (g_quit_box < 0) {
            PlayGameSound(SOUND_MENU_CANCEL);
            return;
        }
        g_focus = Focus::kQuitting;
        g_circle_ticks = -1;
    } else if (g_tab == kDefaultTab) {
        g_focus = Focus::kQuestion;
        g_yes = false;
    } else if (!g_pages[size_t(g_page)].rows.empty()) {
        g_focus = Focus::kRows;
        g_list.reset();
    }
    PlayGameSound(SOUND_MENU_CONFIRM);
}

// While a value is being chosen, pointing at a choice moves to it and a click puts it in use. A list's arrows
// step through it, and a right click or a click elsewhere cancels.
void point_at_values(const game_input::Pointer& pointer)
{
    const Row& row = chosen_row();
    const RowPlace place = place_of(row);
    const int top = g_list.y(g_list.row);
    if (pointer.wheel != 0) {
        move_value(g_value - pointer.wheel);
    }
    if (pointer.back) {
        cancel_value();
        return;
    }
    if (!pointer.over) {
        return;
    }
    const float x = pointer.x, y = pointer.y;
    if (row.kind == Kind::kChoices) {
        for (int k = 0; k < row.count(); ++k) {
            if (inside(x, y, choice_x(place, k), top, choice_width_of(place, k), kBoxHeight)) {
                game_input::want_hand();
                if (pointer.moved) {
                    move_value(k);
                }
                if (pointer.clicked) {
                    g_value = k;
                    confirm_value();
                }
                return;
            }
        }
    } else if (inside(x, y, place.values_left, top, kValuesRight - place.values_left, kBoxHeight)) {
        game_input::want_hand();
        if (pointer.clicked) {
            if (x < float(place.values_left + kArrowWidth)) {
                move_value(g_value - 1);
            } else if (x >= float(kValuesRight - kArrowWidth)) {
                move_value(g_value + 1);
            } else {
                confirm_value();
            }
        }
        return;
    }
    if (pointer.clicked) {
        cancel_value();
    }
}

// Otherwise pointing chooses, a click acts, the wheel moves the cursor and a right click goes back
void use_pointer(SubScreenMenu* menu)
{
    const game_input::Pointer& pointer = game_input::pointer();
    if (g_focus == Focus::kValues) {
        point_at_values(pointer);
        return;
    }
    const Page& page = g_pages[size_t(g_page)];
    const int rows = int(page.rows.size());
    if (pointer.wheel != 0 && g_focus == Focus::kRows && rows > 0) {
        choose_row(std::clamp(g_list.row - pointer.wheel, 0, rows - 1));
    } else if (pointer.wheel != 0 && g_focus == Focus::kPages) {
        choose_tab(std::clamp(g_tab - pointer.wheel, 0, kTabs - 1));
    }
    if (pointer.back) {
        if (g_focus == Focus::kQuestion) {
            answer(false);
        } else if (g_focus == Focus::kRows) {
            g_focus = Focus::kPages;
            PlayGameSound(SOUND_MENU_CANCEL);
        } else {
            leave(menu);
        }
        return;
    }
    if (!pointer.over) {
        return;
    }
    const float x = pointer.x, y = pointer.y;
    if (g_focus == Focus::kQuestion) {
        for (int k = 0; k < 2; ++k) {
            if (inside(x, y, k == 0 ? kYesX : kNoX, kAnswerY, kAnswerWidth, kBoxHeight)) {
                game_input::want_hand();
                if (pointer.moved && (k == 0) != g_yes) {
                    g_yes = k == 0;
                    PlayGameSound(SOUND_MENU_CURSOR);
                }
                if (pointer.clicked) {
                    answer(k == 0);
                }
            }
        }
        return;
    }
    for (int tab = 0; tab < kTabs; ++tab) {
        if (!inside(x, y, kTabX, tab_y(tab), kTabWidth, kBoxHeight)) {
            continue;
        }
        game_input::want_hand();
        if (pointer.moved || pointer.clicked) {
            choose_tab(tab);
        }
        if (pointer.clicked) {
            act_on_tab(menu);
        }
        return;
    }
    for (int r = g_list.first_in_view(); r < g_list.end_in_view(rows); ++r) {
        const int top = g_list.y(r);
        if (!inside(x, y, kListLeft, kListTop, kListWidth, kListHeight) ||
            !inside(x, y, kLabelX, top, kValuesRight - kLabelX, kBoxHeight)) {
            continue;
        }
        const Row& row = page.rows[size_t(r)];
        if (row.can_choose()) {
            game_input::want_hand();
        }
        if (pointer.moved) {
            choose_row(r);
        }
        if (!pointer.clicked) {
            return;
        }
        choose_row(r);
        const RowPlace place = place_of(row);
        for (int k = 0; row.kind == Kind::kChoices && k < row.count(); ++k) {
            if (inside(x, y, choice_x(place, k), top, choice_width_of(place, k), kBoxHeight)) {
                g_value = k;
                confirm_value();
                return;
            }
        }
        start_choosing();
        return;
    }
}

// The message box takes the buttons and the pointer until answered; Yes is its second choice. Then the screen
// closes in the game's circle while the music fades.
void quit_when_answered()
{
    if (g_circle_ticks < 0) {
        if (GetMessageBoxStatus(g_quit_box) != 0) {
            return;
        }
        const uint32_t answer = (g_messageGlobalFlags & MESSAGE_CHOICE_MASK(g_quit_box)) >> (g_quit_box << 2);
        if (answer != 1) {
            g_focus = Focus::kPages;
            return;
        }
        g_circle_ticks = 0;
        // The fade takes a step a frame, so it is scaled to last about as long as the circle, on frames of 2
        // ticks
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273 * g_ticksPerFrame / 2, 0);
        return;
    }
    if (circle_count() == 0) {
        g_quitRequested = 1;
        return;
    }
    g_circle_ticks += g_ticksPerFrame;
}

void run(SubScreenMenu* menu)
{
    if (g_focus == Focus::kQuitting) {
        quit_when_answered();
        return;
    }
    // A held number keeps moving, since the slider has many more steps than the game's bar
    const bool number = g_focus == Focus::kValues && chosen_row().kind == Kind::kNumber;
    auto [confirm, cancel, pressed, down, across] = menu_look::menu_pad(g_slide, number);
    switch (g_focus) {
    case Focus::kPages:
        if (down != 0) {
            choose_tab((g_tab + down + kTabs) % kTabs);
        }
        if (pressed & confirm) {
            act_on_tab(menu);
            return;
        }
        if (pressed & cancel) {
            leave(menu);
            return;
        }
        break;
    case Focus::kRows: {
        const int rows = int(g_pages[size_t(g_page)].rows.size());
        if (down != 0) {
            choose_row((g_list.row + down + rows) % rows, down);
        }
        if (pressed & confirm) {
            start_choosing();
            return;
        }
        if (pressed & cancel) {
            g_focus = Focus::kPages;
            PlayGameSound(SOUND_MENU_CANCEL);
            return;
        }
        break;
    }
    case Focus::kValues:
        if (across != 0) {
            move_value(g_value + across);
        }
        if (pressed & confirm) {
            confirm_value();
            return;
        }
        if (pressed & cancel) {
            cancel_value();
            return;
        }
        break;
    case Focus::kQuestion:
        if (across != 0) {
            g_yes = !g_yes;
            PlayGameSound(SOUND_MENU_CURSOR);
        }
        if (pressed & (confirm | cancel)) {
            answer((pressed & confirm) && g_yes);
            return;
        }
        break;
    case Focus::kQuitting:
        break;
    }
    use_pointer(menu);
}

}  // namespace

namespace options_page {

void connect(Settings& settings, std::vector<std::pair<int, int>> resolutions, std::pair<int, int> screen,
             Renderer newest_renderer)
{
    g_settings = &settings;
    g_newest_renderer = newest_renderer;
    g_resolutions = std::move(resolutions);
    g_screen = screen;
    g_resolution_names.clear();
    for (const auto& [width, height] : g_resolutions) {
        const std::string name = std::to_string(width) + "x" + std::to_string(height);
        g_resolution_names.emplace_back(name.begin(), name.end());
    }
    g_pages.clear();
}

bool take_changes()
{
    const bool changed = g_changed;
    g_changed = false;
    return changed;
}


}  // namespace options_page

extern "C" void UseGameOptions(void)
{
    const Settings& settings = settings_in_use();
    UseSoundDetail(settings.far_sound);
    auto level = [](int percent) {
        return static_cast<signed char>(std::lround(std::clamp(percent, 0, 100) * 127.0 / 100));
    };
    g_gameplayState.buttonSettings.values.invertLook = settings.reverse_camera ? 0 : 1;
    g_gameplayState.buttonSettings.values.vibrationOff = settings.vibration ? 0 : 1;
    g_gameplayState.autoLockSettings.values.mainWeaponAutoLockOn = settings.buster_auto_lock_on ? 1 : 0;
    g_gameplayState.autoLockSettings.values.specialWeaponAutoLockOn = settings.weapon_auto_lock_on ? 1 : 0;
    g_gameplayState.monoSound = settings.mono_sound ? 1 : 0;
    g_gameplayState.messageRubyEnabled = game_data::text_language() == Language::kJapanese ? 1 : 0;
    g_audioState.musicVolume = level(settings.music_volume);
    g_audioState.effectsVolume = level(settings.effects_volume);
}

extern "C" int RunOptionsPage(void* opened)
{
    auto* const menu = static_cast<SubScreenMenu*>(opened);
    if (g_pages.empty() || (menu->navigation.menu.page == 0 && menu->navigation.menu.step == 0)) {
        make_pages();
    }
    g_list.run();
    if (menu->navigation.menu.page == 1) {
        if (controls_screen::is_open()) {
            controls_screen::run();
        } else {
            run(menu);
        }
    } else if (menu->navigation.menu.page == 0 || menu->navigation.menu.page == 2) {
        if (menu->navigation.menu.page == 0 && menu->navigation.menu.step == 0) {
            controls_screen::close();
            g_focus = Focus::kPages;
            g_tab = g_page = 0;
            g_list.reset();
            g_help.clear();
            ResetMessageBox(0, 1);  // the help of the page chosen before; this page writes its own
        }
        // Opening and leaving, as the game does them
        const int page = menu->navigation.menu.page;
        g_optionsPageSteps[page](menu);
    }
    if (controls_screen::is_open()) {
        controls_screen::draw(menu);
    } else {
        draw(menu);
    }
    menu->cursor = menu->savedCursor;
    return 1;
}
