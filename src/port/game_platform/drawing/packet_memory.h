#pragma once
// The memory that holds the drawing packets and the ordering tables, where a link is a packet's place
#include "game_platform/game_prefix.h"

#include <bit>
#include <cstdint>

extern "C" {
#include "packet_tags.h"
}

// As many places as the 24-bit links name, so a list longer than this goes round in a loop
constexpr int kMostPackets = PACKET_LIST_END;

// The drawing memory, which most links lead into, and its size in 4-byte words
extern const uint32_t* const g_drawing_memory;
extern const uint32_t g_drawing_words;

// How many words follow a packet's first word
inline uint32_t packet_length(const uint32_t* packet)
{
    return std::bit_cast<PacketLinkTag>(packet[0]).len;
}

// The packet a packet links to, or null at the list's end or where its link leads to no packet
inline const uint32_t* linked_packet(const uint32_t* packet)
{
    const uint32_t next = getaddr(packet);
    if (next < g_drawing_words) {
        return g_drawing_memory + next;
    }
    return next == PACKET_LIST_END ? nullptr : static_cast<const uint32_t*>(PacketAt(next));
}
