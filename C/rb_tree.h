#pragma once

#ifndef RB_TREE_H
#define RB_TREE_H

#include <stddef.h>
#include "common_type.h"

typedef struct RBTree RBTree;

RBTree* RBT_create(size_t ele_size, CmpFunc cmp, FreeFunc free_ele);
void RBT_free(RBTree* tree);

// Do not const_cast the return value unless you know what you are doing.
const void* RBT_find(const RBTree* tree, const void* ele);
// Do not const_cast the return value unless you know what you are doing.
const void* RBT_ceiling(const RBTree* tree, const void* ele);
// Do not const_cast the return value unless you know what you are doing.
const void* RBT_floor(const RBTree* tree, const void* ele);

int RBT_insert(RBTree* tree, const void* ele);
int RBT_delete(RBTree* tree, const void* ele);

#endif // RB_TREE_H