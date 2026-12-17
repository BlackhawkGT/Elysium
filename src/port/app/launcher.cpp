#include "app/launcher.h"

#include "input/controller.h"

#include "platform/built_in_files.h"
#include "platform/disc_import.h"
#include "platform/portable_math.h"
#include "renderer/vulkan_renderer.h"
#include "ui/background_import.h"
#include "ui/font.h"
#include "ui/menu_resources.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

// ---- Where things are ---------------------------------------------------------------------------------------------

const char* LauncherMenu::item_text(int index)
{
    static const char* const kTexts[kItemCount] = {"SELECT DISC IMAGE", "QUIT"};
    return kTexts[index];
}

void LauncherMenu::lay_out(float window_width, float window_height, float line_height)
{
    line_height_ = line_height;
    text_x_ = std::round(window_width * 0.08f + line_height * 0.5f);
    first_baseline_ = std::round(window_height * 0.44f);
    spacing_ = std::round(line_height * 1.85f);
    bar_width_ = std::max(window_width * 0.36f, line_height * 12.0f);
}

LauncherMenu::Box LauncherMenu::item_box(int index) const
{
    const float baseline_y = baseline(index);
    return {text_x_ - line_height_ * 0.5f, baseline_y - line_height_ * 1.02f, text_x_ - line_height_ * 0.5f + bar_width_,
            baseline_y + line_height_ * 0.42f};
}

float LauncherMenu::baseline(int index) const
{
    return first_baseline_ + spacing_ * float(index);
}

int LauncherMenu::item_at(float x, float y) const
{
    for (int i = 0; i < kItemCount; ++i) {
        const Box b = item_box(i);
        if (x >= b.x0 && x < b.x1 && y >= b.y0 && y < b.y1) {
            return i;
        }
    }
    return -1;
}

bool LauncherMenu::move(int step)
{
    return select(((selected_ + step) % kItemCount + kItemCount) % kItemCount);
}

bool LauncherMenu::select(int index)
{
    if (index < 0 || index >= kItemCount || index == selected_) {
        return false;
    }
    selected_ = index;
    return true;
}

// ---- Running it ---------------------------------------------------------------------------------------------------

namespace {

// One audio stream, so a new sound cuts off the one before
class MenuSounds {
public:
    void open(const MenuResources& r)
    {
        const SDL_AudioSpec spec{SDL_AUDIO_S16, 1, 44100};
        stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
        if (!stream_) {
            return;  // without a sound device the menu works silently
        }
        // At their tones' volumes in the system sound bank (the bank's and the instrument's are full)
        convert(r.cursor, 100, cursor_);
        convert(r.confirm, 110, confirm_);
        convert(r.back, 100, back_);
        SDL_ResumeAudioStreamDevice(stream_);
    }
    ~MenuSounds()
    {
        if (stream_) {
            SDL_DestroyAudioStream(stream_);
        }
    }
    void cursor() { play(cursor_); }
    void confirm() { play(confirm_); }
    void back() { play(back_); }

private:
    // As loud as the game plays the same tone, its volume squared with half on each side (US program file 0x8001F344)
    static void convert(const MenuSound& sound, int volume, std::vector<uint8_t>& out)
    {
        if (sound.samples.empty()) {
            return;
        }
        const SDL_AudioSpec from{SDL_AUDIO_F32, 1, sound.sample_rate}, to{SDL_AUDIO_S16, 1, 44100};
        const float level = float(((volume * (volume * 16383) / 16129) * 64) >> 7) / 16383.0f;
        std::vector<float> scaled(sound.samples.size());
        for (size_t i = 0; i < scaled.size(); ++i) {
            scaled[i] = float(sound.samples[i]) / 32768.0f * level;
        }
        Uint8* data = nullptr;
        int bytes = 0;
        if (SDL_ConvertAudioSamples(&from, reinterpret_cast<const Uint8*>(scaled.data()), int(scaled.size() * 4), &to,
                                    &data, &bytes)) {
            out.assign(data, data + bytes);
            SDL_free(data);
        }
    }
    void play(const std::vector<uint8_t>& sound)
    {
        if (stream_ && !sound.empty()) {
            SDL_ClearAudioStream(stream_);
            SDL_PutAudioStreamData(stream_, sound.data(), int(sound.size()));
        }
    }

    SDL_AudioStream* stream_ = nullptr;
    std::vector<uint8_t> cursor_, confirm_, back_;
};

std::vector<std::string> wrap(const ui::Font& font, const std::string& text, float width)
{
    std::vector<std::string> lines;
    std::string line, word;
    auto flush_word = [&] {
        if (word.empty()) {
            return;
        }
        const std::string longer = line.empty() ? word : line + " " + word;
        if (!line.empty() && font.measure(longer) > width) {
            lines.push_back(line);
            line = word;
        } else {
            line = longer;
        }
        word.clear();
    };
    for (char c : text) {
        if (c == ' ' || c == '\n') {
            flush_word();
            if (c == '\n') {
                lines.push_back(line);
                line.clear();
            }
        } else {
            word += c;
        }
    }
    flush_word();
    if (!line.empty()) {
        lines.push_back(line);
    }
    return lines;
}

// Averages the pixels each new one covers, and gives see-through pixels their neighbors' color so no black creeps in
MenuImage resized(const MenuImage& image, int size)
{
    MenuImage out;
    out.width = out.height = size;
    out.rgba.assign(size_t(size) * size_t(size), 0);
    const double step_x = double(image.width) / size, step_y = double(image.height) / size;
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            double r = 0, g = 0, b = 0, a = 0, area = 0;
            const double x0 = x * step_x, x1 = (x + 1) * step_x, y0 = y * step_y, y1 = (y + 1) * step_y;
            for (int sy = int(y0); sy < int(std::ceil(y1)) && sy < image.height; ++sy) {
                const double cover_y = std::min(y1, double(sy + 1)) - std::max(y0, double(sy));
                for (int sx = int(x0); sx < int(std::ceil(x1)) && sx < image.width; ++sx) {
                    const double cover = cover_y * (std::min(x1, double(sx + 1)) - std::max(x0, double(sx)));
                    const uint32_t p = image.rgba[size_t(sy) * size_t(image.width) + size_t(sx)];
                    const double alpha = double(p >> 24) / 255.0;
                    r += cover * alpha * double(p & 0xFF);
                    g += cover * alpha * double((p >> 8) & 0xFF);
                    b += cover * alpha * double((p >> 16) & 0xFF);
                    a += cover * alpha;
                    area += cover;
                }
            }
            if (a > 0) {
                out.rgba[size_t(y) * size_t(size) + size_t(x)] =
                    uint32_t(std::lround(r / a)) | (uint32_t(std::lround(g / a)) << 8) |
                    (uint32_t(std::lround(b / a)) << 16) | (uint32_t(std::lround(a / area * 255.0)) << 24);
            }
        }
    }
    for (int pass = 0; pass < 2; ++pass) {
        std::vector<uint32_t> spread = out.rgba;
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x) {
                if (out.rgba[size_t(y) * size_t(size) + size_t(x)] >> 24) {
                    continue;
                }
                unsigned r = 0, g = 0, b = 0, n = 0;
                for (int dy = -1; dy <= 1; ++dy) {
                    for (int dx = -1; dx <= 1; ++dx) {
                        const int nx = x + dx, ny = y + dy;
                        if (nx < 0 || ny < 0 || nx >= size || ny >= size) {
                            continue;
                        }
                        const uint32_t p = out.rgba[size_t(ny) * size_t(size) + size_t(nx)];
                        if ((p >> 24) || (p & 0xFFFFFF)) {
                            r += p & 0xFF;
                            g += (p >> 8) & 0xFF;
                            b += (p >> 16) & 0xFF;
                            ++n;
                        }
                    }
                }
                if (n) {
                    spread[size_t(y) * size_t(size) + size_t(x)] = (r / n) | ((g / n) << 8) | ((b / n) << 16);
                }
            }
        }
        out.rgba = spread;
    }
    return out;
}

// A chosen item blinks yellow for a moment before it acts
constexpr double kPressSeconds = 0.15;
// After a successful import the menu says so for a moment, then hands over to the game
constexpr double kDoneSeconds = 1.2;
constexpr double kFadeSeconds = 0.35;
constexpr Overlay::Color kWhite{246, 246, 246, 255}, kShadowColor{0, 0, 0, 120};

double seconds_since(Uint64 ticks)
{
    return double(SDL_GetTicks() - ticks) / 1000.0;
}

class Launcher {
public:
    Launcher(SDL_Window* window, VulkanRenderer& renderer, const std::filesystem::path& data_root,
             const std::string& notice, FileChoice& choice);
    ~Launcher();
    Launcher(const Launcher&) = delete;
    Launcher& operator=(const Launcher&) = delete;
    LauncherResult run();

private:
    void fit_to_window(const VkExtent2D& size);
    void take_event(const SDL_Event& event);
    void take_mouse_move(const SDL_MouseMotionEvent& motion);
    void take_click(const SDL_MouseButtonEvent& button);
    void take_key(const SDL_KeyboardEvent& key);
    void take_gamepad_button(const SDL_GamepadButtonEvent& button);
    void take_stick(const SDL_GamepadAxisEvent& axis);
    // Once an item is pressed, or the menu is closing, the choice stays as it is
    bool locked() const;
    void move_choice(int step);
    void go_back();
    void activate(int item);
    void act_once_blinked();
    void follow_import();
    void leave(LauncherResult how);
    // A canceled import removes what it had copied
    void quit();
    // The options page's tile at its size on a 240-line PS1 screen, sliding right and down 30 PS1 pixels a second
    void draw_background(float width, float height, double seconds);
    void draw_items(double seconds);
    void draw_status(float width);
    void draw_fade(float width, float height);
    float shadow_offset() const;

    SDL_Window* const window_;
    VulkanRenderer& renderer_;
    const std::filesystem::path& data_root_;
    FileChoice& choice_;
    MenuResources resources_;
    // The arrow's image is made at the size it is drawn, again whenever the window changes size
    int background_texture_ = -1, arrow_texture_ = -1;
    int arrow_pixels_ = 0;
    MenuSounds sounds_;
    ui::Font font_;
    int font_pixels_ = 0;
    LauncherMenu menu_;
    SDL_Cursor* pointer_cursor_ = nullptr;
    SDL_Cursor* default_cursor_ = nullptr;
    bool over_item_ = false;
    BackgroundImport importing_;
    bool choosing_ = false;
    std::string message_;  // shown under the items, saying why an import failed or why the menu came up
    bool stick_moved_ = false;
    Uint64 start_ = 0;
    LauncherResult result_ = LauncherResult::Quit;
    bool running_ = true;
    Uint64 leaving_since_ = 0;
    Uint64 done_since_ = 0;
    int pressed_item_ = -1;
    Uint64 pressed_since_ = 0;
};

Launcher::Launcher(SDL_Window* window, VulkanRenderer& renderer, const std::filesystem::path& data_root,
                   const std::string& notice, FileChoice& choice)
    : window_(window), renderer_(renderer), data_root_(data_root), choice_(choice), message_(notice)
{
    std::string error;
    const bool have_resources = read_menu_resources(
        [](std::string_view name) { return built_in_files::find("menu/" + std::string(name)); }, resources_, error);
    if (!have_resources) {
        SDL_Log("Launcher: %s (a plain background and no sounds instead)", error.c_str());
    } else {
        const MenuImage& tile = resources_.background;
        background_texture_ = renderer_.overlay().add_image_texture(
            tile.width, tile.height, reinterpret_cast<const uint8_t*>(tile.rgba.data()), true, error);
        if (background_texture_ < 0) {
            SDL_Log("Launcher: %s (a plain background instead)", error.c_str());
        }
    }
    sounds_.open(resources_);
    pointer_cursor_ = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_POINTER);
    default_cursor_ = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
    start_ = SDL_GetTicks();
}

Launcher::~Launcher()
{
    SDL_SetCursor(default_cursor_);
    SDL_DestroyCursor(pointer_cursor_);
    SDL_DestroyCursor(default_cursor_);
}

LauncherResult Launcher::run()
{
    while (running_) {
        const VkExtent2D size = renderer_.window_size();
        fit_to_window(size);
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            take_event(event);
        }
        act_once_blinked();
        follow_import();
        const float width = float(size.width), height = float(size.height);
        const double seconds = seconds_since(start_);
        draw_background(width, height, seconds);
        draw_items(seconds);
        draw_status(width);
        draw_fade(width, height);
        renderer_.present();
        if (renderer_.screenshot_done()) {
            running_ = false;
        }
    }
    return result_;
}

void Launcher::fit_to_window(const VkExtent2D& size)
{
    Overlay& overlay = renderer_.overlay();
    std::string error;
    const int wanted_pixels = std::max(18, int(size.height * 0.05f));
    if (wanted_pixels != font_pixels_ && size.height > 0) {
        font_pixels_ = wanted_pixels;
        if (!font_.load(ui::kMenuFont, float(wanted_pixels), error) || !overlay.set_font(font_, error)) {
            SDL_Log("Launcher: %s", error.c_str());
        }
    }
    menu_.lay_out(float(size.width), float(size.height), font_.line_height() > 0 ? font_.line_height() : 32.0f);
    const int wanted_arrow = std::max(8, int(std::lround(font_.line_height() * 0.8f)));
    if (!resources_.arrow.rgba.empty() && wanted_arrow != arrow_pixels_) {
        const MenuImage arrow = resized(resources_.arrow, wanted_arrow);
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(arrow.rgba.data());
        bool made = false;
        if (arrow_texture_ < 0) {
            arrow_texture_ = overlay.add_image_texture(arrow.width, arrow.height, bytes, false, error);
            made = arrow_texture_ >= 0;
        } else {
            made = overlay.replace_image_texture(arrow_texture_, arrow.width, arrow.height, bytes, error);
        }
        if (!made) {
            SDL_Log("Launcher: %s", error.c_str());
        }
        arrow_pixels_ = wanted_arrow;
    }
}

void Launcher::take_event(const SDL_Event& event)
{
    switch (event.type) {
    case SDL_EVENT_QUIT:
        quit();
        break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        renderer_.request_resize();
        break;
    case SDL_EVENT_MOUSE_MOTION:
        take_mouse_move(event.motion);
        break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        take_click(event.button);
        break;
    case SDL_EVENT_KEY_DOWN:
        take_key(event.key);
        break;
    case SDL_EVENT_GAMEPAD_ADDED:
        SDL_OpenGamepad(event.gdevice.which);
        break;
    case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        take_gamepad_button(event.gbutton);
        break;
    case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        take_stick(event.gaxis);
        break;
    default:
        break;
    }
}

void Launcher::take_mouse_move(const SDL_MouseMotionEvent& motion)
{
    // While another window has the focus, the mouse passing over the menu chooses nothing
    if (!(SDL_GetWindowFlags(window_) & SDL_WINDOW_INPUT_FOCUS)) {
        return;
    }
    const float density = SDL_GetWindowPixelDensity(window_);
    const int item = locked() ? -1 : menu_.item_at(motion.x * density, motion.y * density);
    if (item >= 0 && menu_.select(item)) {
        sounds_.cursor();
    }
    if ((item >= 0) != over_item_) {
        over_item_ = item >= 0;
        SDL_SetCursor(over_item_ ? pointer_cursor_ : default_cursor_);
    }
}

void Launcher::take_click(const SDL_MouseButtonEvent& button)
{
    if (locked() || button.button != SDL_BUTTON_LEFT) {
        return;
    }
    const float density = SDL_GetWindowPixelDensity(window_);
    const int item = menu_.item_at(button.x * density, button.y * density);
    if (item >= 0) {
        menu_.select(item);
        activate(item);
    }
}

void Launcher::take_key(const SDL_KeyboardEvent& key)
{
    if (key.key == SDLK_RETURN && (key.mod & SDL_KMOD_ALT)) {
        SDL_SetWindowFullscreen(window_, !(SDL_GetWindowFlags(window_) & SDL_WINDOW_FULLSCREEN));
    } else if (locked()) {
        return;
    } else if (key.key == SDLK_UP || key.key == SDLK_W) {
        move_choice(-1);
    } else if (key.key == SDLK_DOWN || key.key == SDLK_S) {
        move_choice(1);
    } else if (key.key == SDLK_RETURN || key.key == SDLK_KP_ENTER || key.key == SDLK_SPACE || key.key == SDLK_Z) {
        activate(menu_.selected());
    } else if (key.key == SDLK_ESCAPE) {
        go_back();
    }
}

void Launcher::take_gamepad_button(const SDL_GamepadButtonEvent& button)
{
    if (locked()) {
        return;
    }
    if (button.button == SDL_GAMEPAD_BUTTON_DPAD_UP) {
        move_choice(-1);
    } else if (button.button == SDL_GAMEPAD_BUTTON_DPAD_DOWN) {
        move_choice(1);
    } else if (button.button == SDL_GAMEPAD_BUTTON_SOUTH) {  // cross confirms, as on the US disc
        activate(menu_.selected());
    } else if (button.button == SDL_GAMEPAD_BUTTON_NORTH) {  // triangle goes back
        go_back();
    }
}

void Launcher::take_stick(const SDL_GamepadAxisEvent& axis)
{
    if (axis.axis != SDL_GAMEPAD_AXIS_LEFTY) {
        return;
    }
    // The stick moves the choice once each time it is pushed past halfway
    const bool pushed = std::abs(int(axis.value)) > input::kPressedAmount;
    if (pushed && !stick_moved_ && !locked()) {
        move_choice(axis.value > 0 ? 1 : -1);
    }
    stick_moved_ = pushed;
}

bool Launcher::locked() const
{
    return pressed_item_ >= 0 || leaving_since_ || done_since_;
}

void Launcher::move_choice(int step)
{
    if (menu_.move(step)) {
        sounds_.cursor();
    }
}

void Launcher::go_back()
{
    sounds_.back();
    menu_.select(int(LauncherMenu::Item::Quit));
}

void Launcher::activate(int item)
{
    if (locked() || choosing_ || (importing_.running && item != int(LauncherMenu::Item::Quit))) {
        return;
    }
    sounds_.confirm();
    pressed_item_ = item;
    pressed_since_ = SDL_GetTicks();
}

void Launcher::act_once_blinked()
{
    if (pressed_item_ < 0 || seconds_since(pressed_since_) < kPressSeconds) {
        return;
    }
    const int item = pressed_item_;
    pressed_item_ = -1;
    if (item == int(LauncherMenu::Item::Quit)) {
        quit();
    } else {
        choosing_ = true;
        choose_disc_image(window_, choice_);
    }
}

void Launcher::follow_import()
{
    std::filesystem::path image;
    if (choosing_ && choice_.take(image)) {
        choosing_ = false;
        if (!image.empty()) {
            message_.clear();
            importing_.start(image, data_root_);
        }
    }
    // A menu already fading out stays as it is
    if (importing_.running && importing_.finished && !leaving_since_) {
        importing_.running = false;
        const bool ready =
            DataFolder::is_imported(data_root_, Region::Us) || DataFolder::is_imported(data_root_, Region::Japan);
        if (importing_.result.imported() && ready) {
            done_since_ = SDL_GetTicks();
        } else {
            message_ = importing_.result.message;
        }
    }
    if (done_since_ && seconds_since(done_since_) >= kDoneSeconds) {
        leave(LauncherResult::DataReady);
    }
}

void Launcher::leave(LauncherResult how)
{
    if (!leaving_since_) {
        result_ = how;
        leaving_since_ = SDL_GetTicks();
    }
}

void Launcher::quit()
{
    importing_.cancel = true;
    leave(LauncherResult::Quit);
}

void Launcher::draw_background(float width, float height, double seconds)
{
    Overlay& overlay = renderer_.overlay();
    const float game_pixel = height / float(renderer::kFrameHeight);
    // Dimmed, and darker toward the left where the menu is
    const Overlay::Color darkest{80, 82, 87, 255}, dim{172, 173, 175, 255};
    const float split = width * 0.62f;
    if (background_texture_ >= 0) {
        const float tile = MenuResources::kTileSize * game_pixel;
        const float moved = float(std::fmod(seconds * 30.0, double(MenuResources::kTileSize))) /
                            MenuResources::kTileSize;
        const float u_split = split / tile - moved, v_end = height / tile - moved;
        overlay.add_image(background_texture_, 0, 0, split, height, -moved, -moved, u_split, v_end, darkest, dim);
        overlay.add_image(background_texture_, split, 0, width, height, u_split, -moved, width / tile - moved, v_end,
                          dim, dim);
    } else {
        // A plain dark blue, shaded the same way
        overlay.add_rectangle(0, 0, split, height, {8, 10, 22, 255}, {16, 22, 44, 255});
        overlay.add_rectangle(split, 0, width, height, {16, 22, 44, 255}, {16, 22, 44, 255});
    }
}

void Launcher::draw_items(double seconds)
{
    Overlay& overlay = renderer_.overlay();
    const float shadow = shadow_offset();
    // The arrow is centered on the middle of a capital E
    const ui::Glyph* capital = font_.glyph('E');
    const float middle = capital ? (capital->top + capital->bottom) / 2 : 0.0f;
    for (int i = 0; i < LauncherMenu::kItemCount; ++i) {
        const bool chosen = i == menu_.selected();
        const Overlay::Color color = i == pressed_item_ ? Overlay::Color{255, 222, 64, 255}
                                     : chosen           ? Overlay::Color{255, 255, 255, 255}
                                                        : Overlay::Color{226, 230, 242, 190};
        const float x = menu_.text_x(), baseline = menu_.baseline(i);
        overlay.add_text(x + shadow, baseline + shadow, LauncherMenu::item_text(i), kShadowColor);
        overlay.add_text(x, baseline, LauncherMenu::item_text(i), color);
        if (chosen && arrow_texture_ >= 0) {
            const float size = float(arrow_pixels_);
            const double swing = 0.5 - 0.5 * portable_math::cos(seconds * 2.0 * portable_math::kPi / 0.7);
            const float slide = size * 0.22f * float(swing);
            const float arrow_x = std::round(x - size - font_.line_height() * 0.35f) + slide;
            const float arrow_y = std::round(baseline + middle - size / 2);
            overlay.add_image(arrow_texture_, arrow_x, arrow_y, arrow_x + size, arrow_y + size, 0, 0, 1, 1);
        }
    }
}

void Launcher::draw_status(float width)
{
    constexpr float kSmall = 0.55f;
    Overlay& overlay = renderer_.overlay();
    const float shadow = shadow_offset() * 0.6f;
    const float small_line = font_.line_height() * kSmall;
    float y = menu_.baseline(LauncherMenu::kItemCount - 1) + font_.line_height() * 1.5f;
    const float text_width = width - menu_.text_x() - width * 0.06f;
    auto small_text = [&](const std::string& text, Overlay::Color color) {
        for (const std::string& line : wrap(font_, text, text_width / kSmall)) {
            overlay.add_text(menu_.text_x() + shadow, y + shadow, line, kShadowColor, kSmall);
            overlay.add_text(menu_.text_x(), y, line, color, kSmall);
            y += small_line * 1.35f;
        }
    };
    auto progress_bar = [&](int percent) {
        const float bar_top = y - small_line * 0.55f, bar_bottom = bar_top + small_line * 0.3f;
        const float bar_left = menu_.text_x(), bar_right = bar_left + std::min(text_width, font_.line_height() * 14.0f);
        const float radius = (bar_bottom - bar_top) / 2;
        overlay.add_rounded_rectangle(bar_left, bar_top, bar_right, bar_bottom, radius, {255, 255, 255, 50},
                                      {255, 255, 255, 50});
        overlay.add_rounded_rectangle(bar_left, bar_top, bar_left + (bar_right - bar_left) * float(percent) / 100,
                                      bar_bottom, radius, {240, 198, 98, 255}, {240, 198, 98, 255});
    };
    if (importing_.running) {
        const uint64_t total = importing_.total, done = importing_.done;
        const int percent = total ? int(done * 100 / total) : 0;
        small_text("Copying the game's files from your disc: " + std::to_string(percent) + "%", kWhite);
        progress_bar(percent);
    } else if (done_since_) {
        small_text("Done! Starting...", kWhite);
        progress_bar(100);
    } else if (!message_.empty()) {
        small_text(message_, {250, 226, 190, 255});
    } else {
        const Overlay::Color color{222, 226, 240, 235};
        small_text("Choose your Mega Man Legends 2 PlayStation disc image. It is highly recommended to import the "
                   "English version first.",
                   color);
        small_text("Once it's done this menu will no longer show up and you can import the Japanese version in the "
                   "settings menu.",
                   color);
    }
}

void Launcher::draw_fade(float width, float height)
{
    double black = std::max(0.0, 1.0 - seconds_since(start_) / kFadeSeconds);
    if (leaving_since_) {
        const double out = seconds_since(leaving_since_) / kFadeSeconds;
        black = std::max(black, std::min(1.0, out));
        if (out >= 1.0) {
            running_ = false;
        }
    }
    if (black > 0) {
        const uint8_t alpha = uint8_t(std::lround(black * 255));
        renderer_.overlay().add_rectangle(0, 0, width, height, {0, 0, 0, alpha}, {0, 0, 0, alpha});
    }
}

float Launcher::shadow_offset() const
{
    return std::max(1.0f, font_.line_height() * 0.05f);
}

}  // namespace

LauncherResult run_launcher(SDL_Window* window, VulkanRenderer& renderer, const std::filesystem::path& data_root,
                            const std::string& notice)
{
    static FileChoice choice;
    return Launcher(window, renderer, data_root, notice, choice).run();
}
