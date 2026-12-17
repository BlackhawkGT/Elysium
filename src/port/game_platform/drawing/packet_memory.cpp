#include "game_platform/drawing/packet_memory.h"

#include "game_platform/debug/crash_report.h"
#include "game_platform/game_prefix.h"

#include <SDL3/SDL.h>

#include <cassert>
#include <cstddef>

extern "C" {
#include "main_game_loop.h"
#include "main_video.h"
#include "screen_fades.h"
}

namespace {

// A run of memory that holds packets, and the place of its first 4-byte word
struct Run {
    uintptr_t start;
    uintptr_t bytes;
    uint32_t first;
};

struct Runs {
    Run list[8];
    int count = 0;
};

// The drawing memory comes first, since it holds most packets
const Runs g_runs = [] {
    Runs runs;
    auto add = [&](const void* start, size_t bytes) {
        const Run* last = runs.count ? &runs.list[runs.count - 1] : nullptr;
        const uint32_t first = last ? last->first + uint32_t((last->bytes + 3) / 4) : 0;
        assert(first + (bytes + 3) / 4 < PACKET_LIST_END);
        runs.list[runs.count++] = {reinterpret_cast<uintptr_t>(start), bytes, first};
    };
    size_t drawing_bytes = 0;
    const void* drawing = DrawingMemory(&drawing_bytes);
    add(drawing, drawing_bytes);
    add(g_fileMemory, sizeof(g_fileMemory));
    add(g_drawBuffers, sizeof(g_drawBuffers));
    add(g_orderingTableBuffers, sizeof(g_orderingTableBuffers));
    add(g_playerOrderingTables, sizeof(g_playerOrderingTables));
    add(g_screenFadePackets, sizeof(g_screenFadePackets));
    add(g_screenFadeModePackets, sizeof(g_screenFadeModePackets));
    return runs;
}();

// What PacketAt gives for the end of a list, so that its link is the end again
uint32_t g_list_end;

// In Debug builds a link to anything else stops, naming it, so that the runs are complete
uint32_t link_to_nowhere(const void* packet)
{
#if defined(NDEBUG)
    static bool reported = false;
    if (!reported) {
        reported = true;
        SDL_Log("A drawing packet outside the memory that holds packets ends its list there: %s",
                describe_address(packet).c_str());
    }
#else
    SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "A drawing packet outside the memory that holds packets: %s",
                 describe_address(packet).c_str());
    assert(!"a drawing packet outside the memory that holds packets");
#endif
    return PACKET_LIST_END;
}

}  // namespace

extern const uint32_t* const g_drawing_memory = reinterpret_cast<const uint32_t*>(g_runs.list[0].start);
extern const uint32_t g_drawing_words = uint32_t(g_runs.list[0].bytes / 4);

extern "C" uint32_t PacketPlace(const void* packet)
{
    const uintptr_t at = reinterpret_cast<uintptr_t>(packet);
    for (int i = 0; i < g_runs.count; ++i) {
        const Run& run = g_runs.list[i];
        if (const uintptr_t offset = at - run.start; offset < run.bytes && offset % 4 == 0) {
            return run.first + uint32_t(offset / 4);
        }
    }
    return packet == &g_list_end ? PACKET_LIST_END : link_to_nowhere(packet);
}

extern "C" void* PacketAt(uint32_t place)
{
    place &= PACKET_LIST_END;
    if (place == PACKET_LIST_END) {
        return &g_list_end;
    }
    for (int i = 0; i < g_runs.count; ++i) {
        const Run& run = g_runs.list[i];
        if (const uint32_t word = place - run.first; word < (run.bytes + 3) / 4) {
            return reinterpret_cast<void*>(run.start + uintptr_t(word) * 4);
        }
    }
    return nullptr;
}
