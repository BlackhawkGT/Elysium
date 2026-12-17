#pragma once
// A text file for a log or a report, written by a thread of its own through a pipe so the game never waits on the
// disk. finish_log_files closes any still open and waits for their threads.
#include <cstdio>
#include <string>

std::FILE* open_log_file(const std::string& path);
void close_log_file(std::FILE* file);
void finish_log_files();
