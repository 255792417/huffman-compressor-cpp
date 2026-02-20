#pragma once
#include <string>
#include <cstdint>

struct FileEntry
{
    std::string relativePath;
    uint64_t originalSize;
};