#pragma once
#include <string_view>
#include <vector>

struct SDL_Window;

namespace save_cards {

void connect(SDL_Window* window);

void start_import();
void start_export(std::vector<int> slots, bool japanese);
bool under_way();
// How the last import or export went, empty until it's done
std::u16string_view message();
void clear_message();

// On the main thread only
void update();

}  // namespace save_cards
