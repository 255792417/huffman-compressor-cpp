#pragma once
#include <fstream>

class BitWriter
{
private:
    std::ostream &out;
    unsigned char buffer;
    int bitCount;

public:
    BitWriter(std::ostream &outputStream);
    ~BitWriter();

    void writeBit(bool bit);
    void writeByte(unsigned char byte);
    void writeBytes(const void *data, size_t size);
    void writeString(const std::string &str);
    void flushBitBuffer();
};

class BitReader
{
private:
    std::istream &in;
    unsigned char buffer;
    int bitCount;

public:
    BitReader(std::istream &inputStream);
    ~BitReader();
    bool readBit();
    unsigned char readByte();
    void readBytes(void *data, size_t size);
    void resetBuffer();

    unsigned long getFileSize();
};