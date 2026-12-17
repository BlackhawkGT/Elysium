#pragma once
// The game's text tables that come from the disc (disc_text.h), filled from the disc of the text's language
#include <cstdint>
#include <string>
#include <vector>

class DataFolder;

namespace text_tables {

struct DiscTables {
    bool english = false;
    std::vector<std::vector<uint8_t>> tables;
};
// Reads the tables from a US or Japanese disc, on any thread. False, with the reason, when they can't be read.
bool read(const DataFolder& data, DiscTables& out, std::string& error);
void add(DiscTables&& disc);
// Puts the US version's text in the tables, or the Japanese version's
void use(bool english);

// The message boxes open while the text's language changes show their message again in the other language, and only a
// box that shows one of the tables is kept.
struct OpenBox {
    int box;
    uint8_t* table;
    int message;
    int column_width;  // in pixels, as the version's text code counts a box's width
};
std::vector<OpenBox> remember_boxes();
void reopen_boxes(const std::vector<OpenBox>& boxes);

// As the sub-screen shows it in English ("Calbania Island, Plains"), whatever the text's language; empty without the US
// disc or for an area without one
std::string place_name(int stage, int area);

}  // namespace text_tables
