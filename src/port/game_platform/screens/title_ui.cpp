// The title screen and its two menus, drawn from the game's state at every frame as each PS1 version draws
// them (COMMON/DEMO.BIN)
#include "game_platform/screens/ui_screens.h"

#include "game_platform/game_input.h"
#include "game_platform/game_objects.h"
#include "input/controller.h"
#include "platform/portable_math.h"

#include <algorithm>
#include <cstdio>
#include <cstring>

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4201)  // the game's unnamed structs inside unions
#endif
extern "C" {
#include "title_screen.h"
#include "game_macros.h"
#include "main_draw_commands.h"
#include "frame_counter.h"
#include "game_globals.h"
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

namespace {

constexpr int kBackground = TITLE_UI_BACKGROUND, kText = TITLE_UI_TEXT, kMenu = TITLE_UI_MENU,
              kDifficulty = TITLE_UI_DIFFICULTY, kParts = TITLE_UI_DIFFICULTY + 1;

// What the title's drawing functions see of the game, as the frame was built
struct TitleState {
    uint16_t fade;  // how bright the images are, 128 showing them as they are
    uint16_t timer;
    int8_t menu_choice;
    int8_t difficulty_choice;
    int8_t slide_frames;  // frames left of the arrow's slide to its choice
    uint8_t english;
    int16_t slide_from;
    uint16_t frame_counter;
    uint16_t highest_cleared;
    int8_t screen, step;  // which of the title's screens runs, and how far it has got
};

ui_screens::FrameStates<TitleState> g_parts[kParts];

// A piece of an image on its texture page, and where it goes
struct Piece {
    int16_t x, y, u, v, width, height;
};

// The copyright notice, from texture page 10. The second piece leaves out the empty last row, where the options
// screen's palette row (COMMON/SUBSCN.BIN, at (448, 255)) can lie.
constexpr Piece kCopyrightEnglish[] = {{64, 404, 0, 176, 256, 48}, {320, 416, 0, 224, 256, 31}};
constexpr Piece kCopyrightJapanese[] = {{64, 416, 0, 208, 256, 24}, {320, 416, 0, 232, 256, 23}};
// PRESS START BUTTON, from texture page 11, the same in both versions
constexpr Piece kPressStart[] = {{140, 336, 0, 176, 256, 40}, {396, 336, 0, 216, 104, 40}};

// The difficulty menu's words, EASY to VERY HARD, from texture page 12, each with where it goes, its width and
// where it is on the page chosen and not chosen
struct Word {
    int16_t x, y, width, chosen_u, chosen_v, u, v;
};
constexpr Word kDifficultiesEnglish[] = {{260, 272, 120, 0, 0, 0, 120},
                                         {224, 312, 192, 0, 40, 0, 160},
                                         {256, 352, 128, 120, 0, 120, 120},
                                         {216, 392, 208, 0, 80, 0, 200}};
constexpr Word kDifficultiesJapanese[] = {{256, 272, 128, 0, 0, 0, 120},
                                          {272, 312, 96, 128, 0, 128, 120},
                                          {240, 352, 160, 0, 40, 0, 160},
                                          {248, 392, 160, 0, 80, 0, 200}};

// The title menu's arrow is at x 180 in the Japanese version, 172 in the US one
constexpr int kMenuLeft = 212, kMenuTop = 272, kMenuWidth = 216, kRow = 40;

uint32_t grey(float brightness)
{
    const uint32_t level = uint32_t(brightness);
    return level | level << 8 | level << 16;
}

void draw_piece(const Piece& piece, uint32_t palette, uint32_t color)
{
    game_display::ui::sprite(piece.x, piece.y, piece.u, piece.v, piece.width, piece.height, palette, color);
}

// The difficulty menu starts higher the more words it shows
int difficulty_top(const TitleState& state)
{
    return 60 - std::min<int>(state.highest_cleared, 3) * 20;
}

int difficulty_words(const TitleState& state)
{
    return state.highest_cleared > 2 ? 4 : state.highest_cleared > 1 ? 3 : 2;
}

// The arrow's line, 40 pixels a choice, sliding from the choice before over 4 frames
float arrow_y(const TitleState& state, int choice, int top)
{
    return float(top + choice * kRow + (state.slide_from - choice) * state.slide_frames * 10 + 276);
}

// The arrow bobs by the frame counter over 64 frames; between frames it follows the sine itself, within half a
// pixel of the game's
float bob(const TitleState& now, const TitleState& before, float progress)
{
    if (!game_display::ui::frames_between()) {
        return float(rcossin_tbl[(now.frame_counter & 63) * 128] >> 10);
    }
    const float counter =
        float(now.frame_counter) - float(uint16_t(now.frame_counter - before.frame_counter)) * (1 - progress);
    return float(4 * portable_math::sin(double(counter) * portable_math::kTableAngleStep)) - 0.5f;
}

void draw_arrow(float x, float y, uint32_t color)
{
    game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(640, 0));
    game_display::ui::sprite(x, y, 224, 0, 32, 32, 0x7C01, color);
}

void draw_background(const TitleState& now, float fade)
{
    // Deep blue down to line 128, shading to pale blue at line 352
    auto shade = [fade](int full) { return uint32_t(fade * float(full) / 128); };
    const uint32_t top = shade(0x45) | shade(0x47) << 8 | shade(0xFF) << 16;
    const uint32_t bottom = shade(0xCF) | shade(0xFF) << 8 | shade(0xFF) << 16;
    game_display::ui::shaded_rectangle(0, 0, 640, 128, {top, top, top, top});
    game_display::ui::shaded_rectangle(0, 128, 640, 352, {top, top, bottom, bottom});
    game_display::ui::shaded_rectangle(0, 352, 640, 480, {bottom, bottom, bottom, bottom});
    // The logo, 8 bits a texel, from texture page 10 on at line 256
    const bool english = now.english != 0;
    const int pieces = english ? 5 : 4, left = english ? 48 : 80, height = english ? 240 : 224;
    for (int i = 0; i < pieces; ++i) {
        game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::k8BitColors |
                                       ps1_gpu::texture_page(640 + 64 * i, 256));
        const int width = i < pieces - 1 ? 128 : english ? 32 : 96;
        game_display::ui::sprite(float(left + i * 128), 32, 0, 0, width, height, 0x7DC0, grey(fade));
    }
}

void draw_text(const TitleState& now, float fade)
{
    game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(640, 0));
    for (const Piece& piece : now.english ? kCopyrightEnglish : kCopyrightJapanese) {
        draw_piece(piece, 0x7C02, grey(fade));
    }
    // It blinks with the title's countdown
    if (now.timer & 0x20) {
        game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(704, 0));
        for (const Piece& piece : kPressStart) {
            draw_piece(piece, 0x7C41, grey(fade));
        }
    }
}

void draw_menu(const TitleState& now, const TitleState& before, float progress, float fade)
{
    for (int i = 0; i < 4; ++i) {
        const bool chosen = i == now.menu_choice;
        game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither |
                                       ps1_gpu::texture_page(chosen ? 640 : 704, 0));
        draw_piece({kMenuLeft, int16_t(kMenuTop + i * kRow), 0, int16_t(i * kRow), kMenuWidth, kRow},
                   chosen ? 0x7C00 : 0x7C40, grey(fade));
    }
    const float y =
        ui_screens::between(arrow_y(before, before.menu_choice, 0), arrow_y(now, now.menu_choice, 0), progress);
    draw_arrow(float(now.english ? 172 : 180) + bob(now, before, progress), y, grey(fade));
}

void draw_difficulty(const TitleState& now, const TitleState& before, float progress, float fade)
{
    const Word* const words = now.english ? kDifficultiesEnglish : kDifficultiesJapanese;
    const int top = difficulty_top(now);
    game_display::ui::drawing_mode(game_display::kDrawingMode | ps1_gpu::kDither | ps1_gpu::texture_page(768, 0));
    for (int i = 0; i < difficulty_words(now); ++i) {
        const Word& word = words[i];
        const bool chosen = i == now.difficulty_choice;
        game_display::ui::sprite(word.x, float(top + word.y), chosen ? word.chosen_u : word.u,
                                 chosen ? word.chosen_v : word.v, word.width, kRow, chosen ? 0x7C80 : 0x7C83,
                                 grey(fade));
    }
    const float y = ui_screens::between(arrow_y(before, before.difficulty_choice, difficulty_top(before)),
                                        arrow_y(now, now.difficulty_choice, top), progress);
    draw_arrow(float(now.english ? 184 : 208) + bob(now, before, progress), y, grey(fade));
}

// The choice the mouse went onto, and whether a click on it confirms once the arrow is there
int g_pointed = -1;
bool g_confirm = false;
uint16_t g_last_buttons = 0;

bool inside(const game_input::Pointer& pointer, float left, float top, float width, float height)
{
    return pointer.over && pointer.x >= left && pointer.x < left + width && pointer.y >= top &&
           pointer.y < top + height;
}

// A menu as the mouse sees it
struct Choices {
    int count = 0;
    int choice = 0;
    Piece words[4] = {};
};

uint16_t pick(const Choices& choices, const game_input::Pointer& pointer, uint16_t cancel)
{
    int under = -1;
    for (int i = 0; i < choices.count; ++i) {
        const Piece& word = choices.words[i];
        if (inside(pointer, word.x, word.y, word.width, word.height)) {
            under = i;
        }
    }
    if (under >= 0) {
        game_input::want_hand();
    }
    if (pointer.back) {
        g_pointed = -1;
        g_confirm = false;
        return cancel;
    }
    if (pointer.clicked) {
        g_pointed = under;
        g_confirm = under >= 0;
    } else if (pointer.moved && !g_confirm && under >= 0) {
        // Swept over the words and off them, it still wants the last one it was on
        g_pointed = under;
    }
    if (g_confirm && g_pointed == choices.choice) {
        g_pointed = -1;
        g_confirm = false;
        return input::kStart;
    }
    return 0;
}

void forget_pointed()
{
    g_pointed = -1;
    g_confirm = false;
}

}  // namespace

namespace title_ui {

void draw(int part, const uint32_t* state, size_t words)
{
    if (part < 0 || part >= kParts || words * 4 < sizeof(TitleState)) {
        return;
    }
    TitleState taken;
    std::memcpy(&taken, state, sizeof(taken));
    g_parts[part].take(taken);
    const TitleState& now = g_parts[part].now();
    const TitleState& before = g_parts[part].before();
    const float progress = game_display::ui::progress();
    const float fade = ui_screens::between(before.fade, now.fade, progress);
    switch (part) {
    case kBackground:
        draw_background(now, fade);
        break;
    case kText:
        draw_text(now, fade);
        break;
    case kMenu:
        draw_menu(now, before, progress, fade);
        break;
    case kDifficulty:
        draw_difficulty(now, before, progress, fade);
        break;
    }
}

std::string describe(int part, const uint32_t* state, size_t words)
{
    if (part < 0 || part >= kParts || words * 4 < sizeof(TitleState)) {
        return "a part of the title screen, drawn at every frame from the game's state";
    }
    TitleState s;
    std::memcpy(&s, state, sizeof(s));
    char text[240];
    char slide[80] = "";
    if (s.slide_frames != 0) {
        std::snprintf(slide, sizeof(slide), ", the arrow sliding from choice %d (%d frames left)", s.slide_from,
                      s.slide_frames);
    }
    switch (part) {
    case kBackground:
        std::snprintf(text, sizeof(text),
                      "the title screen's background and logo, drawn at every frame from the game's state: "
                      "brightness %u",
                      s.fade);
        break;
    case kText:
        std::snprintf(text, sizeof(text),
                      "the title screen's copyright notice%s, drawn at every frame from the game's state: "
                      "brightness %u",
                      (s.timer & 0x20) ? " and PRESS START BUTTON" : "", s.fade);
        break;
    case kMenu:
        std::snprintf(text, sizeof(text),
                      "the title menu, drawn at every frame from the game's state: choice %d%s, brightness %u",
                      s.menu_choice, slide, s.fade);
        break;
    default:
        std::snprintf(text, sizeof(text),
                      "the difficulty menu, drawn at every frame from the game's state: choice %d of %d%s, "
                      "brightness %u",
                      s.difficulty_choice, difficulty_words(s), slide, s.fade);
        break;
    }
    return text;
}

uint16_t buttons()
{
    const game_input::Pointer& pointer = game_input::pointer();
    const auto* title = reinterpret_cast<const TitleScreen*>(&g_titleState);
    const uint16_t cancel = g_englishVersion ? input::kTriangle : input::kCross;
    uint16_t pressed = 0;
    if (g_parts[kText].shown() && title->stateData.bytes.state == 1) {
        // The title waits for Start, and a click anywhere will do
        const Piece& left = kPressStart[0];
        const Piece& right = kPressStart[1];
        if (inside(pointer, left.x, left.y, float(right.x + right.width - left.x), left.height)) {
            game_input::want_hand();
        }
        if (pointer.clicked && pointer.over) {
            pressed = input::kStart;
        }
        forget_pointed();
    } else if (g_parts[kMenu].shown() && title->stateData.bytes.state == 2 && title->stateData.bytes.phase == 3) {
        Choices choices;
        choices.count = 4;
        choices.choice = title->menuCursor;
        for (int i = 0; i < 4; ++i) {
            choices.words[i] = {kMenuLeft, int16_t(kMenuTop + i * kRow), 0, 0, kMenuWidth, kRow};
        }
        pressed = pick(choices, pointer, cancel);
    } else if (g_parts[kDifficulty].shown() && title->stateData.bytes.state == 3 && title->stateData.bytes.phase == 1) {
        const TitleState& shown = g_parts[kDifficulty].now();
        const Word* const words = shown.english ? kDifficultiesEnglish : kDifficultiesJapanese;
        Choices choices;
        choices.count = std::min<int>(g_gameplayState.highestDifficultyCleared, 3) + 1;
        choices.choice = title->difficultyCursor;
        // Each row answers across the menu's widest word, as the title menu's rows do
        int left = 640, right = 0;
        for (int i = 0; i < choices.count; ++i) {
            left = std::min<int>(left, words[i].x);
            right = std::max<int>(right, words[i].x + words[i].width);
        }
        for (int i = 0; i < choices.count; ++i) {
            choices.words[i] = {int16_t(left), int16_t(difficulty_top(shown) + words[i].y), 0, 0, int16_t(right - left),
                                kRow};
        }
        pressed = pick(choices, pointer, cancel);
    } else {
        forget_pointed();
    }
    // A button given in the last frame is still held in the game's eyes
    if (pressed == g_last_buttons) {
        pressed = 0;
    }
    g_last_buttons = pressed;
    return pressed;
}

}  // namespace title_ui

extern "C" int TitleUIPointedChoice(int choice)
{
    const int pointed = g_pointed == choice ? -1 : g_pointed;
    if (!g_confirm) {
        g_pointed = -1;
    }
    return pointed;
}

extern "C" int DrawTitleUI(const void* screen, int part)
{
    if (g_screenWipeActive) {
        return 1;
    }
    const auto* title = static_cast<const TitleScreen*>(screen);
    TitleState state{};
    state.fade = title->fade;
    state.timer = uint16_t(title->timer);
    state.menu_choice = title->menuCursor;
    state.difficulty_choice = title->difficultyCursor;
    state.slide_frames = int8_t(title->slideFrames);
    state.english = g_englishVersion;
    state.slide_from = title->slideFrom;
    state.frame_counter = g_frameCounter;
    state.highest_cleared = g_gameplayState.highestDifficultyCleared;
    state.screen = title->stateData.bytes.state;
    state.step = title->stateData.bytes.phase;
    ui_screens::link_mark(part == kBackground ? 7 : 6, ui_screens::kTitle, part, &state, sizeof(state));
    return 1;
}
