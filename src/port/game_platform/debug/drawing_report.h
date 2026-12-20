#pragma once
// The drawing report (F11) lists every packet the game sent in some frames, with how it was drawn
#include <cstdint>
#include <string>
#include <vector>

#include "renderer/game_renderer.h"

namespace drawing_report {

// A frame's counts, for its summary line
struct Counts {
    int packets = 0;
    int solid_3d = 0;
    int see_through_3d = 0;
    int shadows = 0;
    int flat = 0;
    int screen_shapes = 0;  // the flat shapes the screens draw at their marks, which aren't packets of their own
    int left_out = 0;
    int made = 0;      // shapes remade (counted among the packets)
    int replaced = 0;  // the game's packets they take the place of (not counted)
    int lost = 0;      // made shapes whose place the frame's list had passed
};

// Where a drawn frame is and what it was drawn with, which its notes start with
struct FrameStart {
    uint32_t frame = 0;
    std::string where;
    int32_t place[3] = {};  // MegaMan's place and turn
    int16_t turn[3] = {};
    bool cut = false;  // no frames between the game frame before and this one
    bool carried = false;  // a walk-through exit moved everything, the frame before too
    bool again = false;  // the game frame drawn again, at a higher frame rate
    float progress = 1;  // how far its motion is from the game frame before (0) to this one (1)
    // The game's camera up to its talk partner pointer, and the view the frame was drawn with
    uint8_t camera[0xE0] = {};
    uint8_t view[0x34] = {};
    PixelRect shown;
    bool display_on = true;
    float frame_left = 0, frame_width = 0;
    float fog_color[3] = {};
    size_t fog_palettes = 0;
    bool fog_on = false;  // the area has fog
    float fog_strengths[8] = {};
    GameRenderer::CardTimes card;  // the graphics card's work for the frame before, when it was timed
    std::string comparison;  // the remade shapes against the game's, made only for the frames after the key
};

// A frame's notes, in the order its packets are drawn
struct FrameNotes {
    // A line of its own, with its end
    void line(const std::string& text);
    // A packet of the game's, at its place in the 3D ordering table (-1 outside it), with the drawing mode in effect
    void packet(const uint32_t* packet, uint32_t length, int place, uint32_t mode);
    // Who wrote the packets from here on
    void writer(const std::string& text);
    // A shape remade at a place in the 3D ordering table, and one of the shapes drawn where its item's first packet is
    void made(const uint32_t* packet, uint32_t length, int place, int item, uint32_t mode);
    void made_at_first_packet(const uint32_t* packet, uint32_t length, int item, uint32_t mode);
    // What the item of the shapes from here on is
    void item(const std::string& text);
    // A packet of the game's left out for its item's remade shapes
    void replaced(const uint32_t* packet, uint32_t length, int place, int item, uint32_t mode);
    // How the shape of the packet noted last was drawn; `how` must last as long as the program
    void drawn(const char* how, const renderer::DepthSettings& settings, bool kept, const float* screen,
               const float* depth, size_t corners, int model);
    // The words of the packet noted last
    void words();
    // A made shape's float corners with their distances (0 for none) and its texture places, which its words don't
    // hold; null for what it doesn't have
    void exact_places(size_t corners, const float* x, const float* y, const float* distance, const float* texture);

    FrameStart start;
    const char* not_drawn = nullptr;  // why, for a frame that isn't drawn
    std::vector<uint32_t> notes;
    std::string texts;
    Counts counts;
    std::vector<uintptr_t> described;  // the update functions the texts name by their addresses
    uint64_t time = 0;                 // when it was drawn, in the clock's ticks
};

// Starts a frame and gives its notes, which last until end_frame
FrameNotes& begin_frame(FrameStart&& start);
// True when the frame ended a report, as the first frame of the game frame after its last
bool end_frame(const Counts& counts);
// A frame the game built but didn't draw, and what the screen shows meanwhile; true as for end_frame
bool frame_not_drawn(uint32_t frame, const char* why, PixelRect shown, bool display_on);
// Keeps the last seconds' frames for a report to look back on, or forgets them
void keep_recent(bool keep);
bool keeping_recent();
// Whether a frame starting now is to be noted, for the frames kept or a report still taking frames
bool noting();

// How the report names a screen drawn at every frame from the game's state, by its mark (game_display::kUIMark)
void describe_screens_with(std::string (*describe)(const uint32_t* mark, uint32_t length));
// Writes a report to `path`, with the frames kept from before when `before` is set and then the next `frames` game
// frames, each with every frame drawn for it. `name_functions` names the update functions at its end. False while a
// report still takes frames.
bool start(const std::string& path, int frames, bool before, const std::string& settings,
           std::string (*name_functions)(const std::vector<uintptr_t>& addresses));
// Whether a report still takes frames
bool writing();
// Waits until the reports started are written, before the program ends
void finish();

}  // namespace drawing_report
