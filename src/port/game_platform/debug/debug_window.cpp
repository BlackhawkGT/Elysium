#include "game_platform/debug/debug_window.h"

#include "game_platform/drawing/game_display.h"
#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "platform/clocks.h"
#include "platform/processor_name.h"
#include "renderer/vulkan_renderer.h"
#include "ui/font.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "game_platform/game_objects.h"

extern "C" {
#include "game_globals.h"
}

namespace debug_window {
namespace {

enum class Mode { kHidden, kLine, kWindow };
Mode g_mode = Mode::kHidden;
// Where a frame's time went
struct FrameParts {
    double game_ms = 0, converting_ms = 0, rendering_ms = 0, showing_ms = 0, waiting_ms = 0;
};
// The sums of the frames since the window's numbers were renewed, and the ones it shows
struct Sums {
    int frames = 0;
    int game_frames = 0;
    double longest_gap_ms = 0, longest_game_ms = 0;
    FrameParts longest;  // the frame that took the longest gap
    double frame_ms = 0, game_ms = 0, converting_ms = 0, rendering_ms = 0, showing_ms = 0, waiting_ms = 0;
    int card_frames = 0;
    double card_3d_ms = 0, card_2d_ms = 0, card_other_ms = 0, card_window_ms = 0;
    double card_ms() const { return card_3d_ms + card_2d_ms + card_other_ms + card_window_ms; }
};
Sums g_sums, g_shown_sums;
Uint64 g_sums_started = 0;
bool g_log_speed = false;
Sums g_logged;  // since the last line in the log
double g_logged_seconds = 0;
uint64_t g_cpu_ns_started = 0;
double g_cpu_usage = 0, g_gpu_usage = 0;
clocks::Speeds g_speeds;
bool g_gpu_given = false;

std::string at_clock(int mhz, int fastest = 0)
{
    char text[48] = "";
    if (mhz > 0 && fastest > 0) {
        std::snprintf(text, sizeof(text), ", %d / %d MHz", mhz, fastest);
    } else if (mhz > 0) {
        std::snprintf(text, sizeof(text), ", %d MHz", mhz);
    }
    return text;
}

ui::Font g_font;
int g_font_pixels = 0;

}  // namespace

void toggle()
{
    g_mode = g_mode == Mode::kHidden ? Mode::kLine : g_mode == Mode::kLine ? Mode::kWindow : Mode::kHidden;
    game_display::time_graphics_card(shown() || g_log_speed);
    g_sums = {};
    g_shown_sums = {};
    g_sums_started = SDL_GetPerformanceCounter();
    g_cpu_ns_started = clocks::process_cpu_ns();
    g_cpu_usage = g_gpu_usage = 0;
}

bool shown()
{
    return g_mode != Mode::kHidden;
}

void log_speed(bool on)
{
    g_log_speed = on;
    game_display::time_graphics_card(on || shown());
    g_sums_started = SDL_GetPerformanceCounter();
    g_cpu_ns_started = clocks::process_cpu_ns();
}

void note_frame(const FrameTimes& times)
{
    if (!shown() && !g_log_speed) {
        return;
    }
    const game_display::DrawingStats& drawing = game_display::last_frame_stats();
    ++g_sums.frames;
    g_sums.game_frames += times.game_frame ? 1 : 0;
    // A frame's gap is how long the frame before it took
    static FrameParts previous;
    if (times.frame_ms > g_sums.longest_gap_ms) {
        g_sums.longest_gap_ms = times.frame_ms;
        g_sums.longest = previous;
    }
    previous = {times.game_ms, drawing.converting_ms, drawing.rendering_ms, times.showing_ms, times.waiting_ms};
    g_sums.longest_game_ms = std::max(g_sums.longest_game_ms, times.game_ms);
    g_sums.frame_ms += times.frame_ms;
    g_sums.game_ms += times.game_ms;
    g_sums.showing_ms += times.showing_ms;
    g_sums.waiting_ms += times.waiting_ms;
    g_sums.converting_ms += drawing.converting_ms;
    g_sums.rendering_ms += drawing.rendering_ms;
    if (drawing.card_timed) {
        ++g_sums.card_frames;
        g_sums.card_3d_ms += drawing.card_3d_ms;
        g_sums.card_2d_ms += drawing.card_2d_ms;
        g_sums.card_other_ms += drawing.card_other_ms;
        g_sums.card_window_ms += drawing.card_window_ms;
    }
    const Uint64 now = SDL_GetPerformanceCounter();
    const double seconds = double(now - g_sums_started) / double(SDL_GetPerformanceFrequency());
    if (seconds >= 0.5) {
        const uint64_t cpu_ns = clocks::process_cpu_ns();
        const int cores = std::max(1, SDL_GetNumLogicalCPUCores());
        g_cpu_usage = cpu_ns > g_cpu_ns_started ? double(cpu_ns - g_cpu_ns_started) / (seconds * 1e9 * cores) * 100 : 0;
        g_cpu_ns_started = cpu_ns;
        // The graphics card's time for the frames it timed, as if it had timed all of them
        g_gpu_usage = g_sums.card_frames > 0
                          ? g_sums.card_ms() / g_sums.card_frames * g_sums.frames / (seconds * 1000) * 100
                          : 0;
        g_speeds = clocks::read();
        g_shown_sums = g_sums;
        if (g_log_speed) {
            g_logged.frames += g_sums.frames;
            g_logged.game_frames += g_sums.game_frames;
            g_logged.game_ms += g_sums.game_ms;
            g_logged.converting_ms += g_sums.converting_ms;
            g_logged.rendering_ms += g_sums.rendering_ms;
            g_logged.showing_ms += g_sums.showing_ms;
            g_logged.waiting_ms += g_sums.waiting_ms;
            g_logged.longest_gap_ms = std::max(g_logged.longest_gap_ms, g_sums.longest_gap_ms);
            g_logged.card_frames += g_sums.card_frames;
            g_logged.card_3d_ms += g_sums.card_3d_ms;
            g_logged.card_2d_ms += g_sums.card_2d_ms;
            g_logged.card_other_ms += g_sums.card_other_ms;
            g_logged.card_window_ms += g_sums.card_window_ms;
            g_logged_seconds += seconds;
            if (g_logged_seconds >= 5) {
                const double n = std::max(1, g_logged.frames), timed = std::max(1, g_logged.card_frames);
                const double card_ms = g_logged.card_ms() / timed;
                SDL_Log("Speed: %.1f FPS, %.1f game frames a second; a frame: game %.3f ms, lists %.3f ms, renderer "
                        "%.3f ms, showing %.3f ms, waiting %.3f ms; longest gap %.1f ms; CPU %.1f%%; graphics card "
                        "%.3f ms a frame (3D %.3f, 2D %.3f, other %.3f, window %.3f), %.1f%%",
                        g_logged.frames / g_logged_seconds, g_logged.game_frames / g_logged_seconds,
                        g_logged.game_ms / n, g_logged.converting_ms / n, g_logged.rendering_ms / n,
                        g_logged.showing_ms / n, g_logged.waiting_ms / n, g_logged.longest_gap_ms, g_cpu_usage,
                        card_ms, g_logged.card_3d_ms / timed, g_logged.card_2d_ms / timed,
                        g_logged.card_other_ms / timed, g_logged.card_window_ms / timed,
                        card_ms * g_logged.frames / g_logged_seconds / 10);
                g_logged = {};
                g_logged_seconds = 0;
            }
        }
        g_sums = {};
        g_sums_started = now;
    }
}

const ui::Font* font(VulkanRenderer& renderer)
{
    Overlay& overlay = renderer.overlay();
    const VkExtent2D window = renderer.window_size();
    const int pixels = std::max(14, int(window.height) / 45);
    // Also given again after a progress screen gave the overlay its own font
    const bool loaded = g_font_pixels > 0 && g_font.line_height() > 0;
    if (pixels != g_font_pixels || (loaded && overlay.font() != &g_font)) {
        std::string error;
        if ((pixels != g_font_pixels && !g_font.load(ui::kMenuFont, float(pixels), error)) ||
            !overlay.set_font(g_font, error)) {
            SDL_Log("The debug window has no font: %s", error.c_str());
        }
        g_font_pixels = pixels;  // a font that fails to load isn't tried again every frame
    }
    return g_font.line_height() > 0 ? &g_font : nullptr;
}

void draw(VulkanRenderer& renderer)
{
    if (!shown() || !font(renderer)) {
        return;
    }
    if (!g_gpu_given) {
        g_gpu_given = true;
        uint8_t luid[VK_LUID_SIZE];
        if (renderer.gpu_luid(luid)) {
            clocks::set_gpu(luid);
        }
    }
    Overlay& overlay = renderer.overlay();

    struct Line {
        std::string text;
        bool detail;
    };
    std::vector<Line> lines;
    char text[256];
    const Sums& s = g_shown_sums;
    const double cpu_ms = s.frames > 0 ? (s.game_ms + s.converting_ms + s.rendering_ms + s.showing_ms) / s.frames : 0;
    const double gpu_ms = s.card_frames > 0 ? s.card_ms() / s.card_frames : 0;
    const double game_fps = s.frame_ms > 0 ? s.game_frames * 1000 / s.frame_ms : 0;
    if (s.frames == 0) {
        lines.push_back({"Measuring...", false});
    } else if (g_mode == Mode::kLine) {
        const double frame = s.frame_ms / s.frames;
        const double fps = frame > 0 ? 1000 / frame : 0.0, game_frame = game_fps > 0 ? 1000 / game_fps : 0.0;
        const std::string cpu_clock = at_clock(g_speeds.cpu_mhz), gpu_clock = at_clock(g_speeds.gpu_mhz);
        if (s.card_frames > 0) {
            std::snprintf(text, sizeof(text),
                          "%.1f FPS (%.1f ms),  %.1f FPS (%.1f ms) | CPU %.1f ms, %.0f%%%s | GPU %.2f ms, %.0f%%%s", fps,
                          frame, game_fps, game_frame, cpu_ms, g_cpu_usage, cpu_clock.c_str(), gpu_ms, g_gpu_usage,
                          gpu_clock.c_str());
        } else {
            std::snprintf(text, sizeof(text), "%.1f FPS (%.1f ms),  %.1f FPS (%.1f ms) | CPU %.1f ms, %.0f%%%s", fps,
                          frame, game_fps, game_frame, cpu_ms, g_cpu_usage, cpu_clock.c_str());
        }
        lines.push_back({text, false});
    } else {
        const double n = s.frames, frame = s.frame_ms / n;
        std::snprintf(text, sizeof(text), "%.1f FPS (%.1f ms),  %.1f FPS (%.1f ms)", frame > 0 ? 1000 / frame : 0.0,
                      frame, game_fps, game_fps > 0 ? 1000 / game_fps : 0.0);
        lines.push_back({text, false});
        static const std::string processor = processor_name();
        std::snprintf(text, sizeof(text), "CPU: %.1f ms, %.0f%%%s", cpu_ms, g_cpu_usage,
                      at_clock(g_speeds.cpu_mhz).c_str());
        lines.push_back({processor.empty() ? std::string(text) : text + (" (" + processor + ")"), false});
        std::snprintf(text, sizeof(text),
                      "game %.1f (%.1f a frame, at most %.1f), lists %.1f, renderer %.1f, showing %.1f, waiting %.1f",
                      s.game_ms / n, s.game_frames > 0 ? s.game_ms / s.game_frames : 0.0, s.longest_game_ms,
                      s.converting_ms / n, s.rendering_ms / n, s.showing_ms / n, s.waiting_ms / n);
        lines.push_back({text, true});
        const FrameParts& p = s.longest;
        std::snprintf(text, sizeof(text),
                      "longest %.1f: game %.1f, lists %.1f, renderer %.1f, showing %.1f, waiting %.1f, rest %.1f",
                      s.longest_gap_ms, p.game_ms, p.converting_ms, p.rendering_ms, p.showing_ms, p.waiting_ms,
                      s.longest_gap_ms - p.game_ms - p.converting_ms - p.rendering_ms - p.showing_ms - p.waiting_ms);
        lines.push_back({text, true});
        if (s.card_frames > 0) {
            const double m = s.card_frames;
            const std::string& card = renderer.gpu_name();
            std::snprintf(text, sizeof(text), "GPU: %.2f ms, %.0f%%%s", gpu_ms, g_gpu_usage,
                          at_clock(g_speeds.gpu_mhz, g_speeds.gpu_max_mhz).c_str());
            lines.push_back({card.empty() ? std::string(text) : text + (" (" + card + ")"), false});
            std::snprintf(text, sizeof(text), "3D %.2f, 2D %.2f, copies %.2f, window %.2f", s.card_3d_ms / m,
                          s.card_2d_ms / m, s.card_other_ms / m, s.card_window_ms / m);
            lines.push_back({text, true});
        } else {
            lines.push_back({"Graphics card: can't time its work", false});
        }
    }
    const game_display::DrawingStats& drawing = game_display::last_frame_stats();
    std::snprintf(text, sizeof(text), "Shapes: %d solid 3D, %d see-through 3D, %d flat, in %d batches",
                  drawing.solid_3d, drawing.see_through_3d, drawing.flat, drawing.batches);
    if (g_mode == Mode::kWindow) {
        lines.push_back({text, false});
        const frame_interpolation::FrameStats& between = frame_interpolation::frame_stats();
        const game_display::SceneShapes source = game_display::scene_shapes();
        // The two cameras, the one the objects drew with before the game's camera update and the one after it
        const char* camera = between.camera_moves[0] && between.camera_moves[1] ? "camera moving"
                             : between.camera_moves[1]                          ? "camera moving after the update"
                             : between.camera_moves[0]                          ? "camera moving before the update"
                                                                                : "camera still";
        std::snprintf(text, sizeof(text), "3D from %s (F7); frame %u at %.2f, %s%s",
                      source == game_display::SceneShapes::kGame            ? "the game"
                      : source == game_display::SceneShapes::kRemadeExact ? "remade, exact"
                                                                             : "remade",
                      game_display::last_frame_stats().frame, between.progress, camera, between.cut ? ", a cut" : "");
        lines.push_back({text, true});
        std::snprintf(text, sizeof(text), "paired: models %d/%d, effects %d/%d; parts moving %d/%d", between.paired,
                      between.models, between.paired_effects, between.effects, between.moving_parts, between.parts);
        lines.push_back({text, true});
    }
    std::snprintf(text, sizeof(text), "Stage %02X, area %d. Position at %d, %d, %d", g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area,
                  g_player.position.components.x.parts.units, g_player.position.components.y.parts.units,
                  g_player.position.components.z.parts.units);
    if (g_mode == Mode::kWindow) {
        lines.push_back({text, false});
    }

    const float line = g_font.line_height(), margin = line * 0.6f, padding = line * 0.5f, indent = line;
    float width = 0;
    for (const Line& each : lines) {
        width = std::max(width, g_font.measure(each.text) + (each.detail ? indent : 0));
    }
    const float left = margin, top = margin;
    const float right = left + width + 2 * padding, bottom = top + float(lines.size()) * line + 2 * padding;
    overlay.add_rounded_rectangle(left, top, right, bottom, line * 0.3f, {0, 0, 0, 170}, {0, 0, 0, 170});
    float baseline = top + padding + g_font.ascent();
    for (const Line& each : lines) {
        overlay.add_text(left + padding + (each.detail ? indent : 0), baseline, each.text,
                         each.detail ? OverlayColor{175, 190, 210, 255} : OverlayColor{240, 242, 248, 255});
        baseline += line;
    }
}

}  // namespace debug_window
