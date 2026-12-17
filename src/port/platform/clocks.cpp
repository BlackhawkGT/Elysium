#include "platform/clocks.h"

#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winternl.h>
#include <d3dkmthk.h>
#include <pdh.h>
#else
#include <cstdlib>
#include <fstream>
#include <string>
#include <time.h>
#endif

#include <cstring>

namespace clocks {
namespace {

#ifdef _WIN32
PDH_HQUERY g_query = nullptr;
PDH_HCOUNTER g_performance = nullptr, g_frequency = nullptr;
D3DKMT_HANDLE g_adapter = 0;

int cpu_mhz()
{
    if (!g_query) {
        if (PdhOpenQueryW(nullptr, 0, &g_query) != ERROR_SUCCESS) {
            g_query = nullptr;
            return 0;
        }
        PdhAddEnglishCounterW(g_query, L"\\Processor Information(_Total)\\% Processor Performance", 0, &g_performance);
        PdhAddEnglishCounterW(g_query, L"\\Processor Information(_Total)\\Processor Frequency", 0, &g_frequency);
    }
    PDH_FMT_COUNTERVALUE performance{}, frequency{};
    if (PdhCollectQueryData(g_query) != ERROR_SUCCESS ||
        PdhGetFormattedCounterValue(g_performance, PDH_FMT_DOUBLE, nullptr, &performance) != ERROR_SUCCESS ||
        PdhGetFormattedCounterValue(g_frequency, PDH_FMT_DOUBLE, nullptr, &frequency) != ERROR_SUCCESS) {
        return 0;
    }
    return int(frequency.doubleValue * performance.doubleValue / 100 + 0.5);
}

// The 3D engine comes first
void read_gpu(Speeds& speeds)
{
    for (UINT node = 0; g_adapter && node < 8; ++node) {
        D3DKMT_NODE_PERFDATA engine{};
        engine.NodeOrdinal = node;
        D3DKMT_QUERYADAPTERINFO query{};
        query.hAdapter = g_adapter;
        query.Type = KMTQAITYPE_NODEPERFDATA;
        query.pPrivateDriverData = &engine;
        query.PrivateDriverDataSize = sizeof(engine);
        if (D3DKMTQueryAdapterInfo(&query) < 0) {
            return;
        }
        // Some drivers report a clock above their own fastest
        const ULONGLONG fastest = engine.MaxFrequencyOC > engine.MaxFrequency ? engine.MaxFrequencyOC
                                                                              : engine.MaxFrequency;
        if (engine.Frequency > 0 && (fastest == 0 || engine.Frequency <= fastest)) {
            speeds.gpu_mhz = int(engine.Frequency / 1000000);
            speeds.gpu_max_mhz = int(engine.MaxFrequency / 1000000);
            return;
        }
    }
}
#else
int cpu_mhz()
{
    double sum = 0;
    int cores = 0;
    for (int cpu = 0; cpu < 4096; ++cpu) {
        std::ifstream file("/sys/devices/system/cpu/cpu" + std::to_string(cpu) + "/cpufreq/scaling_cur_freq");
        long khz = 0;
        if (!(file >> khz)) {
            break;
        }
        sum += double(khz) / 1000;
        ++cores;
    }
    if (cores == 0) {
        // Some virtual machines have no frequency driver
        std::ifstream info("/proc/cpuinfo");
        for (std::string line; std::getline(info, line);) {
            if (line.rfind("cpu MHz", 0) == 0) {
                sum += std::strtod(line.c_str() + line.find(':') + 1, nullptr);
                ++cores;
            }
        }
    }
    return cores > 0 ? int(sum / cores + 0.5) : 0;
}
#endif

}  // namespace

void set_gpu(const uint8_t luid[8])
{
#ifdef _WIN32
    D3DKMT_OPENADAPTERFROMLUID open{};
    std::memcpy(&open.AdapterLuid, luid, sizeof(open.AdapterLuid));
    if (D3DKMTOpenAdapterFromLuid(&open) >= 0) {
        g_adapter = open.hAdapter;
    }
#else
    (void)luid;
#endif
}

Speeds read()
{
    Speeds speeds;
    speeds.cpu_mhz = cpu_mhz();
#ifdef _WIN32
    read_gpu(speeds);
#endif
    return speeds;
}

uint64_t process_cpu_ns()
{
#ifdef _WIN32
    FILETIME created, exited, kernel, user;
    if (!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user)) {
        return 0;
    }
    auto ns = [](const FILETIME& time) {
        return ((uint64_t(time.dwHighDateTime) << 32) | time.dwLowDateTime) * 100;
    };
    return ns(kernel) + ns(user);
#else
    timespec time{};
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &time);
    return uint64_t(time.tv_sec) * 1000000000ull + uint64_t(time.tv_nsec);
#endif
}

}  // namespace clocks
