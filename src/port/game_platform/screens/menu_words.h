#pragma once
#include <string>
#include <string_view>

namespace menu_words {

struct Words {
    std::u16string_view english, japanese;
};

// Every word of the options page and its screens, in English and Japanese. TODO: Add the Japanese
// translations.

// The options page's left column
constexpr Words kControls{u"Controls", u""};
constexpr Words kControlsHelp{u"Set controller options.", u""};
constexpr Words kSound{u"Sound", u""};
constexpr Words kSoundHelp{u"Set sound options.", u""};
constexpr Words kDisplay{u"Display", u""};
constexpr Words kDisplayHelp{u"Set display options.", u""};
constexpr Words kGraphics{u"Graphics", u""};
constexpr Words kGraphicsHelp{u"Set graphics options.", u""};
constexpr Words kGame{u"Game", u""};
constexpr Words kGameHelp{u"Set game options.", u""};
constexpr Words kLanguage{u"Language", u""};
constexpr Words kLanguageHelp{u"Set language options.", u""};
constexpr Words kDefault{u"Default", u""};
constexpr Words kDefaultHelp{u"Restore {} options to their default settings.", u""};
constexpr Words kAreYouSure{u"Are you sure?", u""};
constexpr Words kYes{u"Yes", u""};
constexpr Words kNo{u"No", u""};
constexpr Words kBack{u"Back", u""};
constexpr Words kBackHelp{u"Close this screen.", u""};
constexpr Words kQuit{u"Quit", u""};
constexpr Words kQuitHelp{u"Quit the game.", u""};

// Controls
constexpr Words kRemapping{u"Remapping", u""};
constexpr Words kRemappingHelp{u"Remap the controls.", u""};
constexpr Words kCamera{u"Camera", u""};
constexpr Words kReverse{u"Reverse", u""};
constexpr Words kNormal{u"Normal", u""};
constexpr Words kReverseCameraHelp{u"Push down to look up and up to look down.", u""};
constexpr Words kNormalCameraHelp{u"Push up to look up and down to look down.", u""};
constexpr Words kBusterLockOn{u"Buster lock-on", u""};
constexpr Words kWeaponLockOn{u"Weapon lock-on", u""};
constexpr Words kManual{u"Manual", u""};
constexpr Words kAuto{u"Auto", u""};
constexpr Words kManualLockOnHelp{u"Press the lock-on button to lock on.", u""};
constexpr Words kAutoLockOnHelp{u"Lock on even when the lock-on button isn't pressed.", u""};
constexpr Words kVibration{u"Vibration", u""};
constexpr Words kOn{u"ON", u""};
constexpr Words kOff{u"OFF", u""};
constexpr Words kVibrationOnHelp{u"Set controller vibration ON.", u""};
constexpr Words kVibrationOffHelp{u"Set controller vibration OFF.", u""};

// Sound
constexpr Words kMusic{u"Music", u""};
constexpr Words kMusicHelp{u"Adjust music volume.", u""};
constexpr Words kEffects{u"Effects", u""};
constexpr Words kEffectsHelp{u"Adjust sound effect volume.", u""};
constexpr Words kCutscenes{u"Cutscenes", u""};
constexpr Words kCutscenesHelp{u"Adjust cutscene volume.", u""};
constexpr Words kOutput{u"Output", u""};
constexpr Words kStereo{u"Stereo", u""};
constexpr Words kMono{u"Mono", u""};
constexpr Words kStereoHelp{u"Set sound output to stereo.", u""};
constexpr Words kMonoHelp{u"Set sound output to monaural.", u""};
constexpr Words kSoundDetail{u"Sound detail", u""};
constexpr Words kDetailedSoundHelp{u"Use enhanced sound details.", u""};
constexpr Words kOriginalSoundHelp{u"Use the original sound details.", u""};

// Display
constexpr Words kScreen{u"Screen", u""};
constexpr Words kWindow{u"Window", u""};
constexpr Words kBorderless{u"Borderless", u""};
constexpr Words kFullscreen{u"Fullscreen", u""};
constexpr Words kWindowHelp{u"Play in windowed mode.", u""};
constexpr Words kBorderlessHelp{u"Play in borderless mode.", u""};
constexpr Words kFullscreenHelp{u"Play in exclusive fullscreen.", u""};
constexpr Words kResolution{u"Resolution", u""};
constexpr Words kResolutionHelp{u"Set the screen resolution.", u""};
constexpr Words kWindowResolutionHelp{u"In a window, the game is drawn at the window's size.", u""};
constexpr Words kInternalResolution{u"Internal resolution", u""};
constexpr Words kInternalResolutionHelp{u"Set how sharp the game is drawn. 100% draws it at the resolution.", u""};
constexpr Words kVsync{u"Vsync", u""};
constexpr Words kVsyncOnHelp{u"Set vsync ON.", u""};
constexpr Words kVsyncOffHelp{u"Set vsync OFF.", u""};
constexpr Words kFrameRate{u"Frame rate", u""};
constexpr Words kMatchScreen{u"Match screen", u""};
constexpr Words kFrameRateHelp{u"Set the frame rate limit.", u""};
constexpr Words kAspectRatio{u"Aspect ratio", u""};
constexpr Words kFill{u"Fill", u""};
constexpr Words kFillHelp{u"Fill the screen.", u""};
constexpr Words kOriginalShapeHelp{u"Keep the original 4:3 screen shape.", u""};

// Graphics
constexpr Words kEnhanced{u"Enhanced", u""};
constexpr Words kOriginal{u"Original", u""};
constexpr Words kCustom{u"Custom", u""};
constexpr Words kAllGraphicsHelp{u"Set all of these at once.", u""};
constexpr Words k3dPrecision{u"3D precision", u""};
constexpr Words kPrecise{u"Precise", u""};
constexpr Words k3dPrecisionHelp{u"Prevents geometry and textures from wobbling.", u""};
constexpr Words kStraightTextures{u"Straight textures", u""};
constexpr Words kStraightTexturesHelp{u"Prevents textures from bending on surfaces.", u""};
constexpr Words kDepthBuffer{u"Depth buffer", u""};
constexpr Words kDepthBufferHelp{u"Hide what is visible and what isn't.", u""};
constexpr Words kViewDistance{u"View distance", u""};
constexpr Words kFar{u"Far", u""};
constexpr Words kViewDistanceHelp{u"Increase the view distance.", u""};
constexpr Words kFog{u"Fog", u""};
constexpr Words kSmooth{u"Smooth", u""};
constexpr Words kFogHelp{u"Draw smoother fog with a shader.", u""};
constexpr Words kSharperEffects{u"Sharper effects", u""};
constexpr Words kSharperEffectsHelp{u"Draw effects in better detail.", u""};
constexpr Words kGroundDetail{u"Ground detail", u""};
constexpr Words kDetailed{u"Detailed", u""};
constexpr Words kGroundDetailHelp{u"Draw the ground in more detail.", u""};
constexpr Words kColorPrecision{u"Color precision", u""};
constexpr Words kColorPrecisionHelp{u"Draw in full colors instead of cutting them off.", u""};
constexpr Words kLetters{u"Letters", u""};
constexpr Words kSharp{u"Sharp", u""};
constexpr Words kLettersHelp{u"Draw the text in sharp letters.", u""};
constexpr Words kRenderer{u"Renderer", u""};
constexpr Words kVulkan12{u"Vulkan 1.2", u""};
constexpr Words kVulkan13{u"Vulkan 1.3", u""};
constexpr Words kVulkan14{u"Vulkan 1.4", u""};
constexpr Words kVulkan12Help{u"Render with Vulkan 1.2.", u""};
constexpr Words kVulkan13Help{u"Render with Vulkan 1.3.", u""};
constexpr Words kVulkan14Help{u"Render with Vulkan 1.4.", u""};
constexpr Words kUnsupportedRendererHelp{u"Your Graphics Card/Driver does not support this Renderer.", u""};

// Game
constexpr Words kUnderwater{u"Underwater", u""};
constexpr Words kUnderwater20FpsHelp{u"Play underwater at 20 FPS.", u""};
constexpr Words kUnderwater30FpsHelp{u"Play underwater at 30 FPS.", u""};
constexpr Words kUpgradePrices{u"Upgrade prices", u""};
constexpr Words kPs1PricesHelp{u"Use the PS1's weapon upgrade prices.", u""};
constexpr Words kPspPricesHelp{u"Use the PSP's weapon upgrade prices.", u""};
constexpr Words kBugFixes{u"Bug fixes", u""};
constexpr Words kBugFixesOnHelp{u"Fix bugs of the original game.", u""};
constexpr Words kBugFixesOffHelp{u"Keep the original game's bugs.", u""};
constexpr Words kDebugTools{u"Debug tools", u""};
constexpr Words kDebugToolsOnHelp{u"Use the debug tools.", u""};
constexpr Words kDebugToolsOffHelp{u"Hide the debug tools.", u""};
constexpr Words kMoveSaves{u"Import/Export saves", u""};
constexpr Words kMoveSavesHelp{u"Import or export saves from/to a PS1 memory card.", u""};

// Language
constexpr Words kText{u"Text", u""};
constexpr Words kEnglish{u"English", u""};
constexpr Words kJapanese{u"Japanese", u""};
constexpr Words kEnglishTextHelp{u"Show the text in English. This will also change the menu button layout.", u""};
constexpr Words kJapaneseTextHelp{u"Show the text in Japanese. This will also change the menu button layout.", u""};
constexpr Words kVoices{u"Voices & cutscenes", u""};
constexpr Words kEnglishVoicesHelp{u"Play the voices and cutscenes in English.", u""};
constexpr Words kJapaneseVoicesHelp{u"Play the voices and cutscenes in Japanese.", u""};
constexpr Words kMaps{u"Maps & Textures", u""};
constexpr Words kEnglishMapsHelp{u"Use the English version's maps and textures.", u""};
constexpr Words kJapaneseMapsHelp{u"Use the Japanese version's maps and textures.", u""};
constexpr Words kNeedsEnglishDisc{u"Import the English disc first.", u""};
constexpr Words kNeedsJapaneseDisc{u"Import the Japanese disc first.", u""};
constexpr Words kSubtitles{u"Subtitles", u""};
constexpr Words kNoSubtitles{u"Off", u""};
constexpr Words kNoSubtitlesHelp{u"Hide the subtitles.", u""};
constexpr Words kEnglishSubtitlesHelp{u"Show English subtitles.", u""};
constexpr Words kJapaneseSubtitlesHelp{u"Show Japanese subtitles.", u""};
constexpr Words kSubtitlesNotFound{u"No subtitles were found.", u""};
constexpr Words kImportEnglishDisc{u"Import English disc", u""};
constexpr Words kImportJapaneseDisc{u"Import Japanese disc", u""};
constexpr Words kImportEnglishDiscHelp{u"Import the English disc.", u""};
constexpr Words kImportJapaneseDiscHelp{u"Import the Japanese disc.", u""};
constexpr Words kImporting{u"Importing {}%", u""};
constexpr Words kImportingHelp{u"Copying the game's files from the disc.", u""};
constexpr Words kBothDiscs{u"Both discs imported", u""};
constexpr Words kBothDiscsHelp{u"Both discs are imported.", u""};
constexpr Words kHasEnglishDisc{u"The English disc is already imported.", u""};
constexpr Words kHasJapaneseDisc{u"The Japanese disc is already imported.", u""};
constexpr Words kNotADisc{u"This file can't be read as a disc image.", u""};
constexpr Words kOtherGame{u"This isn't a PS1 disc of Mega Man Legends 2.", u""};
constexpr Words kOtherVersion{u"This version is unsupported: please import the US or Japanese version.", u""};
constexpr Words kEuropeanVersion{
    u"The European version is unsupported: please import the US or Japanese version.", u""};
constexpr Words kModifiedDisc{u"This disc is modified: please import a copy of the original disc.", u""};
constexpr Words kLostVoices{u"This image has lost the voices: please import a BIN/CUE copy of the disc.", u""};
constexpr Words kDamagedImage{u"This disc image is damaged: please copy the disc again.", u""};
constexpr Words kNoSpace{u"There isn't enough free space.", u""};
constexpr Words kCantWriteData{u"The files can't be written to the data folder.", u""};

// The controls screen
constexpr Words kKeyboard{u"Keyboard", u""};
constexpr Words kController{u"Controller", u""};
constexpr Words kMouseLookOn{u"On", u""};
constexpr Words kMouseLookOff{u"Off", u""};
constexpr Words kMoveForward{u"Move forward", u""};
constexpr Words kMoveForwardHelp{u"Move forward.", u""};
constexpr Words kMoveBackward{u"Move backward", u""};
constexpr Words kMoveBackwardHelp{u"Move backward.", u""};
constexpr Words kMoveLeft{u"Move left", u""};
constexpr Words kMoveLeftHelp{u"Move to the left.", u""};
constexpr Words kMoveRight{u"Move right", u""};
constexpr Words kMoveRightHelp{u"Move to the right.", u""};
constexpr Words kTurnLeft{u"Turn left", u""};
constexpr Words kTurnLeftHelp{u"Turn to the left.", u""};
constexpr Words kTurnRight{u"Turn right", u""};
constexpr Words kTurnRightHelp{u"Turn to the right.", u""};
constexpr Words kMovement{u"Movement", u""};
constexpr Words kMovementHelp{u"Move with a stick.", u""};
constexpr Words kJump{u"Jump", u""};
constexpr Words kJumpHelp{u"Jump.", u""};
constexpr Words kShoot{u"Shoot", u""};
constexpr Words kShootHelp{u"Fire the buster.", u""};
constexpr Words kSpecialWeapon{u"Special weapon", u""};
constexpr Words kSpecialWeaponHelp{u"Use the special weapon.", u""};
constexpr Words kLockOn{u"Lock on", u""};
constexpr Words kLockOnHelp{u"Lock on to a target.", u""};
constexpr Words kInteract{u"Interact", u""};
constexpr Words kInteractHelp{u"Talk, examine and open doors. Hold it to use the Jet Skates.", u""};
constexpr Words kAimMode{u"Aim mode", u""};
constexpr Words kAimModeHelp{u"Stand still and aim freely.", u""};
constexpr Words kLookUp{u"Look up", u""};
constexpr Words kLookUpHelp{u"Look up.", u""};
constexpr Words kLookDown{u"Look down", u""};
constexpr Words kLookDownHelp{u"Look down.", u""};
constexpr Words kLook{u"Look", u""};
constexpr Words kLookHelp{u"Turn and look with a stick or the mouse.", u""};
constexpr Words kCenterView{u"Center view", u""};
constexpr Words kCenterViewHelp{u"Level the view.", u""};
constexpr Words kPause{u"Pause", u""};
constexpr Words kPauseHelp{u"Pause the game.", u""};
constexpr Words kMenu{u"Menu", u""};
constexpr Words kMenuHelp{u"Open the items, equipment and map.", u""};
constexpr Words kMouseLook{u"Mouse look", u""};
constexpr Words kMouseLookHelp{u"Turn and look with the mouse.", u""};
constexpr Words kMouseSensitivity{u"Mouse sensitivity", u""};
constexpr Words kMouseSensitivityHelp{u"Set how fast the mouse turns and looks.", u""};
constexpr Words kResetControls{u"Reset to defaults", u""};
constexpr Words kResetControlsHelp{u"Restore the default controls.", u""};
constexpr Words kMoveStick{u"Move the stick to use.", u""};
constexpr Words kPressKey{u"Press the key or mouse button to use.", u""};
constexpr Words kPressButton{u"Press the button to use.", u""};
constexpr Words kPressToClear{u"{} Press □ or Delete to clear it.", u""};

// The saves screen
constexpr Words kImport{u"Import", u""};
constexpr Words kImportHelp{u"Import the saves from a PS1 memory card file.", u""};
constexpr Words kImported{u"The saves were imported.", u""};
constexpr Words kNoNewSaves{u"There are no new saves in this file.", u""};
constexpr Words kCouldNotImport{u"Could not write the saves.", u""};
constexpr Words kExportUs{u"Export (US)", u""};
constexpr Words kExportUsHelp{u"Export the selected saves for the US version.", u""};
constexpr Words kExportJapanese{u"Export (JP)", u""};
constexpr Words kExportJapaneseHelp{u"Export the selected saves for the Japanese version.", u""};
constexpr Words kSelectSaves{u"Select up to 5 saves to export.", u""};
constexpr Words kExported{u"The saves were exported.", u""};
constexpr Words kCouldNotExport{u"Could not write the memory card file.", u""};

std::u16string_view in_text_language(const Words& words);
std::u16string in_text_language(const Words& words, std::u16string_view inserted);

}  // namespace menu_words
