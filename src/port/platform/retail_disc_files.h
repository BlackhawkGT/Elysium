#pragma once
// The files of the retail discs that can be imported, with their place on the disc, size and SHA-256 as the import
// stores them (no game data). Made by mml2-import --write-disc-table.
#include <cstddef>
#include <cstdint>

struct RetailDiscFile {
    const char* path;       // disc path, such as "XA/COM_18.XA"
    bool voices;            // a cutscene voice file, kept as whole 2336-byte sectors
    uint32_t first_sector;  // where the file starts on the disc
    uint32_t sectors;
    uint32_t bytes;         // its size in the data folder
    const char* sha256;
};

extern const RetailDiscFile kUsDiscFiles[];
extern const size_t kUsDiscFileCount;
extern const RetailDiscFile kJapaneseDiscFiles[];
extern const size_t kJapaneseDiscFileCount;
