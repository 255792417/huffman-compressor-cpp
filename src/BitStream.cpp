#include <BitStream.hpp>

BitWriter::BitWriter(std::ostream &outputStream)
    : out(outputStream), buffer(0), bitCount(0)
{
}

BitWriter::~BitWriter()
{
    flushBitBuffer();
}

void BitWriter::writeBit(bool bit)
{
    buffer = (buffer << 1) | bit;
    bitCount++;

    if (bitCount == 8)
    {
        out.put(buffer);
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::writeByte(unsigned char byte)
{
    for (int i = 7; i >= 0; --i)
    {
        writeBit((byte >> i) & 1);
    }
}

void BitWriter::writeBytes(const void *data, size_t size)
{
    const unsigned char *bytes = static_cast<const unsigned char *>(data);
    for (size_t i = 0; i < size; ++i)
    {
        writeByte(bytes[i]);
    }
}

void BitWriter::writeString(const std::string &str)
{
    for (char ch : str)
    {
        writeByte(static_cast<unsigned char>(ch));
    }
}

void BitWriter::flushBitBuffer()
{
    if (bitCount > 0)
    {
        buffer <<= (8 - bitCount);
        out.put(buffer);
        buffer = 0;
        bitCount = 0;
    }
}

BitReader::BitReader(std::istream &inputStream)
    : in(inputStream), buffer(0), bitCount(0)
{
}

BitReader::~BitReader()
{
}

bool BitReader::readBit()
{
    if (bitCount == 0)
    {
        buffer = in.get();
        bitCount = 8;
    }

    bool bit = (buffer >> (bitCount - 1)) & 1;
    bitCount--;
    return bit;
}

unsigned char BitReader::readByte()
{
    unsigned char byte = 0;
    for (int i = 0; i < 8; ++i)
    {
        byte = (byte << 1) | readBit();
    }
    return byte;
}

void BitReader::readBytes(void *data, size_t size)
{
    unsigned char *bytes = static_cast<unsigned char *>(data);
    for (size_t i = 0; i < size; ++i)
    {
        bytes[i] = readByte();
    }
}

void BitReader::resetBuffer()
{
    bitCount = 0;
    buffer = 0;
}

unsigned long BitReader::getFileSize()
{
    std::streampos currentPos = in.tellg();
    in.seekg(0, std::ios::end);
    std::streampos endPos = in.tellg();
    in.seekg(currentPos);
    return static_cast<int>(endPos);
}