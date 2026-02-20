#pragma once

struct HuffmanNode
{
    unsigned char ch;
    unsigned freq;
    HuffmanNode *left, *right;

    HuffmanNode(unsigned char character, unsigned frequency);
    ~HuffmanNode();
    bool isLeaf() const;

    bool operator>(const HuffmanNode &other) const;
};