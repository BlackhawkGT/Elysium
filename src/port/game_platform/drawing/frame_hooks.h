#pragma once
// Hooks into the game's drawing, and what they note about each frame the game builds, for drawing that frame
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_set>
#include <utility>
#include <vector>

namespace frame_hooks {

// A corner's exact place on the screen and its distance
struct ScreenCorner {
    float x, y, depth;
};

// The point stored last at each place in memory in a frame, so that a packet's corner stored there is found as itself
struct StoredCorner {
    uint32_t position;
    ScreenCorner corner;
    int32_t point;  // which of the game frame's points the frames between game frames move it with, -1 for none
};
// The points stored while a frame is built, by where the game keeps each, in one table that keeps its size
// Each row carries the frame that wrote it, so a new frame only counts on and older rows are free
class StoredCorners {
public:
    const StoredCorner* find(const void* at) const
    {
        const Row& row = m_rows[row_of(at)];
        return row.written_in == m_frame ? &row.corner : nullptr;
    }

    void set(const void* at, StoredCorner corner)
    {
        size_t i = row_of(at);
        if (m_rows[i].written_in != m_frame) {
            if (2 * (m_taken + 1) > m_rows.size()) {
                grow();
                i = row_of(at);
            }
            m_rows[i].at = at;
            m_rows[i].written_in = m_frame;
            ++m_taken;
        }
        m_rows[i].corner = corner;
    }

    // The row stays taken with no place, so the rows after it are still found
    void erase(const void* at)
    {
        Row& row = m_rows[row_of(at)];
        if (row.written_in == m_frame) {
            row.at = nullptr;
        }
    }

    void clear()
    {
        m_taken = 0;
        if (++m_frame == kNever) {
            // The count starts over, so no row from 4 billion frames ago looks new
            for (Row& row : m_rows) {
                row.written_in = kNever;
            }
            ++m_frame;
        }
    }

private:
    struct Row {
        const void* at;
        uint32_t written_in;
        StoredCorner corner;
    };
    static constexpr uint32_t kNever = 0;

    // The row that holds `at` in this frame, or the free row where it goes
    size_t row_of(const void* at) const
    {
        // Fibonacci hashing (2^64 over the golden ratio), so places close together spread over the table
        size_t i = size_t(uint64_t(reinterpret_cast<uintptr_t>(at)) * 0x9E3779B97F4A7C15u >> (64 - m_bits));
        while (m_rows[i].written_in == m_frame && m_rows[i].at != at) {
            i = (i + 1) & (m_rows.size() - 1);
        }
        return i;
    }

    // Twice the rows, with this frame's points placed again, so the table stays at most half full
    void grow()
    {
        std::vector<Row> old(m_rows.size() * 2, Row{nullptr, kNever, {}});
        old.swap(m_rows);
        ++m_bits;
        m_taken = 0;
        for (const Row& row : old) {
            if (row.written_in == m_frame && row.at) {
                m_rows[row_of(row.at)] = row;
                ++m_taken;
            }
        }
    }

    std::vector<Row> m_rows = std::vector<Row>(2, Row{nullptr, kNever, {}});
    int m_bits = 1;  // the table has 2 to this power rows
    uint32_t m_frame = kNever + 1;
    size_t m_taken = 0;
};

// Packets with what a hook noted for each, sorted when the frame is drawn
template <class Note>
using ByPacket = std::vector<std::pair<const uint32_t*, Note>>;

// What was last noted for a packet, or null
template <class Note>
const Note* find_packet(const ByPacket<Note>& list, const uint32_t* packet)
{
    const auto* const first = list.data();
    const auto* const after = std::upper_bound(first, first + list.size(), packet,
                                               [](const uint32_t* p, const auto& noted) { return p < noted.first; });
    return after != first && (after - 1)->first == packet ? &(after - 1)->second : nullptr;
}

// A shape's corners the game made on the screen, a bit for each
struct MadeCorners {
    uint8_t made = 0;        // following the shape's stored corners
    uint8_t from_point = 0;  // made from one stored point
    uint8_t between = 0;     // made between two
    StoredCorner from[4] = {}, second[4] = {};
    float toward[4][2] = {};  // how far toward the second point, across and down
};

// The map's packets the game fogs by palette (HookFoggedMapPackets), with their step
struct FoggedPackets {
    const uint8_t* first;
    const uint8_t* end;
    int step;
};

// What the hooks noted while the game built one frame
struct BuiltFrame {
    StoredCorners corners_at;
    // The packets the mesh drawers drew as decals (HookDecalPacket), with how far behind a surface they still show
    ByPacket<uint8_t> decals;
    ByPacket<MadeCorners> corners_made_on_screen;
    // Shapes and queued glows the game lays out on the screen (HookFixedOnScreen)
    std::vector<const void*> fixed_on_screen;
    std::vector<FoggedPackets> fogged;
    // The shadows' packets with who cast them (HookShadowPacket)
    ByPacket<const void*> shadow_casters;
    // Who cast the shadows the game skips for their height (HookShadowTooHigh)
    std::vector<const void*> high_casters;
    // What could be stood on (HookPlatform)
    std::unordered_set<const void*> platforms;
    // A 4:3 frame takes this many parts of the screen's width, out of so many, kept with the frame since it's drawn
    // for the screen shape it was built for
    int narrowing[2] = {1, 1};
};

// What the hooks note for the frame the game is building
BuiltFrame& building();
// What the hooks noted for the frame being drawn
const BuiltFrame& drawn();
// The frame built last becomes the frame drawn and is sorted for drawing, and the next frame starts empty
void begin_drawing();

}  // namespace frame_hooks
