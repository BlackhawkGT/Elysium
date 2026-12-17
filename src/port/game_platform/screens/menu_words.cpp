#include "game_platform/screens/menu_words.h"

#include "game_platform/game_prefix.h"

#include <unordered_map>

namespace {

struct Words {
    std::u16string_view english, japanese;
};

// Every word of the options page and the controls screen, in English and Japanese. TODO: Add the Japanese
// translations.
constexpr Words kWords[] = {
    // The options page's left column
    {u"Controls", u""},
    {u"Set controller options.", u""},
    {u"Sound", u""},
    {u"Set sound options.", u""},
    {u"Display", u""},
    {u"Set display options.", u""},
    {u"Graphics", u""},
    {u"Set graphics options.", u""},
    {u"Game", u""},
    {u"Set game options.", u""},
    {u"Language", u""},
    {u"Set language options.", u""},
    {u"Default", u""},
    {u"Restore {} options to their default settings.", u""},
    {u"Are you sure?", u""},
    {u"Yes", u""},
    {u"No", u""},
    {u"Back", u""},
    {u"Close this screen.", u""},
    {u"Quit", u""},
    {u"Quit the game.", u""},

    // Controls
    {u"Remapping", u""},
    {u"Remap the controls.", u""},
    {u"Camera", u""},
    {u"Reverse", u""},
    {u"Normal", u""},
    {u"Push down to look up and up to look down.", u""},
    {u"Push up to look up and down to look down.", u""},
    {u"Buster lock-on", u""},
    {u"Weapon lock-on", u""},
    {u"Manual", u""},
    {u"Auto", u""},
    {u"Press the lock-on button to lock on.", u""},
    {u"Lock on even when the lock-on button isn't pressed.", u""},
    {u"Vibration", u""},
    {u"ON", u""},
    {u"OFF", u""},
    {u"Set controller vibration ON.", u""},
    {u"Set controller vibration OFF.", u""},

    // Sound
    {u"Music", u""},
    {u"Adjust music volume.", u""},
    {u"Effects", u""},
    {u"Adjust sound effect volume.", u""},
    {u"Cutscenes", u""},
    {u"Adjust cutscene volume.", u""},
    {u"Output", u""},
    {u"Stereo", u""},
    {u"Mono", u""},
    {u"Set sound output to stereo.", u""},
    {u"Set sound output to monaural.", u""},

    // Display
    {u"Screen", u""},
    {u"Window", u""},
    {u"Borderless", u""},
    {u"Fullscreen", u""},
    {u"Play in windowed mode.", u""},
    {u"Play in borderless mode.", u""},
    {u"Play in exclusive fullscreen.", u""},
    {u"Resolution", u""},
    {u"Set the screen resolution.", u""},
    {u"In a window, the game is drawn at the window's size.", u""},
    {u"Internal resolution", u""},
    {u"Set how sharp the game is drawn. 100% draws it at the resolution.", u""},
    {u"Vsync", u""},
    {u"Set vsync ON.", u""},
    {u"Set vsync OFF.", u""},
    {u"Frame rate", u""},
    {u"Match screen", u""},
    {u"Set the frame rate limit.", u""},
    {u"Aspect ratio", u""},
    {u"Fill", u""},
    {u"Fill the screen.", u""},
    {u"Keep the original 4:3 screen shape.", u""},

    // Graphics
    {u"Enhanced", u""},
    {u"Original", u""},
    {u"Custom", u""},
    {u"Set all of these at once.", u""},
    {u"3D precision", u""},
    {u"Precise", u""},
    {u"Prevents geometry and textures from wobbling.", u""},
    {u"Straight textures", u""},
    {u"Prevents textures from bending on surfaces.", u""},
    {u"Depth buffer", u""},
    {u"Hide what is visible and what isn't.", u""},
    {u"View distance", u""},
    {u"Far", u""},
    {u"Increase the view distance.", u""},
    {u"Fog", u""},
    {u"Smooth", u""},
    {u"Draw smoother fog with a shader.", u""},
    {u"Sharper effects", u""},
    {u"Draw effects in better detail.", u""},
    {u"Ground detail", u""},
    {u"Detailed", u""},
    {u"Draw the ground in more detail.", u""},
    {u"Color precision", u""},
    {u"Draw in full colors instead of cutting them off.", u""},
    {u"Letters", u""},
    {u"Sharp", u""},
    {u"Draw the text in sharp letters.", u""},
    {u"Renderer", u""},
    {u"Vulkan 1.2", u""},
    {u"Vulkan 1.3", u""},
    {u"Vulkan 1.4", u""},
    {u"Render with Vulkan 1.2.", u""},
    {u"Render with Vulkan 1.3.", u""},
    {u"Render with Vulkan 1.4.", u""},
    {u"Your Graphics Card/Driver does not support this Renderer.", u""},

    // Game
    {u"Underwater", u""},
    {u"Play underwater at 20 FPS.", u""},
    {u"Play underwater at 30 FPS.", u""},
    {u"Upgrade prices", u""},
    {u"Use the PS1's weapon upgrade prices.", u""},
    {u"Use the PSP's weapon upgrade prices.", u""},
    {u"Bug fixes", u""},
    {u"Fix bugs of the original game.", u""},
    {u"Keep the original game's bugs.", u""},
    {u"Debug tools", u""},
    {u"Use the debug tools.", u""},
    {u"Hide the debug tools.", u""},

    // Language
    {u"Text", u""},
    {u"English", u""},
    {u"Japanese", u""},
    {u"Show the text in English. This will also change the menu button layout.", u""},
    {u"Show the text in Japanese. This will also change the menu button layout.", u""},
    {u"Voices & cutscenes", u""},
    {u"Play the voices and cutscenes in English.", u""},
    {u"Play the voices and cutscenes in Japanese.", u""},
    {u"Maps & Textures", u""},
    {u"Use the English version's maps and textures.", u""},
    {u"Use the Japanese version's maps and textures.", u""},
    {u"Import the English disc first.", u""},
    {u"Import the Japanese disc first.", u""},
    {u"Subtitles", u""},
    {u"Off", u""},
    {u"Hide the subtitles.", u""},
    {u"Show English subtitles.", u""},
    {u"Show Japanese subtitles.", u""},
    {u"No subtitles were found.", u""},
    {u"Import English disc", u""},
    {u"Import Japanese disc", u""},
    {u"Import the English disc.", u""},
    {u"Import the Japanese disc.", u""},
    {u"Importing {}%", u""},
    {u"Copying the game's files from the disc.", u""},
    {u"Both discs imported", u""},
    {u"Both discs are imported.", u""},
    {u"The English disc is already imported.", u""},
    {u"The Japanese disc is already imported.", u""},
    {u"This file can't be read as a disc image.", u""},
    {u"This isn't a PS1 disc of Mega Man Legends 2.", u""},
    {menu_words::kOtherVersion, u""},
    {menu_words::kEuropeanVersion, u""},
    {menu_words::kModifiedDisc, u""},
    {menu_words::kLostVoices, u""},
    {menu_words::kDamagedImage, u""},
    {u"There isn't enough free space.", u""},
    {u"The files can't be written to the data folder.", u""},

    // The controls screen
    {u"Keyboard", u""},
    {u"Controller", u""},
    {u"On", u""},
    {u"Move forward", u""},
    {u"Move forward.", u""},
    {u"Move backward", u""},
    {u"Move backward.", u""},
    {u"Move left", u""},
    {u"Move to the left.", u""},
    {u"Move right", u""},
    {u"Move to the right.", u""},
    {u"Turn left", u""},
    {u"Turn to the left.", u""},
    {u"Turn right", u""},
    {u"Turn to the right.", u""},
    {u"Movement", u""},
    {u"Move with a stick.", u""},
    {u"Jump", u""},
    {u"Jump.", u""},
    {u"Shoot", u""},
    {u"Fire the buster.", u""},
    {u"Special weapon", u""},
    {u"Use the special weapon.", u""},
    {u"Lock on", u""},
    {u"Lock on to a target.", u""},
    {u"Interact", u""},
    {u"Talk, examine and open doors. Hold it to use the Jet Skates.", u""},
    {u"Aim mode", u""},
    {u"Stand still and aim freely.", u""},
    {u"Look up", u""},
    {u"Look up.", u""},
    {u"Look down", u""},
    {u"Look down.", u""},
    {u"Look", u""},
    {u"Turn and look with a stick or the mouse.", u""},
    {u"Center view", u""},
    {u"Level the view.", u""},
    {u"Pause", u""},
    {u"Pause the game.", u""},
    {u"Menu", u""},
    {u"Open the items, equipment and map.", u""},
    {u"Mouse look", u""},
    {u"Turn and look with the mouse.", u""},
    {u"Mouse sensitivity", u""},
    {u"Set how fast the mouse turns and looks.", u""},
    {u"Reset to defaults", u""},
    {u"Restore the default controls.", u""},
    {u"Move the stick to use.", u""},
    {u"Press the key or mouse button to use.", u""},
    {u"Press the button to use.", u""},
    {u"{} Press □ or Delete to clear it.", u""},
};

}  // namespace

namespace menu_words {

std::u16string_view in_text_language(std::u16string_view english)
{
    if (g_englishVersion) {
        return english;
    }
    static const std::unordered_map<std::u16string_view, std::u16string_view> japanese = [] {
        std::unordered_map<std::u16string_view, std::u16string_view> translated;
        for (const Words& words : kWords) {
            if (!words.japanese.empty()) {
                translated.emplace(words.english, words.japanese);
            }
        }
        return translated;
    }();
    const auto found = japanese.find(english);
    return found != japanese.end() ? found->second : english;
}

std::u16string in_text_language(std::u16string_view english, std::u16string_view inserted)
{
    std::u16string words(in_text_language(english));
    if (const size_t at = words.find(u"{}"); at != std::u16string::npos) {
        words.replace(at, 2, inserted);
    }
    return words;
}

}  // namespace menu_words
