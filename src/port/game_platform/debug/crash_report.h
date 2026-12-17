#pragma once
// The crash report says where the program crashed and a log will write that down.
// Crashes Windows stops at once get reported at the next start.
// In a run nobody watches, a Debug build's failed check goes into the report instead of a window waiting for an answer.
// Linux and macOS end such a check with SIGABRT, which the report catches anyway.
void install_crash_report(bool unattended);

#include <string>

// The program's globals, the game's memory among them, and its stacks as they are now, as the crash report saves them
bool write_memory_dump(const std::string& file);
// Elysium --write-dump PROCESS THREAD EXCEPTION PROGRAM FILE writes another run's dump (Windows); 0 when written
int write_dump_of_other_run(int count, char** arguments);

// The function or global at an address, with the offset into it (for messages while finding problems)
std::string describe_address(const void* address);

#include <cstdint>
#include <vector>

// An address without a name in the debugging information stays a number
std::vector<std::string> function_names(const std::vector<uintptr_t>& addresses);

#include <array>
#include <cstdint>
#include <vector>

// Each address with the function or global at it and the offset into it, a line each
std::string describe_addresses(const std::vector<uintptr_t>& addresses);
