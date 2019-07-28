#pragma once
#include <inttypes.h>

void MurmurHash3_x86_32 ( const void * key, int len,
    uint32_t seed, void * out );