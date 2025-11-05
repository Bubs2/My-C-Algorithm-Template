#include <stdlib.h>
#include <string.h>
#include "rb_tree.h"

typedef enum { R, B } Color;
typedef enum { LC, RC, PA } NEBR;

typedef struct Node {
	void* ele;
	Color color;
	struct Node* nebr[3]; // 0 - left, 1 - right, 2 - parent
} Node;

struct RBTree {
	Node* root;
	Node* nil;
	size_t ele_size;
	CmpFunc cmp;
	FreeFunc free_ele;
};

// Creation and Deletion.

RBTree* RBT_create(size_t ele_size, CmpFunc cmp, FreeFunc free_ele) {
	RBTree* tree = (RBTree*)malloc(sizeof(RBTree));
	if (!tree) return NULL;

	tree->ele_size = ele_size;
	tree->cmp = cmp;
	tree->free_ele = free_ele;

	tree->nil = (Node*)malloc(sizeof(Node));
	if (!tree->nil) {
		free(tree);
		return NULL;
	}

	tree->nil->color = B;
	tree->nil->ele = NULL;
	tree->nil->nebr[LC] = tree->nil->nebr[RC] = tree->nil->nebr[PA] = NULL;
	tree->root = tree->nil;
	return tree;
}

void free_node_recursive(RBTree* tree, Node* node) {
	if (node == tree->nil) return;
	free_node_recursive(tree, node->nebr[LC]);
	free_node_recursive(tree, node->nebr[RC]);
	if (tree->free_ele) tree->free_ele(node->ele);
	free(node);
}

void RBT_free(RBTree* tree) {
	if (!tree) return;
	free_node_recursive(tree, tree->root);
	free(tree->nil);
	free(tree);
}

// Find, Ceiling, Floor and other search functions.

const void* RBT_find(const RBTree* tree, const void* ele) {
	Node* curr = tree->root;
	while (curr != tree->nil) {
		int cmp_res = tree->cmp(ele, curr->ele);
		if (cmp_res == 0)
			return curr->ele;
		else if (cmp_res < 0)
			curr = curr->nebr[LC];
		else
			curr = curr->nebr[RC];
	}
	return NULL;
}

const void* RBT_ceiling(const RBTree* tree, const void* ele) {
	Node* curr = tree->root;
	Node* ceil = tree->nil;
	while (curr != tree->nil) {
		int cmp_res = tree->cmp(ele, curr->ele);
		if (cmp_res == 0) {
			return curr->ele;
		}
		else if (cmp_res < 0) {
			ceil = curr;
			curr = curr->nebr[LC];
		}
		else {
			curr = curr->nebr[RC];
		}
	}
	return (ceil != tree->nil) ? ceil->ele : NULL;
}

const void* RBT_floor(const RBTree* tree, const void* ele) {
	Node* curr = tree->root;
	Node* floor = tree->nil;
	while (curr != tree->nil) {
		int cmp_res = tree->cmp(ele, curr->ele);
		if (cmp_res == 0) {
			return curr->ele;
		}
		else if (cmp_res < 0) {
			curr = curr->nebr[LC];
		}
		else {
			floor = curr;
			curr = curr->nebr[RC];
		}
	}
	return (floor != tree->nil) ? floor->ele : NULL;
}


// Insertion, Deletion, and their helper functions.

void rotate(RBTree* tree, Node* node, NEBR dir) {
	NEBR opp_dir = !dir;
	Node* up_ch = node->nebr[opp_dir];

	node->nebr[opp_dir] = up_ch->nebr[dir];
	if (up_ch->nebr[dir] != tree->nil)
		up_ch->nebr[dir]->nebr[PA] = node;

	up_ch->nebr[PA] = node->nebr[PA];
	if (node->nebr[PA] == tree->nil)
		tree->root = up_ch;
	else if (node == node->nebr[PA]->nebr[dir])
		node->nebr[PA]->nebr[dir] = up_ch;
	else
		node->nebr[PA]->nebr[opp_dir] = up_ch;

	up_ch->nebr[dir] = node;
	node->nebr[PA] = up_ch;
}

void insert_fixup(RBTree* tree, Node* ch) {
	while (ch->nebr[PA]->color == R) {
		Node* pa = ch->nebr[PA];
		Node* gp = pa->nebr[PA];

		NEBR dir_ch = (ch == pa->nebr[LC]) ? LC : RC;
		NEBR dir_pa = (pa == gp->nebr[LC]) ? LC : RC;
		
		Node* uc = gp->nebr[!dir_pa];

		if (uc->color == R) {
			pa->color = B;
			uc->color = B;
			gp->color = R;
			ch = gp;
			continue;
		}
		
		if (dir_ch != dir_pa) {
			rotate(tree, pa, dir_pa);
			ch = pa;
			pa = ch->nebr[PA];
		}

		pa->color = B;
		gp->color = R;
        rotate(tree, gp, !dir_pa);
	}
	tree->root->color = B;
}

int RBT_insert(RBTree* tree, const void* ele) {
	Node* new_node = (Node*)malloc(sizeof(Node));
	if (!new_node) return -1;

	new_node->ele = malloc(tree->ele_size);
	if (!new_node->ele) {
		free(new_node);
		return -1;
	}

	memcpy(new_node->ele, ele, tree->ele_size);
	new_node->color = R;
	new_node->nebr[LC] = tree->nil;
	new_node->nebr[RC] = tree->nil;

	Node* curr = tree->root;
	Node* pa = tree->nil;
	while (curr != tree->nil) {
		pa = curr;
		if (tree->cmp(new_node->ele, curr->ele) < 0)
			curr = curr->nebr[LC];
		else
			curr = curr->nebr[RC];
	}

	new_node->nebr[PA] = pa;
	if (pa == tree->nil)
		tree->root = new_node;
	else if (tree->cmp(new_node->ele, pa->ele) < 0)
		pa->nebr[LC] = new_node;
	else
		pa->nebr[RC] = new_node;

	insert_fixup(tree, new_node);
	return 0;
}

void delete_fixup(RBTree* tree, Node* ch, Node* pa) {
    while (ch != tree->root && ch->color == B) {
		NEBR dir_ch = (ch == pa->nebr[LC]) ? LC : RC;
		NEBR dir_si = !dir_ch;

		Node* si = pa->nebr[dir_si];

		if (si->color == R) {
			si->color = B;
			pa->color = R;
			rotate(tree, pa, dir_ch);
			si = pa->nebr[dir_si];
		}

		if (si->nebr[LC]->color == B && si->nebr[RC]->color == B) {
			si->color = R;
			ch = pa;
			pa = ch->nebr[PA];
			continue;
		}

		if (si->nebr[dir_si]->color == B) {
			si->nebr[!dir_si]->color = B;
			si->color = R;
			rotate(tree, si, dir_si);
			si = pa->nebr[dir_si];
		}

		si->color = pa->color;
		pa->color = B;
		si->nebr[dir_si]->color = B;
		rotate(tree, pa, dir_ch);
		ch = tree->root;
	}
	ch->color = B;
}

int RBT_delete(RBTree* tree, const void* ele) {
	Node* pa = tree->root;
	while (pa != tree->nil) {
		int cmp_res = tree->cmp(ele, pa->ele);
		if (cmp_res == 0)
			break;
		else if (cmp_res < 0)
			pa = pa->nebr[LC];
		else
			pa = pa->nebr[RC];
	}
    if (pa == tree->nil) return -1;

	if (pa->nebr[LC] != tree->nil && pa->nebr[RC] != tree->nil) {
        Node* succ = pa->nebr[RC];
		while (succ->nebr[LC] != tree->nil)
			succ = succ->nebr[LC];
		void* temp_ele = pa->ele;
		pa->ele = succ->ele;
		succ->ele = temp_ele;
		pa = succ;
	}

	Node* ch;
	Node* gp = pa->nebr[PA];

	if (pa->nebr[LC] != tree->nil) {
		ch = pa->nebr[LC];
	}
	else {
		ch = pa->nebr[RC];
	}

	ch->nebr[PA] = gp;
	if (gp == tree->nil) {
		tree->root = ch;
	}
	else if (pa == gp->nebr[LC]) {
		gp->nebr[LC] = ch;
	}
	else {
		gp->nebr[RC] = ch;
	}

	if (pa->color == B) {
		delete_fixup(tree, ch, gp);
	}

    tree->free_ele(pa->ele);
    free(pa);
    return 0;
}
