#include <stdio.h>
#include <stdlib.h>
#include "rb_tree.h"

int cmp(const void* a, const void* b) { return *(int*)a - *(int*)b; }

int main() {
	// Example usage of RBTree
	RBTree* tree = RBT_create(sizeof(int), cmp, NULL);
	int value[] = { 1, 2, 3, 4, 5, 10, 16, 7, 100, 50, 74 };
	for (int i = 0; i < 11; i++) RBT_insert(tree, &(value[i]));
	for (int i = 0; i < 11; i++) {
		const int* found = (const int*)RBT_find(tree, &(value[i]));
		if (found) {
			// Found the value
			printf("Found value: %d\n", *found);
		}
	}
	RBT_free(tree);
	system("pause");
	return 0;
}