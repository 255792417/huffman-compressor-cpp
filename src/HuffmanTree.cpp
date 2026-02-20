#include <HuffmanTree.hpp>
#include <HuffmanNode.hpp>
#include <map>
#include <string>
#include <queue>

HuffmanTree::HuffmanTree() : root(nullptr)
{
}

HuffmanTree::~HuffmanTree()
{
    clearTree(root);
}

void HuffmanTree::clearTree(HuffmanNode *node)
{
    if (node)
    {
        delete node;
    }
}

void HuffmanTree::generateCodes(HuffmanNode *node, const std::string &currentCode)
{
    if (!node)
        return;

    if (node->isLeaf())
    {
        codes[node->ch] = currentCode;
    }
    generateCodes(node->left, currentCode + "0");
    generateCodes(node->right, currentCode + "1");
}

bool CompareHuffmanNodes(HuffmanNode *a, HuffmanNode *b)
{
    return a->freq > b->freq;
}

void HuffmanTree::buildTree(const std::map<unsigned char, unsigned> &freqs)
{
    clearTree(root);

    std::priority_queue<HuffmanNode *, std::vector<HuffmanNode *>, decltype(&CompareHuffmanNodes)> minHeap(CompareHuffmanNodes);
    for (const auto &pair : freqs)
    {
        if (pair.second > 0)
            minHeap.push(new HuffmanNode(pair.first, pair.second));
    }
    while (minHeap.size() > 1)
    {
        HuffmanNode *left = minHeap.top();
        minHeap.pop();
        HuffmanNode *right = minHeap.top();
        minHeap.pop();

        HuffmanNode *internalNode = new HuffmanNode('\0', left->freq + right->freq);
        internalNode->left = left;
        internalNode->right = right;

        minHeap.push(internalNode);
    }
    root = minHeap.top();
    generateCodes(root, "");
}

void HuffmanTree::computeFrequencies(HuffmanNode *node)
{
    if (!node)
        return;

    if (node->isLeaf())
    {
        frequencies[node->ch] = node->freq;
    }
    computeFrequencies(node->left);
    computeFrequencies(node->right);
}

void HuffmanTree::buildTree(HuffmanNode *rootNode)
{
    clearTree(root);
    root = rootNode;
    generateCodes(root, "");

    // Rebuild frequencies map
    frequencies.clear();
    computeFrequencies(root);
}

void HuffmanTree::serializeTree(BitWriter &bitWriter)
{
    serializeTree(root, bitWriter);
}

void HuffmanTree::serializeTree(HuffmanNode *node, BitWriter &bitWriter)
{
    if (node->isLeaf())
    {
        bitWriter.writeBit(1);
        for (int i = 7; i >= 0; --i)
        {
            bitWriter.writeBit((node->ch >> i) & 1);
        }
    }
    else
    {
        bitWriter.writeBit(0);
        serializeTree(node->left, bitWriter);
        serializeTree(node->right, bitWriter);
    }
}

HuffmanNode *HuffmanTree::deserializeTree(BitReader &bitReader)
{
    return deserializeTree(nullptr, bitReader);
}

HuffmanNode *HuffmanTree::deserializeTree(HuffmanNode *node, BitReader &bitReader)
{
    bool bit = bitReader.readBit();
    if (bit)
    {
        unsigned char ch = 0;
        for (int i = 0; i < 8; ++i)
        {
            ch = (ch << 1) | bitReader.readBit();
        }
        return new HuffmanNode(ch, 0);
    }
    else
    {
        HuffmanNode *internalNode = new HuffmanNode('\0', 0);
        internalNode->left = deserializeTree(internalNode->left, bitReader);
        internalNode->right = deserializeTree(internalNode->right, bitReader);
        return internalNode;
    }
}

const std::map<unsigned char, std::string> &HuffmanTree::getCodes() const
{
    return codes;
}

const std::map<unsigned char, unsigned> &HuffmanTree::getFrequencies() const
{
    return frequencies;
}