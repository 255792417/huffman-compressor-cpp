#pragma once
#include <HuffmanNode.hpp>
#include <BitStream.hpp>
#include <map>
#include <string>

class HuffmanTree
{
private:
    HuffmanNode *root;
    std::map<unsigned char, std::string> codes;
    std::map<unsigned char, unsigned> frequencies;

    void clearTree(HuffmanNode *node);
    void generateCodes(HuffmanNode *node, const std::string &currentCode);
    void computeFrequencies(HuffmanNode *node);

public:
    HuffmanTree();
    ~HuffmanTree();

    void buildTree(const std::map<unsigned char, unsigned> &freqs);
    void buildTree(HuffmanNode *rootNode);
    void serializeTree(BitWriter &bitWriter);
    void serializeTree(HuffmanNode *node, BitWriter &bitWriter);
    HuffmanNode *deserializeTree(BitReader &bitReader);
    HuffmanNode *deserializeTree(HuffmanNode *node, BitReader &bitReader);

    const std::map<unsigned char, std::string> &getCodes() const;
    const std::map<unsigned char, unsigned> &getFrequencies() const;
};