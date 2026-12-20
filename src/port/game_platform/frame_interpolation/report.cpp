#include "game_platform/frame_interpolation/internal.h"

namespace frame_interpolation {

std::set<uintptr_t> g_described;

std::string who(const char* list, int index, uintptr_t update)
{
    char text[96];
    if (index < 0) {
        std::snprintf(text, sizeof(text), "%s", list);
    } else {
        g_described.insert(update);
        std::snprintf(text, sizeof(text), "%s %d (its update 0x%08llX)", list, index,
                      static_cast<unsigned long long>(update));
    }
    return text;
}

namespace {

// A made shape's packet as it is compared with the game's, its float corners on their whole pixels
Shape as_compared(const Shape& shape)
{
    Shape compared = shape;
    const uint32_t code = shape.packet[1] >> 24;
    if (shape.floats && code >= kPolygon && code < kRectangle) {
        const PacketLayout layout = layout_of(code);
        for (size_t k = 0; k < layout.corners; ++k) {
            compared.packet[2 + layout.stride * k] =
                uint32_t(uint16_t(int16_t(whole(shape.x[k])))) | uint32_t(uint16_t(int16_t(whole(shape.y[k])))) << 16;
        }
    }
    return compared;
}

// How a shape differs from the game's packet, or empty when it is the same
std::string shape_difference(const Shape& shape, const uint32_t* packet, size_t number)
{
    char line[160];
    const uint32_t length = packet_length(packet);
    if (shape.length != length) {
        std::snprintf(line, sizeof(line), "shape %zu is %u words long, the game's %u", number, shape.length, length);
        return line;
    }
    const Shape compared = as_compared(shape);
    for (uint32_t i = 1; i <= length; ++i) {
        if (compared.packet[i] != packet[i]) {
            std::snprintf(line, sizeof(line), "shape %zu, word %u: %08X where the game has %08X", number, i,
                          compared.packet[i], packet[i]);
            return line;
        }
    }
    return {};
}

// The game's shapes and the made ones of an item, one after the other, as words
std::string side_by_side(const std::vector<const uint32_t*>& packets, const std::vector<const Shape*>& made)
{
    constexpr size_t kShown = 24;
    std::string text;
    char word[16];
    for (size_t n = 0; n < std::max(packets.size(), made.size()) && n < kShown; ++n) {
        text += "    game " + std::to_string(n + 1) + ":";
        for (uint32_t i = 1; n < packets.size() && i <= packet_length(packets[n]); ++i) {
            std::snprintf(word, sizeof(word), " %08X", packets[n][i]);
            text += word;
        }
        text += "\n    made " + std::to_string(n + 1) + ":";
        const Shape compared = n < made.size() ? as_compared(*made[n]) : Shape{};
        for (uint32_t i = 1; i <= compared.length; ++i) {
            std::snprintf(word, sizeof(word), " %08X", compared.packet[i]);
            text += word;
        }
        text += "\n";
    }
    return text;
}

struct KindName {
    const char* one;
    const char* many;
};

constexpr KindName kKindNames[] = {{"model", "models"},
                                   {"ground tile", "ground tiles"},
                                   {"map piece", "map pieces"},
                                   {"sky layer", "sky layers"},
                                   {"effect", "effects"},
                                   {"lock-on", "lock-ons"},
                                   {"pulsing shape", "pulsing shapes"},
                                   {"laser beam", "laser beams"},
                                   {"Sera laser beam", "Sera laser beams"},
                                   {"hit sparks burst", "hit sparks bursts"},
                                   {"status trail", "status trails"},
                                   {"ray burst", "ray bursts"},
                                   {"blast ring", "blast rings"},
                                   {"black hole", "black holes"},
                                   {"teleport light", "teleport lights"},
                                   {"ground shockwave", "ground shockwaves"},
                                   {"drill spin", "drill spins"},
                                   {"Crusher rings", "Crusher rings"},
                                   {"spray", "sprays"},
                                   {"world map", "world maps"},
                                   {"sky gradient", "sky gradients"},
                                   {"storm band", "storm bands"},
                                   {"rainbow", "rainbows"},
                                   {"snow or rain", "snow or rain effects"},
                                   {"snowstorm", "snowstorms"},
                                   {"spinning wipe", "spinning wipes"},
                                   {"shadow", "shadows"},
                                   {"tongue segment", "tongue segments"},
                                   {"sub-screen background", "sub-screen backgrounds"},
                                   {"ribbon trail", "ribbon trails"},
                                   {"charge arcs", "charge arcs"},
                                   {"Blade Arm beam", "Blade Arm beams"},
                                   {"Shield Arm shield", "Shield Arm shields"},
                                   {"star flash", "star flashes"},
                                   {"glow tail", "glow tails"},
                                   {"ring column", "ring columns"},
                                   {"ripple ring", "ripple rings"}};
constexpr int kKinds = int(std::size(kKindNames));
static_assert(kKinds == int(ItemKind::kRipple) + 1, "a name for each kind of item");

// The game's packets of item `n` in its list's order, with those the PS1 draws only half of
void game_packets(const GameFrame& frame, size_t n, std::vector<const uint32_t*>& packets, std::set<size_t>& halved)
{
    const Item& item = frame.items[n];
    if (item.kind == ItemKind::kEffect) {
        effect_packets(frame, frame.effects[frame.list_indexes[n]], packets);
        return;
    }
    // A layer's and the rainbow's packets take more room than their length
    const bool linked = item.kind == ItemKind::kLayer || item.kind == ItemKind::kRainbow;
    // The remade models leave out the triangles the PS1 leaves out. The remade map cuts those polygons into pieces the
    // chip takes, which aren't compared.
    const bool map = item.kind == ItemKind::kTile || item.kind == ItemKind::kPiece;
    const bool leaves_out = map || item.kind == ItemKind::kModel;
    const auto* const first = reinterpret_cast<const uint32_t*>(item.first);
    const auto* const end = reinterpret_cast<const uint32_t*>(item.end);
    for (const uint32_t* packet = first; packet >= first && packet < end;
         packet = linked ? linked_packet(packet) : packet + packet_length(packet) + 1) {
        const uint32_t code = packet[1] >> 24;
        if (leaves_out && code >= kPolygon && code < kLine) {
            const PacketLayout layout = layout_of(code);
            const uint32_t left_out = TrianglesLeftOut(packet + 2, layout.corners, layout.stride);
            if (left_out == (layout.corners == 4 ? 3u : 1u) || (map && left_out)) {
                continue;
            }
            if (left_out) {
                halved.insert(packets.size());
            }
        }
        packets.push_back(packet);
    }
}

// Puts the shapes made for item `n` in the order the game wrote its packets
void in_game_order(const GameFrame& frame, size_t n, std::vector<const Shape*>& made)
{
    auto reverse = [&made](size_t from, size_t to) {
        std::reverse(made.begin() + std::ptrdiff_t(from), made.begin() + std::ptrdiff_t(to));
    };
    switch (frame.items[n].kind) {
    case ItemKind::kEffect: {
        const uint8_t effect = effect_kind(frame.effect_words.data() + frame.effects[frame.list_indexes[n]].words);
        if (effect == kEffectArcs || effect == kEffectScreenArcs) {
            reverse(0, made.size());
        }
        break;
    }
    case ItemKind::kLockOn:
    case ItemKind::kGlowTrail:
    case ItemKind::kRipple:
        reverse(0, made.size());
        break;
    case ItemKind::kTile:
    case ItemKind::kPiece:
        // The game writes a split polygon as a chain of pieces, which are made last piece first
        for (size_t start = 0; start < made.size();) {
            size_t end = start + 1;
            while (end < made.size() && made[end]->source == made[start]->source) {
                ++end;
            }
            reverse(start, end);
            start = end;
        }
        break;
    case ItemKind::kPulsing:
    case ItemKind::kHitSparks:
    case ItemKind::kBlastRing:
    case ItemKind::kTeleportLight:
    case ItemKind::kDrillSpin:
    case ItemKind::kSpray:
    case ItemKind::kShield:
        // Made in pairs with the drawing mode second, where the game wrote it first
        for (size_t i = 0; i + 1 < made.size(); i += 2) {
            std::swap(made[i], made[i + 1]);
        }
        break;
    case ItemKind::kTrail:
    case ItemKind::kRayBurst:
        for (size_t i = 0; i + 2 < made.size(); i += 3) {
            std::swap(made[i], made[i + 2]);
        }
        break;
    case ItemKind::kRibbonTrail:
        for (size_t i = 0; i + 4 < made.size(); i += 5) {
            reverse(i, i + 5);
        }
        break;
    case ItemKind::kBladeArmBeam:
        // The blade is made in 2 runs of 5, then the trail in pairs, each with the drawing mode last
        for (size_t i = 0; i < 10 && i + 4 < made.size(); i += 5) {
            reverse(i, i + 5);
        }
        for (size_t i = 10; i + 1 < made.size(); i += 2) {
            std::swap(made[i], made[i + 1]);
        }
        break;
    case ItemKind::kChargeArcs:
    case ItemKind::kSeraLaserBeam:
        // Made in runs that end with their drawing mode, which the game wrote first
        for (size_t start = 0, i = 0; i < made.size(); ++i) {
            if ((made[i]->packet[1] >> 24) == kSetDrawingMode) {
                reverse(start, i + 1);
                start = i + 1;
            }
        }
        break;
    default:
        break;
    }
}

// How the first made shape that isn't the game's packet differs, skipping the halved ones
std::string first_difference(const std::vector<const uint32_t*>& packets, const std::vector<const Shape*>& made,
                             const std::set<size_t>& halved)
{
    for (size_t n = 0; n < packets.size() && n < made.size(); ++n) {
        if (!halved.count(n)) {
            std::string difference = shape_difference(*made[n], packets[n], n + 1);
            if (!difference.empty()) {
                return difference;
            }
        }
    }
    return {};
}

}  // namespace

std::string compare_with_game()
{
    std::vector<Shape> shapes;
    make_shapes(true, shapes);
    const GameFrame& frame = g_game_frames[g_drawn];
    int items[kKinds] = {}, made_shapes[kKinds] = {}, game_shapes[kKinds] = {}, differing = 0, cut_further = 0;
    std::string differences;
    char line[256];
    size_t at = 0;
    for (size_t n = 0; n < frame.items.size(); ++n) {
        std::vector<const Shape*> made;
        for (; at < shapes.size() && shapes[at].item == int(n); ++at) {
            if (shapes[at].cut_further) {
                ++cut_further;
            } else {
                made.push_back(&shapes[at]);
            }
        }
        const Item& item = frame.items[n];
        // A shadow the game skips has no packet to compare with
        if (!item.made_here || (item.kind == ItemKind::kShadow && frame.shadows[frame.list_indexes[n]].too_high)) {
            continue;
        }
        std::vector<const uint32_t*> packets;
        std::set<size_t> halved;
        game_packets(frame, n, packets, halved);
        in_game_order(frame, n, made);
        const std::string difference = first_difference(packets, made, halved);
        const int kind = int(item.kind);
        ++items[kind];
        made_shapes[kind] += int(made.size());
        game_shapes[kind] += int(packets.size());
        if ((packets.size() != made.size() || !difference.empty()) && ++differing <= 20) {
            std::snprintf(line, sizeof(line), "  %s %zu: the game wrote %zu shapes, %zu were made",
                          kKindNames[kind].one, n, packets.size(), made.size());
            differences += line;
            differences += difference.empty() ? "\n" : "; the first difference is " + difference + "\n";
            // The first few in full
            if (differing <= 3) {
                differences += side_by_side(packets, made);
            }
        }
    }
    // Precise 3D chooses the faces from the exact corners, so only Original draws what the PS1 draws
    std::string text =
        g_chipCorners ? "Remade:" : "Remade (compared with the PS1's drawing only with 3D precision set to Original):";
    for (int kind = 0; kind < kKinds; ++kind) {
        std::snprintf(line, sizeof(line), "%s %d %s with %d shapes (the game wrote %d)", kind ? "," : "", items[kind],
                      kKindNames[kind].many, made_shapes[kind], game_shapes[kind]);
        text += line;
    }
    if (cut_further) {
        std::snprintf(line, sizeof(line), ", and %d pieces of map polygons the PS1's chip refuses", cut_further);
        text += line;
    }
    if (differing == 0) {
        text += ". Made with the game's arithmetic, every shape is the same as the game's.\n";
    } else {
        std::snprintf(line, sizeof(line), ". Made with the game's arithmetic, %d differ%s:\n", differing,
                      differing > 20 ? " (the first 20 listed)" : "");
        text += line + differences;
    }
    return text;
}

namespace {

std::string describe_effect(const GameFrame& frame, size_t list_index)
{
    char text[256];
    const EffectDraw& draw = frame.effects[list_index];
    const uint8_t kind = effect_kind(frame.effect_words.data() + draw.words);
    const bool without_point = kind == kEffectScreenArcs && draw.screen[2] <= 0;
    const bool fixed = without_point && game_display::fixed_on_screen(draw.address);
    const char* what = kind == kEffectSprite       ? "a sprite"
                       : kind == kEffectArcs       ? "arcs around a point in the world"
                       : fixed                     ? "arcs fixed on the screen"
                       : kind == kEffectScreenArcs ? "arcs at a place on the screen"
                                                   : "a cone";
    if (draw.turn < 0) {
        std::snprintf(text, sizeof(text), "%s queued outside the objects' turns: it stays where its frame has it",
                      what);
        return text;
    }
    if (without_point && !fixed) {
        std::snprintf(text, sizeof(text), "%s with no stored point and no screen mark: they stay where their frame "
                      "has them", what);
        return text;
    }
    const ObjectTurn& turn = frame.turns[size_t(draw.turn)];
    const std::string by = who(turn.list, turn.index, turn.update);
    if (draw.before >= 0) {
        std::snprintf(text, sizeof(text), "%s queued by %s; it goes between frames from the frame before's", what,
                      by.c_str());
    } else if (draw.carried) {
        std::snprintf(text, sizeof(text), "%s queued by %s, made anew each frame; it goes along with its object", what,
                      by.c_str());
    } else if (draw.count_before == 0 || draw.kept_place >= 0) {
        std::snprintf(text, sizeof(text), "%s queued by %s, new in this frame", what, by.c_str());
    } else {
        std::snprintf(text, sizeof(text),
                      "%s queued by %s; it stays where its frame has it: %d of its kind in the frame before, %d now",
                      what, by.c_str(), draw.count_before, draw.count);
    }
    return text;
}

std::string describe_model(const GameFrame& frame, size_t list_index)
{
    char text[256];
    const ModelParts& model = frame.model_parts[list_index];
    const char* list = "";
    int index = -1;
    const uintptr_t update = ObjectUpdateFunction(model.key.owner, &list, &index);
    std::snprintf(text, sizeof(text), "a model of %s; %s", who(list, index, update).c_str(),
                  model.paired ? "its parts go between frames" : "new in this frame");
    return text;
}

std::string describe_shadow(const GameFrame& frame, size_t list_index)
{
    const auto& shadow = frame.shadows[list_index];
    if (shadow.too_high) {
        return "a shadow the game skips for its height, drawn onto the surfaces within 576 under its caster";
    }
    return shadow.before >= 0
               ? "a shadow; it goes along the ground between frames from the frame before's"
               : shadow.frames_back > 0
                     ? "a shadow back after frames undrawn; it goes on along the ground from its last one's"
                     : "a shadow, new in this frame";
}

// The item's index in the frame before, below 0 when it has none
template <auto List>
int before_in(const GameFrame& frame, size_t i)
{
    return (frame.*List)[i].before;
}

// The words for an item that depends only on whether the frame before had it
struct BeforeWords {
    ItemKind kind;
    int (*before)(const GameFrame& frame, size_t i);
    const char* between_frames;
    const char* new_in_frame;
};

constexpr BeforeWords kBeforeWords[] = {
    {ItemKind::kRayBurst, before_in<&GameFrame::ray_bursts>, "its rays fade into the frame before's",
     "new in this frame"},
    {ItemKind::kBlastRing, before_in<&GameFrame::blast_rings>, "it goes between frames from the frame before's",
     "new in this frame"},
    {ItemKind::kBlackHole, before_in<&GameFrame::black_holes>,
     "Sera's black hole; it goes between frames from the frame before's",
     "Sera's black hole, new in this frame"},
    {ItemKind::kSeraLaserBeam, before_in<&GameFrame::sera_laser_beams>,
     "Sera's laser beam; it goes between frames from the frame before's, its fins and rings by the frame counter",
     "Sera's laser beam, new in this frame; its fins and rings go on by the frame counter"},
    {ItemKind::kTeleportLight, before_in<&GameFrame::teleport_lights>,
     "Sera's teleport light; it goes between frames from the frame before's",
     "Sera's teleport light, new in this frame"},
    {ItemKind::kGroundShockwave, before_in<&GameFrame::ground_shockwaves>,
     "a ground shockwave; it goes between frames from the frame before's",
     "a ground shockwave, new in this frame"},
    {ItemKind::kDrillSpin, before_in<&GameFrame::drill_spins>,
     "the Drill Arm's spin; it goes between frames from the frame before's",
     "the Drill Arm's spin, new in this frame"},
    {ItemKind::kCrusherRings, before_in<&GameFrame::crusher_rings>,
     "the Crusher's blast rings; they go between frames from the frame before's",
     "the Crusher's blast rings, new in this frame"},
    {ItemKind::kSpray, before_in<&GameFrame::sprays>,
     "the Aqua Blaster's spray; its streaks go between frames from the frame before's",
     "the Aqua Blaster's spray, new in this frame"},
    {ItemKind::kWorldMap, before_in<&GameFrame::world_maps>,
     "the world map's tiles or place markers; they move with the map's scroll between frames",
     "the world map's tiles or place markers, new in this frame"},
    {ItemKind::kGradient, before_in<&GameFrame::gradients>,
     "the sky's color gradient; its bands move with the horizon between frames",
     "the sky's color gradient, new in this frame"},
    {ItemKind::kStormBand, before_in<&GameFrame::storm_bands>,
     "a band of the storm's backdrop; it scrolls between frames",
     "a band of the storm's backdrop, new in this frame"},
    {ItemKind::kRipple, before_in<&GameFrame::ripples>,
     "a ring of the Parabola Gun's ripple; it grows between frames from the frame before's",
     "a ring of the Parabola Gun's ripple, new in this frame"},
    {ItemKind::kTongue, before_in<&GameFrame::tongues>,
     "a segment of Galgalfummi's tongue; it goes between frames from the frame before's, joined to the segment it "
     "hangs from",
     "a segment of Galgalfummi's tongue, new in this frame"},
    {ItemKind::kRibbonTrail, before_in<&GameFrame::ribbon_trails>,
     "a ribbon trail; its points slide along the trail between frames",
     "a ribbon trail, new in this frame"},
    {ItemKind::kShield, before_in<&GameFrame::shields>,
     "the Shield Arm's shield; it goes between frames from the frame before's, its colors running on",
     "the Shield Arm's shield, new in this frame"},
    {ItemKind::kBladeArmBeam, before_in<&GameFrame::blade_arm_beams>,
     "the Blade Arm's beam; its trail slides along its path and its colors go on between frames",
     "the Blade Arm's beam, new in this frame"},
    {ItemKind::kGlowTrail, before_in<&GameFrame::glow_trails>,
     "a glow's tail; its newest place is the glow's in the frame, the older ones go between game frames",
     "a glow's tail, new in this frame"},
    {ItemKind::kStarFlash, before_in<&GameFrame::star_flashes>,
     "a spinning star flash; its point, turn and brightness go between frames from the frame before's",
     "a spinning star flash, new in this frame; its turn and brightness go on between frames"},
    {ItemKind::kChargeArcs, before_in<&GameFrame::charge_arcs>,
     "charge arcs; their place, length and glow go between frames, the bolts are the frame's",
     "charge arcs, new in this frame"},
    {ItemKind::kLaserBeam, before_in<&GameFrame::laser_beams>, "it goes between frames from the frame before's",
     "new in this frame"},
    {ItemKind::kHitSparks, before_in<&GameFrame::hit_sparks>, "it goes between frames from the frame before's",
     "new in this frame"},
    {ItemKind::kTrail, before_in<&GameFrame::trails>, "it goes between frames from the frame before's",
     "new in this frame"},
    {ItemKind::kPulsing, before_in<&GameFrame::pulsings>, "it goes between frames from the frame before's",
     "new in this frame"},
};

// The words for an item that doesn't depend on the frame before
const char* fixed_words(ItemKind kind)
{
    switch (kind) {
    case ItemKind::kRainbow:
        return "the rainbow; it is seen from each frame's camera";
    case ItemKind::kWeather:
        return "the snow or rain; each particle goes from where the one in its place was in the frame before";
    case ItemKind::kSnowstorm:
        return "the snowstorm's overlay; its pattern goes from where the frame before had it";
    case ItemKind::kSpinningWipe:
        return "the spinning wipe; its time goes on between frames";
    case ItemKind::kScrollingBackground:
        return "the sub-screen's background; its pattern slides on between frames";
    case ItemKind::kRingColumn:
        return "stage 52's column of rings; its rings turn on with the frame counter between frames";
    default:
        return nullptr;
    }
}

}  // namespace

std::string describe_item(int item)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    if (item < 0 || size_t(item) >= frame.items.size()) {
        return {};
    }
    const ItemKind kind = frame.items[size_t(item)].kind;
    const size_t list_index = frame.list_indexes[size_t(item)];
    if (kind == ItemKind::kEffect) {
        return describe_effect(frame, list_index);
    }
    if (kind == ItemKind::kModel) {
        return describe_model(frame, list_index);
    }
    if (kind == ItemKind::kShadow) {
        return describe_shadow(frame, list_index);
    }
    if (const char* fixed = fixed_words(kind)) {
        return fixed;
    }
    for (const BeforeWords& words : kBeforeWords) {
        if (words.kind == kind) {
            return words.before(frame, list_index) >= 0 ? words.between_frames : words.new_in_frame;
        }
    }
    return {};
}

std::string describe_writer(const void* packet)
{
    const GameFrame& frame = g_game_frames[g_drawn];
    const ObjectTurn* turn = writer_of(frame, packet);
    if (!turn) {
        return {};
    }
    char text[256];
    const std::string by = who(turn->list, turn->index, turn->update);
    if (!turn->paired) {
        std::snprintf(text, sizeof(text), "written in the turn of %s, which the frame before didn't have", by.c_str());
    } else {
        const size_t count = turn->points_end - turn->points_first;
        char way[160] = "";
        if (turn->points_before >= 0 && turn->points_paired == count) {
            std::snprintf(way, sizeof(way), "; each of its %zu points goes from the same one then", count);
        } else if (turn->points_before >= 0) {
            std::snprintf(way, sizeof(way), "; %zu of its %zu points go from ones then", turn->points_paired, count);
        } else if (turn->random && count) {
            std::snprintf(way, sizeof(way), "; it drew random numbers between its %zu points", count);
        }
        std::snprintf(text, sizeof(text), "written in the turn of %s, which moved %.1f units since the frame before%s",
                      by.c_str(), length(vec(turn->came)), way);
    }
    return text;
}

const void* writer_key(const void* packet)
{
    return writer_of(g_game_frames[g_drawn], packet);
}

void take_described(std::vector<uintptr_t>& into)
{
    into.insert(into.end(), g_described.begin(), g_described.end());
    g_described.clear();
}

std::string name_functions(const std::vector<uintptr_t>& addresses)
{
    const std::vector<std::string> names = function_names(addresses);
    std::string text;
    char line[400];
    for (size_t i = 0; i < addresses.size(); ++i) {
        std::snprintf(line, sizeof(line), "  0x%08llX is %s\n", static_cast<unsigned long long>(addresses[i]),
                      names[i].c_str());
        text += line;
    }
    return text;
}

}  // namespace frame_interpolation
