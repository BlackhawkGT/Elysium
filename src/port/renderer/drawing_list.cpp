#include "renderer/drawing_list.h"

#include <cstdio>

namespace renderer {

void List::text(const TextLine& line, std::u16string_view characters)
{
    constexpr size_t kLineWords = sizeof(TextLine) / 4;
    uint32_t* const words = room(Call::kText, 1 + kLineWords + (characters.size() + 1) / 2);
    words[0] = uint32_t(characters.size());
    std::memcpy(words + 1, &line, sizeof(line));
    for (size_t i = 0; i < characters.size(); ++i) {
        words[1 + kLineWords + i / 2] |= uint32_t(characters[i]) << (i % 2 * 16);
    }
}

void List::band(std::span<const float> inner, std::span<const float> outer, uint32_t color)
{
    uint32_t* const words = room(Call::kBand, 1 + inner.size() + outer.size());
    words[0] = color;
    std::memcpy(words + 1, inner.data(), inner.size_bytes());
    std::memcpy(words + 1 + inner.size(), outer.data(), outer.size_bytes());
}

void List::scrolled_strip(int number, const ScrolledStrip& strip)
{
    uint32_t* const words = room(Call::kScrolledStrip, 1 + sizeof(strip) / 4);
    words[0] = uint32_t(number);
    std::memcpy(words + 1, &strip, sizeof(strip));
}

void List::load_colors(Rect area, std::span<const uint32_t> colors)
{
    uint32_t* const words = room(Call::kLoadColors, 4 + colors.size());
    std::memcpy(words, &area, sizeof(area));
    std::memcpy(words + 4, colors.data(), colors.size_bytes());
}

uint64_t List::fingerprint() const
{
    uint64_t hash = 0xCBF29CE484222325ull;  // FNV-1a
    for (const uint32_t word : words_) {
        hash = (hash ^ word) * 0x100000001B3ull;
    }
    return hash;
}

std::string List::describe() const
{
    std::string text;
    char line[400];
    auto add_rect = [&](const char* before, const Rect& area) {
        std::snprintf(line, sizeof(line), "%s(%d, %d) %d x %d", before, area.x, area.y, area.width, area.height);
        text += line;
    };
    for (Reader read(*this); !read.done(); read.next()) {
        switch (read.call()) {
        case Call::kFrame:
            add_rect("frame ", read.rect(0));
            std::snprintf(line, sizeof(line), ", %d x %d of its pixels to one of the screen's", read.number(4),
                          read.number(5));
            text += line;
            break;
        case Call::kArea:
            add_rect("area ", read.rect(0));
            std::snprintf(line, sizeof(line), ", %d and %d 256ths of a pixel left out at the sides", read.number(4),
                          read.number(5));
            text += line;
            break;
        case Call::kMask:
            text += read.word(0) ? "mask bit on" : "mask bit off";
            break;
        case Call::kClear:
            add_rect("clear ", read.rect(0));
            std::snprintf(line, sizeof(line), " to %06X", read.word(4));
            text += line;
            break;
        case Call::kCopy:
            add_rect("copy ", read.rect(0));
            std::snprintf(line, sizeof(line), " to (%d, %d)", read.number(4), read.number(5));
            text += line;
            break;
        case Call::kShape: {
            const Shape shape = read.shape();
            const DepthSettings& depth = shape.depth;
            static const char* const kinds[] = {"polygon", "line", "sprite"};
            std::snprintf(line, sizeof(line),
                          "%s, blend %d, texture %d page %04X palette %04X, size %d x %d, depth test %d decal %d "
                          "owner %d once %d fog %d whole pixels %d drawing order %d rectangle %d, narrowed %d of %d "
                          "toward %d, on surface %d box %u left out %d, planes %d and %d:",
                          kinds[int(shape.kind) % 3], shape.blend, int(shape.texture), shape.page, shape.palette,
                          shape.width, shape.height, depth.test, depth.decal, depth.owner, depth.once, depth.fog,
                          depth.whole_pixels, depth.drawing_order, depth.rectangle, depth.narrow_to, depth.narrow_of,
                          depth.narrow_toward, depth.on_surface, depth.surface, depth.left_out, depth.shared_plane[0],
                          depth.shared_plane[1]);
            text += line;
            for (int k = 0; k < shape.corner_count && k < 4; ++k) {
                const Corner& corner = shape.corners[k];
                std::snprintf(line, sizeof(line), " (%.9g, %.9g at %.9g, %06X, %.9g %.9g)", corner.x, corner.y,
                              corner.distance, corner.color, corner.u, corner.v);
                text += line;
            }
            break;
        }
        case Call::kBegin3d:
            add_rect("3D begins ", read.rect(0));
            text += read.word(4) ? ", keeping places" : "";
            break;
        case Call::kSeeThroughPart:
            text += "see-through 3D";
            break;
        case Call::kBehind3d:
            text += read.word(0) ? "behind the 3D" : "no longer behind the 3D";
            break;
        case Call::kTablePlace:
            std::snprintf(line, sizeof(line), "place %u", read.word(0));
            text += line;
            break;
        case Call::kSurfaces: {
            const std::span<const uint32_t> words = read.rest(0);
            std::snprintf(line, sizeof(line), "%zu boxes for shadows", words.size() * 4 / sizeof(Surface));
            text += line;
            for (const uint32_t word : words) {
                std::snprintf(line, sizeof(line), " %08X", word);
                text += line;
            }
            break;
        }
        case Call::kRipple:
            add_rect("ripple over ", read.rect(0));
            std::snprintf(line, sizeof(line), ", tint %06X, amount %d%s, at %d 128ths", read.word(4), read.number(5),
                          read.word(6) ? " as a factor" : "", read.number(7));
            text += line;
            break;
        case Call::kText: {
            const TextLine text_line = read.read<TextLine>(1);
            std::snprintf(line, sizeof(line),
                          "text at (%.9g, %.9g), size %.9g, squeeze %.9g, thicker %.9g, border %.9g, colors %06X and "
                          "%06X, weight %d: \"",
                          text_line.x, text_line.y, text_line.size, text_line.squeeze, text_line.thicker,
                          text_line.border, text_line.color, text_line.border_color, text_line.weight);
            text += line;
            const std::span<const uint32_t> characters = read.rest(1 + sizeof(TextLine) / 4);
            for (uint32_t i = 0; i < read.word(0); ++i) {
                const uint32_t character = characters[i / 2] >> (i % 2 * 16) & 0xFFFF;
                text += character >= 0x20 && character < 0x7F ? char(character) : '?';
            }
            text += "\"";
            break;
        }
        case Call::kBand: {
            const std::span<const uint32_t> places = read.rest(1);
            std::snprintf(line, sizeof(line), "band %06X between two outlines of %zu corners:", read.word(0),
                          places.size() / 4);
            text += line;
            for (const uint32_t place : places) {
                float value;
                std::memcpy(&value, &place, sizeof(value));
                std::snprintf(line, sizeof(line), " %.9g", value);
                text += line;
            }
            break;
        }
        case Call::kScrolledStrip: {
            const ScrolledStrip strip = read.read<ScrolledStrip>(1);
            std::snprintf(line, sizeof(line), "strip %d ", read.number(0));
            text += line;
            add_rect("at ", strip.place);
            std::snprintf(line, sizeof(line), " from column %d, window at %d 64ths of a row, rows going round from %d",
                          strip.from_x, strip.window, strip.round_first_row);
            text += line;
            break;
        }
        case Call::kLoadColors: {
            add_rect("colors loaded at ", read.rect(0));
            text += ":";
            for (const uint32_t color : read.rest(4)) {
                std::snprintf(line, sizeof(line), " %08X", color);
                text += line;
            }
            break;
        }
        }
        text += "\n";
    }
    return text;
}

}  // namespace renderer
