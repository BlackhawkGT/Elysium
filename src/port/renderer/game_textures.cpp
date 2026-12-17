#include "renderer/game_textures.h"

namespace {

// A row of `part` in the pixels of a texture at `area`
size_t row_start(const PixelRect& area, const PixelRect& part, int row)
{
    return size_t(part.y - area.y + row) * size_t(area.width) + size_t(part.x - area.x);
}

}  // namespace

PixelRect GameTextures::changed_by(const PixelRect& area, const uint32_t* colors)
{
    before_.resize(size_t(area.width) * size_t(area.height));
    read(area, before_.data());
    int left = area.width, right = 0, top = area.height, bottom = 0;
    for (int y = 0; y < area.height; ++y) {
        const uint32_t* const old_row = before_.data() + size_t(y) * size_t(area.width);
        const uint32_t* const new_row = colors + size_t(y) * size_t(area.width);
        if (std::equal(old_row, old_row + area.width, new_row)) {
            continue;
        }
        int first = 0, last = area.width - 1;
        while (old_row[first] == new_row[first]) {
            ++first;
        }
        while (old_row[last] == new_row[last]) {
            --last;
        }
        left = std::min(left, first);
        right = std::max(right, last + 1);
        top = std::min(top, y);
        bottom = y + 1;
    }
    return {area.x + left, area.y + top, std::max(0, right - left), std::max(0, bottom - top)};
}

void GameTextures::add(const PixelRect& area, Colors colors, int target)
{
    // A loaded texture covers loaded and drawn textures, a drawn one only other drawn ones
    bool drawn_change = !colors;
    std::erase_if(textures_, [&](const Texture& texture) {
        const bool covered = area.holds(texture.area) && (colors || !texture.colors);
        drawn_change |= covered && !texture.colors;
        return covered;
    });
    drawn_changes_ += drawn_change ? 1 : 0;
    textures_.push_back({area, std::move(colors), target});
}

PixelRect GameTextures::load(const PixelRect& area, Colors colors)
{
    const PixelRect changed = changed_by(area, colors->data());
    const bool over_drawn = drawn_on_top(area);
    if (!changed.empty() || over_drawn) {
        drawn_changes_ += over_drawn ? 1 : 0;
        add(area, std::move(colors));
    }
    return changed;
}

PixelRect GameTextures::copy(const PixelRect& from, const PixelRect& to)
{
    auto moved = std::make_shared<std::vector<uint32_t>>(size_t(to.width) * size_t(to.height));
    read({from.x, from.y, to.width, to.height}, moved->data());
    const PixelRect changed = changed_by(to, moved->data());
    const bool over_drawn = drawn_on_top(to);
    if (changed.empty() && !over_drawn) {
        return changed;
    }
    drawn_changes_ += over_drawn ? 1 : 0;
    if (std::any_of(on_top_.begin(), on_top_.end(), [](int top) { return top != kLoaded; })) {
        add(to, std::move(moved));
        return changed;
    }
    for (Texture& texture : textures_) {
        const PixelRect part = intersect(texture.area, to);
        if (part.empty() || !texture.colors) {
            continue;
        }
        auto written = std::make_shared<std::vector<uint32_t>>(*texture.colors);
        for (int y = 0; y < part.height; ++y) {
            std::copy_n(moved->data() + row_start(to, part, y), part.width,
                        written->data() + row_start(texture.area, part, y));
        }
        texture.colors = std::move(written);
    }
    return changed;
}

void GameTextures::read(const PixelRect& area, uint32_t* colors) const
{
    std::fill_n(colors, size_t(area.width) * size_t(area.height), 0u);
    for (const Texture& texture : textures_) {
        const PixelRect part = intersect(texture.area, area);
        for (int y = 0; texture.colors && y < part.height; ++y) {
            std::copy_n(texture.colors->data() + row_start(texture.area, part, y), part.width,
                        colors + row_start(area, part, y));
        }
    }
}

uint32_t GameTextures::color(int x, int y) const
{
    for (auto texture = textures_.rbegin(); texture != textures_.rend(); ++texture) {
        const PixelRect& area = texture->area;
        if (texture->colors && x >= area.x && x < area.x + area.width && y >= area.y && y < area.y + area.height) {
            return (*texture->colors)[size_t(y - area.y) * size_t(area.width) + size_t(x - area.x)];
        }
    }
    return 0;
}

PixelRect GameTextures::drawn(const PixelRect& area, int target)
{
    for (auto texture = textures_.rbegin(); texture != textures_.rend(); ++texture) {
        if (intersect(texture->area, area).empty()) {
            continue;
        }
        if (!texture->colors && texture->target == target && texture->area.holds(area)) {
            // Only `area` is known to lie on top when a later texture reaches into this one
            const bool reached = std::any_of(textures_.rbegin(), texture, [&](const Texture& later) {
                return !intersect(later.area, texture->area).empty();
            });
            return reached ? area : texture->area;
        }
        break;
    }
    add(area, nullptr, target);
    return area;
}

void GameTextures::forget_drawn(int target)
{
    drawn_changes_ +=
        std::erase_if(textures_, [&](const Texture& texture) { return !texture.colors && texture.target == target; })
            ? 1
            : 0;
}

bool GameTextures::drawn_on_top(const PixelRect& area, PixelRect* where)
{
    on_top(area, on_top_);
    int left = area.width, right = 0, top = area.height, bottom = 0;
    for (int y = 0; y < area.height; ++y) {
        for (int x = 0; x < area.width; ++x) {
            if (on_top_[size_t(y) * size_t(area.width) + size_t(x)] >= 0) {
                left = std::min(left, x);
                right = std::max(right, x + 1);
                top = std::min(top, y);
                bottom = y + 1;
            }
        }
    }
    if (where) {
        *where = right > left ? PixelRect{area.x + left, area.y + top, right - left, bottom - top} : PixelRect{};
    }
    return right > left;
}

bool GameTextures::drawn_shows(int target)
{
    for (size_t i = 0; i < textures_.size(); ++i) {
        if (!textures_[i].colors && textures_[i].target == target) {
            on_top(textures_[i].area, on_top_);
            if (std::find(on_top_.begin(), on_top_.end(), target) != on_top_.end()) {
                return true;
            }
        }
    }
    return false;
}

void GameTextures::renumber_drawn(int target, int to)
{
    for (Texture& texture : textures_) {
        if (!texture.colors && texture.target == target) {
            texture.target = to;
            ++drawn_changes_;
        }
    }
}

bool GameTextures::has_drawn(int target) const
{
    return std::any_of(textures_.begin(), textures_.end(),
                       [&](const Texture& texture) { return !texture.colors && texture.target == target; });
}

int GameTextures::on_top(const PixelRect& area) const
{
    for (auto texture = textures_.rbegin(); texture != textures_.rend(); ++texture) {
        if (!intersect(texture->area, area).empty()) {
            return texture->colors ? int(kLoaded) : texture->target;
        }
    }
    return kNothing;
}

void GameTextures::on_top(const PixelRect& area, std::vector<int>& each) const
{
    each.assign(size_t(area.width) * size_t(area.height), int(kNothing));
    for (const Texture& texture : textures_) {
        const PixelRect part = intersect(texture.area, area);
        for (int y = 0; y < part.height; ++y) {
            std::fill_n(each.data() + row_start(area, part, y), part.width,
                        texture.colors ? int(kLoaded) : texture.target);
        }
    }
}
