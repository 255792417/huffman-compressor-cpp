#include <HuffmanCompressor.hpp>
#include <iostream>
#include <filesystem>

// Use standard namespace for filesystem if C++17
namespace fs = std::filesystem;

int main(int argc, char **argv)
{
    std::cout << "Huffman Compressor/Decompressor\n";
    std::cout << "Usage:\n";
    std::cout << "  To compress:   huffman -c <input_path> <output_file>\n";
    std::cout << "  To decompress: huffman -d <input_file> <output_path>\n";

    if (argc != 4)
    {
        std::cerr << "Invalid number of arguments.\n";
        return 1;
    }

    std::string mode = argv[1];
    fs::path inputPath = argv[2];
    fs::path outputPath = argv[3];

    try
    {
        if (mode == "-c")
        {
            if (!fs::exists(inputPath))
            {
                std::cerr << "Input does not exist: " << inputPath << "\n";
                return 1;
            }
            HuffmanCompressor::compress(inputPath, outputPath);
            std::cout << "Compression completed successfully.\n";
        }
        else if (mode == "-d")
        {
            if (!fs::exists(inputPath))
            {
                std::cerr << "Input file does not exist: " << inputPath << "\n";
                return 1;
            }
            HuffmanCompressor::decompress(inputPath, outputPath);
            std::cout << "Decompression completed successfully.\n";
        }
        else
        {
            std::cerr << "Invalid mode. Use -c for compression or -d for decompression.\n";
            return 1;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
