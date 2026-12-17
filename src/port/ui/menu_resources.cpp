#include "ui/menu_resources.h"

#include "audio/samples.h"
#include "audio/sound_bank.h"
#include "platform/disc_container.h"
#include "platform/ps1_numbers.h"
#include "platform/portable_math.h"

#include <SDL3/SDL.h>

#include <cmath>
#include <cstring>
#include <fstream>

namespace {

// A PS1 color (5 bits each of red, green and blue) as RGBA; the PS1's see-through value 0 becomes fully see-through
uint32_t to_rgba(uint16_t color)
{
    if (color == 0) {
        return 0;
    }
    auto widen = [](uint32_t five) { return (five << 3) | (five >> 2); };
    return widen(color & 31) | (widen((color >> 5) & 31) << 8) | (widen((color >> 10) & 31) << 16) | 0xFF000000u;
}

// An image chunk's palette and image rectangles in video memory
struct ImageChunk {
    const disc_container::Chunk* chunk;
    uint16_t palette_x, palette_y, palette_width, palette_height;
    uint16_t x, y, width, height;
    const uint8_t* palette() const { return chunk->data.data(); }
    const uint8_t* pixels() const { return chunk->data.data() + size_t(palette_width) * palette_height * 2; }
};

bool find_image(const std::vector<disc_container::Chunk>& chunks, bool (*wanted)(const ImageChunk&), ImageChunk& out)
{
    for (const disc_container::Chunk& c : chunks) {
        if (c.type != disc_container::kImage && c.type != disc_container::kCompressedImage) {
            continue;
        }
        const disc_container::ImageHeader rects = disc_container::read_image_header(c.header);
        ImageChunk p{&c,           rects.palette.x, rects.palette.y, rects.palette.width, rects.palette.height,
                     rects.image.x, rects.image.y,   rects.image.width, rects.image.height};
        const size_t needed = size_t(p.palette_width) * p.palette_height * 2 + size_t(p.width) * p.height * 2;
        if (wanted(p) && c.data.size() >= needed) {
            out = p;
            return true;
        }
    }
    return false;
}

// Cuts a rectangle out of a 4-bit image (texels u, v in its own coordinates) through a 16-color palette
MenuImage cut_4bit(const uint8_t* pixels, int image_width, const uint16_t* palette, int u0, int v0, int width,
                     int height)
{
    MenuImage out;
    out.width = width;
    out.height = height;
    out.rgba.resize(size_t(width) * size_t(height));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const int u = u0 + x, v = v0 + y;
            const uint16_t pixel = read_u16(pixels + (size_t(v) * size_t(image_width) + size_t(u / 4)) * 2);
            out.rgba[size_t(y * width + x)] = to_rgba(palette[(pixel >> ((u & 3) * 4)) & 15]);
        }
    }
    return out;
}

// A tone of the system sound bank, decoded at its volume and at the rate the menu plays it
bool take_tone(const uint8_t* table, const uint8_t* samples, size_t sample_bytes, int tone, MenuSound& sound,
               std::string& error)
{
    // The tones follow the table's 5 instruments
    const sound_bank::Tone settings = sound_bank::read_tone(table + 5 * sound_bank::kInstrumentBytes + tone * sound_bank::kToneBytes);
    const int volume = settings.volume, center = settings.center_note, fine = settings.fine_tune;
    const int note = settings.lowest_note;
    const uint32_t start = settings.sample;
    if (settings.lowest_note != settings.highest_note || note != 60 + tone || start >= sample_bytes) {
        error = "The system sound bank doesn't look as expected (tone " + std::to_string(tone) + ")";
        return false;
    }
    size_t end = start;
    while (end + 16 <= sample_bytes && !(samples[end + 1] & 0x01)) {
        end += 16;  // up to the block marked as the sample's end
    }
    if (end + 16 > sample_bytes) {
        error = "A menu sound runs to the end of the sound bank";
        return false;
    }
    sound.samples = audio::decode_adpcm(samples + start, end + 16 - start);
    for (int16_t& s : sound.samples) {
        s = int16_t(s * volume / 127);
    }
    // The PS1's whole-number pitch setting (0x1000 = 44100 Hz), and the rate it plays at
    const double semitones = double(note - center) + fine / 128.0;
    const long pitch = std::lround(4096.0 * portable_math::exp2(semitones / 12.0));
    sound.sample_rate = int(std::lround(pitch * 44100.0 / 4096.0));
    return true;
}

bool save_png(const std::filesystem::path& path, const MenuImage& menu_image)
{
    SDL_Surface* image = SDL_CreateSurfaceFrom(menu_image.width, menu_image.height, SDL_PIXELFORMAT_RGBA32,
                                               const_cast<uint32_t*>(menu_image.rgba.data()), menu_image.width * 4);
    const bool saved = image && SDL_SavePNG(image, path.string().c_str());
    SDL_DestroySurface(image);
    return saved;
}

bool read_png(std::span<const uint8_t> bytes, MenuImage& menu_image)
{
    SDL_Surface* loaded = bytes.empty() ? nullptr : SDL_LoadPNG_IO(SDL_IOFromConstMem(bytes.data(), bytes.size()), true);
    SDL_Surface* image = loaded ? SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_RGBA32) : nullptr;
    SDL_DestroySurface(loaded);
    if (!image) {
        return false;
    }
    menu_image.width = image->w;
    menu_image.height = image->h;
    menu_image.rgba.resize(size_t(image->w) * size_t(image->h));
    for (int y = 0; y < image->h; ++y) {
        std::memcpy(menu_image.rgba.data() + size_t(y) * size_t(image->w),
                    static_cast<const uint8_t*>(image->pixels) + y * image->pitch, size_t(image->w) * 4);
    }
    SDL_DestroySurface(image);
    return true;
}

bool save_wav(const std::filesystem::path& path, const MenuSound& sound)
{
    const uint32_t data_bytes = uint32_t(sound.samples.size() * 2);
    auto u32 = [](uint32_t v) { return std::string{char(v), char(v >> 8), char(v >> 16), char(v >> 24)}; };
    auto u16 = [](uint32_t v) { return std::string{char(v), char(v >> 8)}; };
    const std::string header = "RIFF" + u32(36 + data_bytes) + "WAVE" + "fmt " + u32(16) + u16(1) + u16(1) +
                               u32(uint32_t(sound.sample_rate)) + u32(uint32_t(sound.sample_rate) * 2) + u16(2) +
                               u16(16) + "data" + u32(data_bytes);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.write(header.data(), std::streamsize(header.size()));
    out.write(reinterpret_cast<const char*>(sound.samples.data()), std::streamsize(data_bytes));
    return bool(out);
}

bool read_wav(std::span<const uint8_t> file, MenuSound& sound)
{
    SDL_AudioSpec spec{};
    Uint8* data = nullptr;
    Uint32 bytes = 0;
    if (file.empty() || !SDL_LoadWAV_IO(SDL_IOFromConstMem(file.data(), file.size()), true, &spec, &data, &bytes)) {
        return false;
    }
    // Whatever the file holds, as 16-bit mono at its own rate
    const SDL_AudioSpec wanted{SDL_AUDIO_S16, 1, spec.freq};
    Uint8* converted = nullptr;
    int converted_bytes = 0;
    const bool ok = SDL_ConvertAudioSamples(&spec, data, int(bytes), &wanted, &converted, &converted_bytes);
    SDL_free(data);
    if (!ok) {
        return false;
    }
    sound.samples.resize(size_t(converted_bytes) / 2);
    std::memcpy(sound.samples.data(), converted, sound.samples.size() * 2);
    sound.sample_rate = spec.freq;
    SDL_free(converted);
    return true;
}

}  // namespace

bool extract_menu_resources(const DataFolder& data, MenuResources& out, std::string& error)
{
    std::vector<uint8_t> file;
    std::vector<disc_container::Chunk> chunks;

    // The image at (832, 0) in video memory holds the background's 64 x 64 tile at texel (48, 32), 4 bits per texel,
    // and the palette chunk at (256, 508) holds its 16 colors at (288, 510).
    if (!data.read_file("COMMON/GAME.BIN", file) || !disc_container::read_chunks(file, chunks, error)) {
        error = "Could not read COMMON/GAME.BIN: " + error;
        return false;
    }
    ImageChunk sheet, palettes;
    if (!find_image(chunks, [](const ImageChunk& p) { return p.x == 832 && p.y == 0 && p.width == 64 && p.height == 128; },
                      sheet) ||
        !find_image(chunks, [](const ImageChunk& p) {
            return p.palette_x == 256 && p.palette_y == 508 && p.palette_width == 64 && p.palette_height == 3;
        }, palettes)) {
        error = "COMMON/GAME.BIN doesn't hold the options page's background where expected";
        return false;
    }
    uint16_t palette[16];
    for (int i = 0; i < 16; ++i) {
        palette[i] = read_u16(palettes.palette() + (2 * 64 + 32 + i) * 2);
    }
    out.background = cut_4bit(sheet.pixels(), 64, palette, 48, 32, MenuResources::kTileSize, MenuResources::kTileSize);

    // The arrow is at texel (227, 3), 26 x 26, of the title menu sheet at (640, 0), with the second 16 palette colors.
    if (!data.read_file("COMMON/TITLE.BIN", file) || !disc_container::read_chunks(file, chunks, error)) {
        error = "Could not read COMMON/TITLE.BIN: " + error;
        return false;
    }
    ImageChunk title;
    if (!find_image(chunks, [](const ImageChunk& p) {
            return p.x == 640 && p.y == 0 && p.width == 64 && p.height == 256 && p.palette_width >= 32;
        }, title)) {
        error = "COMMON/TITLE.BIN doesn't hold the menu arrow where expected";
        return false;
    }
    for (int i = 0; i < 16; ++i) {
        palette[i] = read_u16(title.palette() + (16 + i) * 2);
    }
    out.arrow = cut_4bit(title.pixels(), 64, palette, 227, 3, MenuResources::kArrowSize, MenuResources::kArrowSize);

    // The sounds are tones 0, 1 and 2 of the system sound bank (the type 5 chunk for sound slot 0 in COMMON/INIT.BIN)
    if (!data.read_file("COMMON/INIT.BIN", file) || !disc_container::read_chunks(file, chunks, error)) {
        error = "Could not read COMMON/INIT.BIN: " + error;
        return false;
    }
    for (const disc_container::Chunk& c : chunks) {
        if (c.type != 5 || (c.destination & 0xFFFF) != 0) {
            continue;
        }
        const uint32_t table_bytes = read_u32(&c.header[disc_container::kBankTableBytesAt]),
                       sample_bytes = read_u32(&c.header[disc_container::kBankSampleBytesAt]);
        const size_t samples_at = c.offset + (disc_container::kHeaderSize + table_bytes + disc_container::kSectorSize - 1) /
                                                 disc_container::kSectorSize * disc_container::kSectorSize;
        if (samples_at + sample_bytes > file.size()) {
            break;
        }
        const uint8_t* table = file.data() + c.offset + disc_container::kHeaderSize;
        const uint8_t* samples = file.data() + samples_at;
        return take_tone(table, samples, sample_bytes, 0, out.cursor, error) &&
               take_tone(table, samples, sample_bytes, 1, out.confirm, error) &&
               take_tone(table, samples, sample_bytes, 2, out.back, error);
    }
    error = "COMMON/INIT.BIN has no system sound bank";
    return false;
}

bool save_menu_resources(const MenuResources& r, const std::filesystem::path& folder, std::string& error)
{
    std::error_code ec;
    std::filesystem::create_directories(folder, ec);
    if (!save_png(folder / "background.png", r.background) || !save_png(folder / "arrow.png", r.arrow) ||
        !save_wav(folder / "cursor.wav", r.cursor) || !save_wav(folder / "confirm.wav", r.confirm) ||
        !save_wav(folder / "back.wav", r.back)) {
        error = "Could not write the menu's files into " + folder.string();
        return false;
    }
    return true;
}

bool read_menu_resources(const std::function<std::span<const uint8_t>(std::string_view name)>& file,
                         MenuResources& r, std::string& error)
{
    if (!read_png(file("background.png"), r.background)) {
        error = "No background.png";
        return false;
    }
    // A missing arrow or sounds just stay out
    read_png(file("arrow.png"), r.arrow);
    read_wav(file("cursor.wav"), r.cursor);
    read_wav(file("confirm.wav"), r.confirm);
    read_wav(file("back.wav"), r.back);
    return true;
}
