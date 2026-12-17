#pragma once
// Reads a cutscene voice clip from its XA file as the CD drive plays it, decoded and brought to 44100 Hz
#include "audio/voice_clips.h"
#include "audio/xa_decoder.h"

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>

namespace xa {

// The PS1 reads the voices at mode 0xC8 (RunDiscVoiceRequest), the drive's double speed. A clip lasts until the drive
// passes its last sector, so the sectors before its channel's first sound and after its last are silence.
constexpr int kSectorsPerSecond = 150;

class ClipReader {
public:
    ClipReader(const std::filesystem::path& file, const voice_clips::Clip& clip);
    // Adds left/right pairs to `out`. After the last sector come silence to the clip's full length and a moment for
    // the last pairs to come out of the filter.
    void read(uint32_t sectors, std::vector<float>& out);
    bool all_read() const { return next_ > clip_.last_sector; }

private:
    void add(int16_t left, int16_t right, std::vector<float>& out);
    void add_silence(uint64_t pairs, std::vector<float>& out);

    voice_clips::Clip clip_;
    std::ifstream file_;
    uint32_t next_;
    bool broken_ = false;
    bool heard_ = false;     // the clip's first sector of sound was read
    int sample_rate_ = 37800;
    uint64_t pairs_ = 0;     // taken in at the clip's own rate
    DecoderState state_;
    std::optional<RateConversion> conversion_;
    std::vector<uint8_t> sectors_;
};

}  // namespace xa
