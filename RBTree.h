#ifndef RBTREE_H
#define RBTREE_H

typedef enum
{
	RED,
	BLACK
} Color;
typedef struct RBNode
{
	int key;
	Color color;
	struct RBNode *left, *right, *parent;
} RBNode;
typedef struct RBTree
{
	RBNode *root;
} RBTree;
RBTree *rbtree_create();
RBNode *rbtree_insert(RBTree *tree, int key);
void rbtree_free(RBTree *tree);

#endif
