#include <HuffmanNode.hpp>

HuffmanNode::HuffmanNode(unsigned char character, unsigned frequency)
    : ch(character), freq(frequency), left(nullptr), right(nullptr)
{
}

HuffmanNode::~HuffmanNode()
{
    delete left;
    delete right;
}

bool HuffmanNode::isLeaf() const
{
    return left == nullptr && right == nullptr;
}

bool HuffmanNode::operator>(const HuffmanNode &other) const
{
    return freq > other.freq;
}