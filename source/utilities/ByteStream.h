#pragma once
#include <inttypes.h>
#include <string>
#include <SFML/System/Vector2.hpp>

struct ByteStream
{
    int32_t Capacity;
    int32_t At;
    uint8_t* Bytes;

    void Create(int32_t capacity);

    void WriteBytes(size_t count, const void* memory);
    void WriteU8(uint8_t value);
    void WriteI32(int32_t value);
    void WriteString(const std::string& string);
    void WriteFloat(float value);
    void WriteVector2f(const sf::Vector2f &vector);

    void ReadBytes(size_t count, void* buffer);
    uint8_t ReadU8(void);
    int32_t ReadI32(void);
    void ReadString(std::string& string);
    float ReadFloat(void);

    int32_t SaveToFile(const char* path);
    void LoadFromFile(const char* path);
};