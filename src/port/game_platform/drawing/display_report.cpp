// What the drawing report writes around each frame, and the debug window's numbers
#include "game_platform/drawing/frame_drawing.h"

#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/game_prefix.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <iterator>

extern "C" {
#include "camera_orbit.h"
#include "game_globals.h"
#include "map_render_state.h"
}

namespace game_display {

GameRenderer::CardTimes g_card_times;

namespace {

// The processor's time for a frame's drawing over about 30 frames, split into the game's lists and the renderer's part
double g_converting_ms = 0, g_rendering_ms = 0;
bool g_time_card = false;  // the debug window wants the graphics card timed
DrawingStats g_stats;

// The settings, for a drawing report's start
std::string settings_text()
{
    std::string text = "Settings\n";
    char line[200];
    if (g_narrow != 1.0f) {
        std::snprintf(line, sizeof(line),
                      "  frame: widescreen, the PS1's 4:3 narrowed to %.0f%% of the frame's width\n", g_narrow * 100);
        text += line;
    } else {
        text += "  frame: the PS1's 4:3\n";
    }
    text += std::string("  3D precision: ") +
            (g_whole_pixel_corners ? "original, corners on whole pixels as on the PS1" : "precise") + "\n";
    text += std::string("  straight textures: ") +
            (g_flat_textures ? "off, spread evenly and read texel by texel as on the PS1"
                             : "on, in perspective, parts of the frame read at full resolution") +
            "\n";
    text += std::string("  depth buffer: ") +
            (g_depth_test ? "on, see-through surfaces of models and the map by true depth, see-through effects by the "
                            "game's order"
                          : "off, the game's order only as on the PS1") +
            "\n";
    text += std::string("  view distance: ") + (g_fartherView ? "far" : "original") + "\n";
    text += std::string("  fog: ") + (g_smooth_fog ? "smooth" : "original, in the PS1's steps") + "\n";
    text += std::string("  sharper effects: ") +
            (frame_interpolation::round_rings() ? "on, rings and round glows in 4 times as many steps around"
                                                : "off, the game's 64 steps around") +
            "\n";
    text += std::string("  ground detail: ") + (g_groundDetail ? "detailed" : "original") + "\n";
    text += std::string("  color precision: ") +
            (g_cut_colors ? "original, cut off to whole levels" : "precise, rounded to the nearest level") + "\n";
    text += std::string("  3D: ") + game_display::scene_shapes_name(g_scene_shapes) + "\n";
    std::snprintf(line, sizeof(line), "  scale: %d x %d pixels for each PS1 pixel\n", g_renderer->scale_x(),
                  g_renderer->scale_y());
    text += line;
#ifdef NDEBUG
    text += "  build: Release\n\n";
#else
    text += "  build: Debug\n\n";
#endif
    std::snprintf(line, sizeof(line),
                  "Before this report, a frame's drawing took the processor %.2f ms on average: %.2f ms to turn the "
                  "game's drawing lists into the renderer's calls, %.2f ms in the renderer, on a thread of its "
                  "own.\n\n",
                  g_converting_ms + g_rendering_ms, g_converting_ms, g_rendering_ms);
    text += line;
    return text;
}

}  // namespace

// A frame the game built but didn't draw, and what the screen shows meanwhile
void report_not_drawn(const char* why)
{
    if (drawing_report::frame_not_drawn(g_frames, why, g_renderer->display_area(), g_renderer->display_enabled())) {
        g_renderer->set_timing(g_time_card);
    }
}

void report_frame_start(bool again, float progress)
{
    drawing_report::FrameStart start;
    char where[256];
    std::snprintf(where, sizeof(where), "stage %02X, area %d.", g_gameplayState.location.bytes.stage, g_gameplayState.location.bytes.area);
    start.frame = g_frames;
    start.where = where;
    start.place[0] = g_player.position.components.x.value;
    start.place[1] = g_player.position.components.y.value;
    start.place[2] = g_player.position.components.z.value;
    start.turn[0] = g_player.rotation.pitch;
    start.turn[1] = g_player.rotation.heading;
    start.turn[2] = g_player.rotation.roll;
    start.again = again;
    start.progress = progress;
    start.cut = frame_interpolation::frame_cut();
    start.carried = frame_interpolation::frame_carried();
    static_assert(sizeof(start.camera) == offsetof(Camera, talkPartner));
    std::memcpy(start.camera, &g_cameraState, sizeof(start.camera));
    // The view's matrix, the camera's place and the map's translation, laid out as the game keeps them
    const int16_t camera_place[3] = {g_cameraPosition.x, g_cameraPosition.y, g_cameraPosition.z};
    std::memcpy(start.view, &g_viewMatrix, 0x20);
    std::memcpy(start.view + 0x20, camera_place, sizeof(camera_place));
    std::memcpy(start.view + 0x28, g_mapViewTranslation, 12);
    start.shown = g_renderer->display_area();
    start.display_on = g_renderer->display_enabled();
    start.frame_left = g_frame_left;
    start.frame_width = g_frame_width;
    std::copy(std::begin(g_fog_color), std::end(g_fog_color), start.fog_color);
    start.fog_palettes = g_fog_palettes.size();
    start.fog_on = g_area_fog;
    std::copy(std::begin(g_fog_strengths), std::end(g_fog_strengths), start.fog_strengths);
    start.card = g_card_times;
    if (drawing_report::writing() && !again) {
        start.comparison = frame_interpolation::compare_with_game();
    }
    g_notes = &drawing_report::begin_frame(std::move(start));
    g_noted_item = -1;
    g_noted_turn = nullptr;
    g_noted_writer.clear();
}

void report_frame_end()
{
    if (g_notes) {
        frame_interpolation::take_described(g_notes->described);
    }
    g_notes = nullptr;
    if (drawing_report::end_frame(g_counts)) {
        g_renderer->set_timing(g_time_card);
    }
}

void note_frame_stats(uint64_t started)
{
    g_stats.converting_ms =
        double(SDL_GetPerformanceCounter() - started) * 1000.0 / double(SDL_GetPerformanceFrequency());
    if (!drawing_report::writing()) {
        g_converting_ms += (g_stats.converting_ms - g_converting_ms) / 30;
    }
    g_stats.solid_3d = g_counts.solid_3d;
    g_stats.frame = g_frames;
    g_stats.see_through_3d = g_counts.see_through_3d;
    g_stats.flat = g_counts.flat;
    const double* const card = g_card_times.milliseconds;
    const int* const sent = g_card_times.count;
    g_stats.card_timed = false;
    for (int each : g_card_times.count) {
        g_stats.card_timed |= each > 0;
    }
    g_stats.card_3d_ms = card[GameRenderer::kTimed3dSolid] + card[GameRenderer::kTimed3dSeeThrough];
    g_stats.card_2d_ms = card[GameRenderer::kTimed2d];
    g_stats.card_other_ms = card[GameRenderer::kTimedReadCopies] + card[GameRenderer::kTimedLayers] +
                            card[GameRenderer::kTimedUploads] + card[GameRenderer::kTimedCopies] +
                            card[GameRenderer::kTimedReadBack];
    g_stats.card_window_ms = card[GameRenderer::kTimedWindow];
    g_stats.batches =
        sent[GameRenderer::kTimed3dSolid] + sent[GameRenderer::kTimed3dSeeThrough] + sent[GameRenderer::kTimed2d];
}

const DrawingStats& last_frame_stats()
{
    return g_stats;
}

void note_rendering_time(double ms)
{
    g_stats.rendering_ms = ms;
    if (!drawing_report::writing()) {
        g_rendering_ms += (ms - g_rendering_ms) / 30;
    }
}

void time_graphics_card(bool on)
{
    g_time_card = on;
    g_renderer->set_timing(on || drawing_report::writing());
}

void write_drawing_report(const std::string& path, int frames, bool before)
{
    if (drawing_report::start(path, frames, before, settings_text(), frame_interpolation::name_functions)) {
        g_renderer->set_timing(true);
    }
}

}  // namespace game_display
