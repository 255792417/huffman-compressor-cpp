#include <HuffmanCompressor.hpp>
#include <HuffmanTree.hpp>
#include <BitStream.hpp>
#include <map>
#include <iostream>
#include <vector>
#include <filesystem>

namespace fs = std::filesystem;

// HEADER FORMAT:
// Magic Number : 2 bytes : "HF"
// File Count : 4 bytes

// PER FILE FORMAT:
// Path Length : 2 bytes
// Path String : variable
// File Size : 8 bytes
// Serialized Huffman Tree : variable size
// Compressed Data : variable size

void HuffmanCompressor::collectFiles(const fs::path &inputPath, std::vector<fs::path> &files)
{
    if (fs::is_regular_file(inputPath))
    {
        files.push_back(inputPath);
    }
    else if (fs::is_directory(inputPath))
    {
        for (const auto &entry : fs::recursive_directory_iterator(inputPath))
        {
            if (entry.is_regular_file())
            {
                files.push_back(entry.path());
            }
        }
    }
}

void HuffmanCompressor::compress(const fs::path &inputPath, const fs::path &outputPath)
{
    std::vector<fs::path> files;
    collectFiles(inputPath, files);

    std::ofstream outputFile(outputPath, std::ios::binary);
    BitWriter bitWriter(outputFile);
    
    // Write Header
    bitWriter.writeString("HF"); // Magic
    
    // Write File Count
    uint32_t fileCount = static_cast<uint32_t>(files.size());
    bitWriter.writeBytes(&fileCount, sizeof(fileCount)); 

    fs::path basePath = fs::is_directory(inputPath) ? inputPath : inputPath.parent_path();
    if(basePath.empty()) basePath = "."; 

    for (const auto &filePath : files)
    {
        std::string relativePath = fs::relative(filePath, basePath).string();
        compressFile(filePath, relativePath, bitWriter);
        bitWriter.flushBitBuffer(); // Ensure byte alignment between files
    }
}

void HuffmanCompressor::compressFile(const fs::path &filePath, const std::string &relativePath, BitWriter &bitWriter)
{
    std::ifstream inputFile(filePath, std::ios::binary);
    if (!inputFile) return; 
    
    // 1. Calculate frequencies
    std::map<unsigned char, unsigned> freqs;
    char ch;
    while (inputFile.get(ch))
    {
        freqs[static_cast<unsigned char>(ch)]++;
    }

    // Reset input file to beginning
    inputFile.clear();
    inputFile.seekg(0, std::ios::beg);

    // Get file size
    inputFile.seekg(0, std::ios::end);
    uint64_t originalFileSize = inputFile.tellg();
    inputFile.seekg(0, std::ios::beg);

    // --- Write File Metadata ---
    
    // Path Length & Path
    uint16_t pathLen = static_cast<uint16_t>(relativePath.size());
    bitWriter.writeBytes(&pathLen, sizeof(pathLen));
    bitWriter.writeString(relativePath);
    
    // File Size
    bitWriter.writeBytes(&originalFileSize, sizeof(originalFileSize));

    if (originalFileSize == 0) return;

    HuffmanTree huffmanTree;
    huffmanTree.buildTree(freqs);

    // Write Tree
    huffmanTree.serializeTree(bitWriter);

    const auto &codes = huffmanTree.getCodes();
    
    // Encode Content
    while (inputFile.get(ch))
    {
        const std::string &code = codes.at(static_cast<unsigned char>(ch));
        for (char bitChar : code)
        {
            bitWriter.writeBit(bitChar == '1');
        }
    }
}

void HuffmanCompressor::decompress(const fs::path &inputPath, const fs::path &outputPath)
{
    std::ifstream inputFile(inputPath, std::ios::binary);
    BitReader bitReader(inputFile);

    char magicNumber[2];
    bitReader.readBytes(magicNumber, 2);
    
    if (magicNumber[0] != 'H' || magicNumber[1] != 'F')
    {
        throw std::runtime_error("Invalid file format");
    }

    uint32_t fileCount;
    bitReader.readBytes(&fileCount, sizeof(fileCount));
    
    fs::path baseOutputPath = outputPath;
    
    if (!fs::exists(baseOutputPath))
    {
        fs::create_directories(baseOutputPath);
    }

    for (uint32_t i = 0; i < fileCount; ++i)
    {
        uint16_t pathLen;
        bitReader.readBytes(&pathLen, sizeof(pathLen));
        
        std::string relativePathStr;
        relativePathStr.resize(pathLen);
        for(int j=0; j<pathLen; ++j) relativePathStr[j] = static_cast<char>(bitReader.readByte());
        
        uint64_t originalFileSize;
        bitReader.readBytes(&originalFileSize, sizeof(originalFileSize));

        fs::path fullOutputPath = baseOutputPath / relativePathStr;
        
        // Ensure directories exist
        if (fullOutputPath.has_parent_path())
        {
            fs::create_directories(fullOutputPath.parent_path());
        }

        if (originalFileSize == 0)
        {
            // Create empty file
            std::ofstream(fullOutputPath, std::ios::binary);
            bitReader.resetBuffer(); 
            continue;
        }

        std::ofstream fileOut(fullOutputPath, std::ios::binary);

        HuffmanTree huffmanTree;
        HuffmanNode *rootNode = huffmanTree.deserializeTree(bitReader);
        huffmanTree.buildTree(rootNode);

        HuffmanNode *currentNode = rootNode;
        for (uint64_t j = 0; j < originalFileSize; ++j)
        {
            while (!currentNode->isLeaf())
            {
                bool bit = bitReader.readBit();
                if (bit)
                {
                    currentNode = currentNode->right;
                }
                else
                {
                    currentNode = currentNode->left;
                }
            }
            fileOut.put(static_cast<char>(currentNode->ch));
            currentNode = rootNode;
        }
        
        // Align to byte boundary for next file read
        bitReader.resetBuffer();
    }
}
