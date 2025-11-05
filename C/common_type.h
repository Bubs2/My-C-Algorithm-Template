#pragma once

#ifndef COMMON_TYPE_H
#define COMMON_TYPE_H

typedef int (*CmpFunc)(const void* a, const void* b);
typedef void (*SwapFunc)(void* a, void* b);
typedef void (*FreeFunc)(void* a);

#endif // COMMON_TYPE_H