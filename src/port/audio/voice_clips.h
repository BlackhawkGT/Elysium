#pragma once
// Where the cutscene voices are on the disc. Each clip is one channel's run of audio sectors in an XA file, up to the
// sector marked as its end. The clip numbers are the same on both discs but the places differ, so each disc has a
// table, made by mml2-import --write-voice-table.
#include "platform/data_folder.h"

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace voice_clips {

struct Clip {
    uint8_t file;           // the game's voice file number
    uint8_t channel;        // the XA channel the clip is on
    uint32_t first_sector;  // its first and last sector, counted from the start of the XA file
    uint32_t last_sector;
};

// The XA file of one of the game's voice file numbers ("XA/ST02_37.XA"), or nullptr for the numbers without one
const char* xa_file(int file_number);

// The clips of a data folder's XA files, read from their sector headers, in the order the game counts them
bool scan(const DataFolder& data, std::vector<Clip>& clips, std::string& error);

// A clip from the tables built into the program, or nullptr
const Clip* find(Region region, int file_number, int clip_index);
// The number of the clip of a file on that channel from `first_sector` to `last_sector`, as the game's voice tables
// give a clip, or -1
int index_of(Region region, int file_number, int channel, uint32_t first_sector, uint32_t last_sector);

}  // namespace voice_clips

extern const voice_clips::Clip kUsVoiceClips[];
extern const size_t kUsVoiceClipCount;
extern const voice_clips::Clip kJapaneseVoiceClips[];
extern const size_t kJapaneseVoiceClipCount;
