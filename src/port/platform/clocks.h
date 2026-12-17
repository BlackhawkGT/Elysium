#pragma once
// The processor's and the graphics card's clock speeds as the system reports them, and the processor time used.
// Windows reports both clocks, Linux only the processor's and macOS neither.
#include <cstdint>

namespace clocks {

struct Speeds {
    int cpu_mhz = 0;
    int gpu_mhz = 0;
    int gpu_max_mhz = 0;
};

void set_gpu(const uint8_t luid[8]);
// 0 for a clock the system doesn't report, and for the processor's at the first reading
Speeds read();
// The processor time the whole program has used so far
uint64_t process_cpu_ns();

}  // namespace clocks
