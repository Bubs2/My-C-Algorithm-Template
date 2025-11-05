#pragma once

#ifndef HEAP_H
#define HEAP_H

#include <stddef.h>
#include "common_type.h"

void heap_up(void* heap, size_t ele_size, int idx, CmpFunc cmp, SwapFunc swap);
void heap_down(void* heap, int size, size_t ele_size, int idx, CmpFunc cmp, SwapFunc swap);

#endif // HEAP_H