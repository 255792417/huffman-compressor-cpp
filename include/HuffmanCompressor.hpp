#pragma once
#include <fstream>
#include <string>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;

class HuffmanCompressor
{
public:
    static void compress(const fs::path &inputPath, const fs::path &outputPath);
    static void decompress(const fs::path &inputPath, const fs::path &outputPath);

private:
    static void compressFile(const fs::path &filePath, const std::string &relativePath, class BitWriter &bitWriter);
    static void collectFiles(const fs::path &inputPath, std::vector<fs::path> &files);
};