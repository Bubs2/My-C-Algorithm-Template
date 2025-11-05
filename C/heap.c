#include "heap.h"

#define PA(i) ((i - 1) >> 1)
#define LC(i) ((i << 1) + 1)
#define RC(i) ((i << 1) + 2)

void heap_up(void* heap, size_t ele_size, int idx, CmpFunc cmp, SwapFunc swap) {
    char* heap_bytes = (char*)heap;

    while (idx > 0) {
        int p_idx = PA(idx);

        void* ch = heap_bytes + idx * ele_size;
        void* pa = heap_bytes + p_idx * ele_size;

        if (cmp(ch, pa)) {
            swap(ch, pa);
            idx = p_idx;
        }
        else {
            break;
        }
    }
}

void heap_down(void* heap, int size, size_t ele_size, int idx, CmpFunc cmp, SwapFunc swap) {
    char* heap_bytes = (char*)heap;

    while (LC(idx) < size) {
        int l_idx = LC(idx);
        int r_idx = RC(idx);

        void* pa = heap_bytes + idx * ele_size;
        void* lc = heap_bytes + l_idx * ele_size;
        void* rc = heap_bytes + r_idx * ele_size;

        int indices[3] = { idx, l_idx, r_idx };
        void* nodes[3] = { pa, lc, rc };
        int highest_priority_idx = 0;

        highest_priority_idx = cmp(nodes[highest_priority_idx], lc) ? highest_priority_idx : 1;
        highest_priority_idx = r_idx >= size || cmp(nodes[highest_priority_idx], rc) ? highest_priority_idx : 2;

        if (highest_priority_idx != 0) {
            swap(pa, nodes[highest_priority_idx]);

            idx = indices[highest_priority_idx];
        }
        else {
            break;
        }
    }
}