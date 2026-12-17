// The edges of the map's view, the wedge of cells the game looks for, as wide as the screen sees
#include "game_platform/drawing/frame_drawing.h"

#include "game_platform/frame_interpolation/frame_interpolation.h"
#include "game_platform/game_prefix.h"
#include "platform/portable_math.h"

#include <algorithm>
#include <cmath>
#include <limits>

extern "C" {
int g_mapViewEdgeAngle = 0x100, g_mapViewSlope = 0x6A, g_mapViewMargin256 = 256;
int g_mapViewCameraMove = 0;
}

namespace {

// How many times as wide as the PS1's screen the screen is
float g_build_wider = 1.0f;
// How far the camera turned and moved since the game frame before, while frames are drawn between the game's frames
frame_interpolation::CameraChange g_camera_change;
// The square of cells the game looks at around the camera, whatever the view, reaches at least 2.5 cells of 512 to
// each side
constexpr float kNearSquareReach = 1280;

int whole_or_largest(float amount)
{
    return amount < float(std::numeric_limits<int>::max()) ? int(std::lround(amount))
                                                            : std::numeric_limits<int>::max();
}

// The map's cells are looked for in a wedge as wide as the screen sees, 22.5 degrees to each side at 4:3. The
// frames between game frames look partway back to the camera of the game frame before, so the wedge is widened by
// the camera's turn since, and each cell's test by the camera's move.
void set_map_view()
{
    constexpr float kPi = float(portable_math::kPi);
    const float edge = portable_math::tan(kPi / 8);
    const float half = portable_math::atan(edge * g_build_wider) + g_camera_change.turn;
    // From a right angle on nothing in front of the camera is past the sides
    const float slope = half < kPi / 2 ? portable_math::tan(half) : std::numeric_limits<float>::infinity();
    // The rows of cells are cut at the wedge's edges from the camera, and past the near square the camera's move
    // turns no line of sight by more than this
    const float moved = std::min(g_camera_change.move / kNearSquareReach, 1.0f);
    const float move_angle = moved < 1 ? portable_math::atan(moved / std::sqrt(1 - moved * moved)) : kPi / 2;
    g_mapViewEdgeAngle = int(std::lround((half + move_angle) * 4096 / (2 * kPi)));
    g_mapViewSlope = whole_or_largest(0x6A * slope / edge);
    g_mapViewMargin256 = whole_or_largest(256 * std::sqrt(1 + slope * slope) / std::sqrt(1 + edge * edge));
    g_mapViewCameraMove = int(std::ceil(g_camera_change.move * std::sqrt(1 + edge * edge)));
}

}  // namespace

void game_display::set_map_view_width(float wider)
{
    g_build_wider = wider;
    set_map_view();
}

extern "C" void WidenMapView(void)
{
    g_camera_change = game_display::g_frames_between ? frame_interpolation::camera_change_being_built()
                                                     : frame_interpolation::CameraChange{};
    set_map_view();
}
