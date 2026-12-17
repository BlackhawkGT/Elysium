#pragma once
// A hardware watch on 4 bytes of the game's memory (nullptr stops it) for Elysium --trace, and the functions that wrote
// there since the last call, each with 3 of its callers
#include <array>
#include <cstdint>
#include <vector>

void watch_random_seed(void* seed);
void take_seed_draws(std::vector<std::array<uintptr_t, 4>>& draws);
