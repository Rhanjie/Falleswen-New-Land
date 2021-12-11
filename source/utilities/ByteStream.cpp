#include "ByteStream.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void ByteStream::Create(int32_t capacity)
{
    Capacity = capacity;
    At = 0;
    Bytes = (uint8_t*)malloc(Capacity);
}

void ByteStream::WriteBytes(size_t count, const void* memory)
{
    if (At + count >= Capacity)
    {
        int32_t prev_capacity = Capacity;
        Capacity *= 2;
        Bytes = (uint8_t*)realloc(Bytes, Capacity);

        printf("Reallocating byte stream %i -> %i\n",
            prev_capacity, Capacity);
    }

    memcpy(Bytes + At, memory, count);
    At += count;
}

void ByteStream::WriteU8(uint8_t value)
{
    WriteBytes(sizeof(value), &value);
}

void ByteStream::WriteI32(int32_t value)
{
    WriteBytes(sizeof(value), &value);
}

void ByteStream::WriteString(const std::string& string)
{
    int32_t length = (int32_t)string.size();
    WriteI32(length);
    WriteBytes(length, string.data());
}

void ByteStream::WriteFloat(float value)
{
    WriteBytes(sizeof(value), &value);
}

void ByteStream::WriteVector2f(const sf::Vector2f& vector)
{
    WriteFloat(vector.x);
    WriteFloat(vector.y);
}

int32_t ByteStream::SaveToFile(const char* path)
{
    int32_t result = 0;
    FILE* file = fopen(path, "wb");
    if (file)
    {
        result =
            fwrite(Bytes, At, 1, file) == 1;
        fclose(file);
    }
    return result;
}

void ByteStream::LoadFromFile(const char* path)
{
    At = 0;

    free(Bytes);
    Bytes = 0;
    Capacity = 0;

    int32_t result = 0;
    FILE* file = fopen(path, "rb");
    if (file)
    {
        fseek(file, 0, SEEK_END);
        size_t length = ftell(file);
        fseek(file, 0, SEEK_SET);
        Bytes = (uint8_t*)malloc(length);
        if (fread(Bytes, length, 1, file) != 1)
        {
            free(Bytes);
            Bytes = 0;
            Capacity = 0;
        }
        else
        {
            Capacity = length;
        }
        fclose(file);
    }
}

void ByteStream::ReadBytes(size_t count, void* buffer)
{
    memcpy(buffer, Bytes + At, count);
    At += count;
}

uint8_t ByteStream::ReadU8(void)
{
    uint8_t result = 0;
    ReadBytes(sizeof(result), &result);
    return result;
}

int32_t ByteStream::ReadI32(void)
{
    int32_t result = 0;
    ReadBytes(sizeof(result), &result);
    return result;
}

void ByteStream::ReadString(std::string& string)
{
    int32_t length = ReadI32();
    string.resize(length);
    ReadBytes(length, string.data());
}

float ByteStream::ReadFloat(void)
{
    float result = 0;
    ReadBytes(sizeof(result), &result);
    return result;
}