#include "game_platform/text/subtitles.h"

#include "audio/voice_clips.h"
#include "game_platform/sound/game_sound.h"
#include "game_platform/text/game_text.h"
#include "game_platform/screens/menu_look.h"
#include "platform/built_in_files.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <string_view>
#include <thread>
#include <utility>
#include <vector>

namespace {

struct Reading {
    size_t index = 0;  // the character of the line it goes above
    std::u16string text;
};

struct Line {
    double start = 0, end = 0;  // in the file's frames from the clip's start
    std::u16string text;
    std::vector<Reading> readings;
};

struct ClipLines {
    double frames_per_second = 30;
    std::vector<Line> lines;  // by their start
};

// Each language's clips by name ("xa02_37_00"), English first, written once by the loader and then only read
std::map<std::string, ClipLines> g_clips[2];
std::atomic<bool> g_loaded{false};
Subtitles g_language = Subtitles::kEnglish;

struct Loader {
    std::thread thread;
    ~Loader()
    {
        if (thread.joinable()) {
            thread.join();
        }
    }
};
Loader g_loader;

constexpr const char* kFolders[2] = {"en", "jp"};

// Layer 1 of the frame's ordering table, by its place in the draw buffer, in front of the message boxes in layer 2
constexpr int kLayer = 1;
// In PS1 pixels; kSize gives capitals 10 tall with strokes about 1 wide, like the game's message text
constexpr float kSize = 12.75f, kReadingSize = kSize / 2, kGap = 1.5f, kMargin = 12, kBorder = 0.5f;

// The files' JSON
struct Json {
    enum class Kind { kNull, kTrue, kFalse, kNumber, kString, kArray, kObject };
    Kind kind = Kind::kNull;
    double number = 0;
    std::u16string text;
    std::vector<Json> items;
    std::vector<std::u16string> names;
    std::vector<Json> values;

    const Json* member(std::u16string_view name, Kind wanted) const
    {
        for (size_t i = 0; i < names.size(); ++i) {
            if (names[i] == name) {
                return values[i].kind == wanted ? &values[i] : nullptr;
            }
        }
        return nullptr;
    }
};

class JsonReader {
public:
    explicit JsonReader(std::string_view text) : text_(text) {}

    bool read(Json& value)
    {
        if (!parse(value, 0)) {
            return false;
        }
        space();
        return at_ == text_.size();
    }

private:
    std::string_view text_;
    size_t at_ = 0;

    bool more() const { return at_ < text_.size(); }
    char next() const { return text_[at_]; }

    void space()
    {
        while (more() && (next() == ' ' || next() == '\t' || next() == '\r' || next() == '\n')) {
            ++at_;
        }
    }

    bool word(std::string_view expected)
    {
        if (text_.substr(at_, expected.size()) != expected) {
            return false;
        }
        at_ += expected.size();
        return true;
    }

    bool parse(Json& value, int depth)
    {
        space();
        if (!more() || depth > 32) {
            return false;
        }
        if (next() == '{') {
            return object(value, depth);
        }
        if (next() == '[') {
            return array(value, depth);
        }
        if (next() == '"') {
            value.kind = Json::Kind::kString;
            return string(value.text);
        }
        if (word("true")) {
            value.kind = Json::Kind::kTrue;
            return true;
        }
        if (word("false")) {
            value.kind = Json::Kind::kFalse;
            return true;
        }
        if (word("null")) {
            value.kind = Json::Kind::kNull;
            return true;
        }
        return number(value);
    }

    bool object(Json& value, int depth)
    {
        value.kind = Json::Kind::kObject;
        ++at_;
        space();
        if (more() && next() == '}') {
            ++at_;
            return true;
        }
        for (;;) {
            space();
            std::u16string key;
            if (!more() || next() != '"' || !string(key)) {
                return false;
            }
            space();
            if (!more() || next() != ':') {
                return false;
            }
            ++at_;
            Json member;
            if (!parse(member, depth + 1)) {
                return false;
            }
            value.names.push_back(std::move(key));
            value.values.push_back(std::move(member));
            space();
            if (more() && next() == ',') {
                ++at_;
            } else if (more() && next() == '}') {
                ++at_;
                return true;
            } else {
                return false;
            }
        }
    }

    bool array(Json& value, int depth)
    {
        value.kind = Json::Kind::kArray;
        ++at_;
        space();
        if (more() && next() == ']') {
            ++at_;
            return true;
        }
        for (;;) {
            Json item;
            if (!parse(item, depth + 1)) {
                return false;
            }
            value.items.push_back(std::move(item));
            space();
            if (more() && next() == ',') {
                ++at_;
            } else if (more() && next() == ']') {
                ++at_;
                return true;
            } else {
                return false;
            }
        }
    }

    bool number(Json& value)
    {
        const size_t start = at_;
        while (more() && (std::isdigit(uint8_t(next())) || next() == '-' || next() == '+' || next() == '.' ||
                          next() == 'e' || next() == 'E')) {
            ++at_;
        }
        const std::string digits(text_.substr(start, at_ - start));
        char* end = nullptr;
        value.kind = Json::Kind::kNumber;
        value.number = std::strtod(digits.c_str(), &end);
        return !digits.empty() && end == digits.c_str() + digits.size();
    }

    bool hex4(char16_t& unit)
    {
        uint32_t value = 0;
        for (int k = 0; k < 4; ++k) {
            if (!more() || !std::isxdigit(uint8_t(next()))) {
                return false;
            }
            const char c = text_[at_++];
            value = value << 4 | uint32_t(c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10);
        }
        unit = char16_t(value);
        return true;
    }

    // From the opening quote; the text from UTF-8 into UTF-16, as the lines are drawn
    bool string(std::u16string& out)
    {
        ++at_;
        while (more()) {
            const uint8_t c = uint8_t(text_[at_++]);
            if (c == '"') {
                return true;
            }
            if (c == '\\') {
                if (!more()) {
                    return false;
                }
                const char escaped = text_[at_++];
                char16_t unit = 0;
                switch (escaped) {
                case '"': out += u'"'; break;
                case '\\': out += u'\\'; break;
                case '/': out += u'/'; break;
                case 'b': out += u'\b'; break;
                case 'f': out += u'\f'; break;
                case 'n': out += u'\n'; break;
                case 'r': out += u'\r'; break;
                case 't': out += u'\t'; break;
                case 'u':
                    if (!hex4(unit)) {
                        return false;
                    }
                    out += unit;
                    break;
                default:
                    return false;
                }
                continue;
            }
            uint32_t code = c;
            int following = 0;
            if (c >= 0xF0) {
                code = c & 0x07;
                following = 3;
            } else if (c >= 0xE0) {
                code = c & 0x0F;
                following = 2;
            } else if (c >= 0xC0) {
                code = c & 0x1F;
                following = 1;
            } else if (c >= 0x80) {
                return false;
            }
            for (int k = 0; k < following; ++k) {
                if (!more() || (uint8_t(next()) & 0xC0) != 0x80) {
                    return false;
                }
                code = code << 6 | (uint8_t(text_[at_++]) & 0x3F);
            }
            if (code >= 0x10000) {
                code -= 0x10000;
                out += char16_t(0xD800 + (code >> 10));
                out += char16_t(0xDC00 + (code & 0x3FF));
            } else {
                out += char16_t(code);
            }
        }
        return false;
    }
};

bool read_clip(std::string_view text, ClipLines& clip)
{
    Json root;
    if (text.empty() || !JsonReader(text).read(root) || root.kind != Json::Kind::kObject) {
        return false;
    }
    using Kind = Json::Kind;
    if (const Json* rate = root.member(u"frames_per_second", Kind::kNumber); rate && rate->number > 0) {
        clip.frames_per_second = rate->number;
    }
    const Json* lines = root.member(u"lines", Kind::kArray);
    if (!lines) {
        return false;
    }
    for (const Json& item : lines->items) {
        const Json* start = item.member(u"start", Kind::kNumber);
        const Json* end = item.member(u"end", Kind::kNumber);
        const Json* words = item.member(u"text", Kind::kString);
        if (!start || !end || !words) {
            continue;
        }
        Line line{start->number, end->number, words->text, {}};
        if (const Json* ruby = item.member(u"ruby", Kind::kArray)) {
            for (const Json& each : ruby->items) {
                const Json* index = each.member(u"index", Kind::kNumber);
                const Json* reading = each.member(u"reading", Kind::kString);
                if (index && reading && index->number >= 0 && size_t(index->number) < line.text.size()) {
                    line.readings.push_back({size_t(index->number), reading->text});
                }
            }
        }
        clip.lines.push_back(std::move(line));
    }
    std::stable_sort(clip.lines.begin(), clip.lines.end(),
                     [](const Line& a, const Line& b) { return a.start < b.start; });
    return true;
}

void load_all()
{
    for (int language = 0; language < 2; ++language) {
        const std::string folder = "subtitles/" + std::string(kFolders[language]) + "/";
        for (const built_in_files::File& file : built_in_files::in_folder(folder)) {
            if (!file.path.ends_with(".json")) {
                continue;
            }
            ClipLines clip;
            if (!read_clip({reinterpret_cast<const char*>(file.bytes.data()), file.bytes.size()}, clip)) {
                SDL_Log("The subtitles in %.*s can't be read", int(file.path.size()), file.path.data());
                continue;
            }
            std::string name(file.path.substr(folder.size(), file.path.size() - folder.size() - 5));
            std::transform(name.begin(), name.end(), name.begin(),
                           [](char c) { return char(std::tolower(uint8_t(c))); });
            g_clips[language][name] = std::move(clip);
        }
    }
    g_loaded.store(true, std::memory_order_release);
}

// A clip's name in the subtitles' files, made of the voice file's name ("XA/ST02_37.XA" is xa02_37) and
// the clip's place in it
std::string clip_name(int file, int clip)
{
    const char* path = voice_clips::xa_file(file);
    if (!path) {
        return {};
    }
    const std::string_view full(path);
    const size_t slash = full.rfind('/') + 1;
    const std::string_view stem = full.substr(slash, full.rfind('.') - slash);
    if (stem.size() < 3) {
        return {};
    }
    std::string name = "xa" + std::string(stem.substr(2));
    std::transform(name.begin(), name.end(), name.begin(), [](char c) { return char(std::tolower(uint8_t(c))); });
    char number[16];
    std::snprintf(number, sizeof(number), "_%02d", clip);
    return name + number;
}

// The line broken where it needs to be to fit `width`, at a space when the row has one, otherwise anywhere (Japanese)
std::vector<std::pair<size_t, size_t>> rows_of(std::u16string_view text, const std::vector<float>& advances, float width)
{
    std::vector<std::pair<size_t, size_t>> rows;
    size_t start = 0;
    while (start < text.size()) {
        while (start < text.size() && text[start] == u' ') {
            ++start;
        }
        if (start == text.size()) {
            break;
        }
        size_t end = start;
        float used = 0;
        while (end < text.size() && (end == start || used + advances[end] <= width)) {
            used += advances[end++];
        }
        if (end < text.size()) {
            const size_t space = text.rfind(u' ', end);
            if (space != std::u16string_view::npos && space > start) {
                end = space;
            }
        }
        rows.emplace_back(start, end);
        start = end;
    }
    return rows;
}

// Centered at the bottom of the frame, its readings above their characters
void draw_line(const Line& line)
{
    game_text::Style style;
    style.size = kSize;
    style.color = 0xFFFFFF;
    style.border_color = 0;
    style.border = kBorder / kSize;
    game_text::Style reading_style = style;
    reading_style.size = kReadingSize;
    reading_style.border = kBorder / kReadingSize;
    const menu_look::ScreenArea& area = menu_look::screen_area();
    const std::u16string_view text = line.text;
    std::vector<float> advances(text.size());
    for (size_t i = 0; i < text.size(); ++i) {
        advances[i] = game_text::width(text.substr(i, 1), style);
    }
    auto span = [&](size_t from, size_t to) {
        float total = 0;
        for (size_t i = from; i < to; ++i) {
            total += advances[i];
        }
        return total;
    };
    const std::vector<std::pair<size_t, size_t>> rows = rows_of(text, advances, float(area.width) - 2 * kMargin);
    float reading_above = 0, reading_below = 0;
    for (const Reading& reading : line.readings) {
        float above = 0, below = 0;
        game_text::reach(reading.text, reading_style, above, below);
        reading_above = std::max(reading_above, above);
        reading_below = std::max(reading_below, below);
    }
    const float step = kSize * 1.3f + (line.readings.empty() ? 0 : reading_above + reading_below + kGap);
    float baseline = float(area.height) - kMargin - step * float(rows.empty() ? 0 : rows.size() - 1);
    for (const auto& [from, to] : rows) {
        size_t last = to;
        while (last > from && text[last - 1] == u' ') {
            --last;
        }
        const std::u16string_view row = text.substr(from, last - from);
        const float left = float(area.width) / 2 - span(from, last) / 2;
        game_text::add_line(menu_look::layer(kLayer), left, baseline, row, style);
        float above = 0, below = 0;
        game_text::reach(row, style, above, below);
        for (const Reading& reading : line.readings) {
            if (reading.index < from || reading.index >= last) {
                continue;
            }
            const float middle = left + span(from, reading.index) + advances[reading.index] / 2;
            const float width = game_text::width(reading.text, reading_style);
            game_text::add_line(menu_look::layer(kLayer), middle - width / 2, baseline - above - kGap - reading_below,
                                reading.text, reading_style);
        }
        baseline += step;
    }
}

}  // namespace

namespace subtitles {

void load()
{
    if (!g_loader.thread.joinable()) {
        g_loader.thread = std::thread(load_all);
    }
}

bool found(Subtitles language)
{
    return language != Subtitles::kOff && g_loaded.load(std::memory_order_acquire) &&
           !g_clips[language == Subtitles::kJapanese ? 1 : 0].empty();
}

void use(Subtitles language)
{
    g_language = language;
}

}  // namespace subtitles

extern "C" void DrawSubtitles(void)
{
    int file = 0, clip = 0;
    double seconds = 0;
    if (g_language == Subtitles::kOff || !g_loaded.load(std::memory_order_acquire) ||
        !game_sound::voice_clip_played(file, clip, seconds)) {
        return;
    }
    const std::map<std::string, ClipLines>& clips = g_clips[g_language == Subtitles::kJapanese ? 1 : 0];
    const auto found = clips.find(clip_name(file, clip));
    if (found == clips.end()) {
        return;
    }
    // A line shows from its start until its end, or until the next one starts
    const double now = seconds * found->second.frames_per_second;
    const std::vector<Line>& lines = found->second.lines;
    for (size_t i = 0; i < lines.size() && lines[i].start <= now; ++i) {
        const bool next_started = i + 1 < lines.size() && lines[i + 1].start <= now;
        if (!next_started && now < lines[i].end) {
            draw_line(lines[i]);
        }
    }
}
