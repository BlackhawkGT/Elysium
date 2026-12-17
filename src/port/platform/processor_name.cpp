#include "platform/processor_name.h"

#if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
#include <intrin.h>
#elif (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
#include <cpuid.h>
#elif defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#elif defined(__APPLE__)
#include <sys/sysctl.h>
#endif

#include <fstream>

std::string processor_name()
{
    std::string name;
#if defined(_MSC_VER) && (defined(_M_IX86) || defined(_M_X64))
    int words[12] = {};
    __cpuid(words, 0x80000000);
    if (unsigned(words[0]) >= 0x80000004u) {
        for (int i = 0; i < 3; ++i) {
            __cpuid(words + 4 * i, 0x80000002 + i);
        }
        name.assign(reinterpret_cast<const char*>(words), sizeof(words));
    }
#elif (defined(__GNUC__) || defined(__clang__)) && (defined(__i386__) || defined(__x86_64__))
    unsigned words[12] = {};
    if (__get_cpuid_max(0x80000000, nullptr) >= 0x80000004u) {
        for (unsigned i = 0; i < 3; ++i) {
            __get_cpuid(0x80000002 + i, &words[4 * i], &words[4 * i + 1], &words[4 * i + 2], &words[4 * i + 3]);
        }
        name.assign(reinterpret_cast<const char*>(words), sizeof(words));
    }
#elif defined(_WIN32)
    char brand[128] = {};
    DWORD size = sizeof(brand);
    if (RegGetValueA(HKEY_LOCAL_MACHINE, "HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
                     "ProcessorNameString", RRF_RT_REG_SZ, nullptr, brand, &size) == ERROR_SUCCESS) {
        name = brand;
    }
#elif defined(__APPLE__)
    char brand[128] = {};
    size_t size = sizeof(brand);
    if (sysctlbyname("machdep.cpu.brand_string", brand, &size, nullptr, 0) == 0) {
        name = brand;
    }
#else
    std::ifstream info("/proc/cpuinfo");
    for (std::string line; name.empty() && std::getline(info, line);) {
        if (line.rfind("model name", 0) == 0 || line.rfind("Hardware", 0) == 0) {
            name = line.substr(line.find(':') + 1);
        }
    }
#endif
    name = name.substr(0, name.find('\0'));
    const size_t first = name.find_first_not_of(' '), last = name.find_last_not_of(' ');
    return first == std::string::npos ? std::string() : name.substr(first, last - first + 1);
}
