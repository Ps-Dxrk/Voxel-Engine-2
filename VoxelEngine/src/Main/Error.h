#pragma once

#include <stdio.h>

#define ASSERT(x) \
    do { \
        if (!(x)) { \
            printf("Error At Line: %d, FILE: %s\n", __LINE__, __FILE__); \
            __debugbreak(); \
        } \
    } while(0)
		