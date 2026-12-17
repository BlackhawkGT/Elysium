#pragma once
// SHA-256, to recognize the player's disc, check the imported files and tell whether the cached shaders are current.
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

class Sha256 {
public:
    Sha256();
    void update(const void* data, size_t size);
    std::array<uint8_t, 32> finish();
    // The digest as 64 lowercase hex digits
    std::string finish_hex();

    static std::string hex_of(const void* data, size_t size);
    // The digest's first 8 bytes as a number, enough to tell two pieces of data apart
    static uint64_t checksum(const void* data, size_t size);

private:
    void process_block(const uint8_t* block);

    uint32_t state_[8];
    uint8_t buffer_[64];
    size_t buffered_ = 0;
    uint64_t total_bytes_ = 0;
};
