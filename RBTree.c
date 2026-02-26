#include "RBTree.h"

#include <stdlib.h>

static RBNode *create_node(int key)
{
	RBNode *node = malloc(sizeof(RBNode));
	if (!node)
	{
		return NULL;
	}
	node->key = key;
	node->color = RED;
	node->left = NULL;
	node->right = NULL;
	node->parent = NULL;
	return node;
}

static void rotate(RBTree *tree, RBNode *x, RBNode *y, RBNode **child_one, RBNode **child_two)
{
	*child_one = *child_two;
	if (*child_two != NULL)
		(*child_two)->parent = x;

	y->parent = x->parent;
	if (x->parent != NULL)
	{
		if (x == x->parent->left)
			x->parent->left = y;
		else
			x->parent->right = y;
	}
	else
	{
		tree->root = y;
	}
	*child_two = x;
	x->parent = y;
}

static void left_rotate(RBTree *tree, RBNode *x)
{
	RBNode *y = x->right;
	rotate(tree, x, y, &x->right, &y->left);
}

static void right_rotate(RBTree *tree, RBNode *x)
{
	RBNode *y = x->left;
	rotate(tree, x, y, &x->left, &y->right);
}

static void
	fix_red_black_violation(RBTree *tree, RBNode **z, RBNode *uncle, void (*first_rotate)(RBTree *, RBNode *), void (*second_rotate)(RBTree *, RBNode *))
{
	if (uncle && uncle->color == RED)
	{
		(*z)->parent->color = BLACK;
		uncle->color = BLACK;
		(*z)->parent->parent->color = RED;
		*z = (*z)->parent->parent;
	}
	else
	{
		RBNode *parent = (*z)->parent;
		RBNode *grandparent = parent->parent;
		if ((uncle == grandparent->left && (*z) == parent->left) || (uncle == grandparent->right && (*z) == parent->right))
		{
			*z = parent;
			first_rotate(tree, *z);
		}
		(*z)->parent->color = BLACK;
		grandparent->color = RED;
		second_rotate(tree, grandparent);
	}
}

static void insert_fixup(RBTree *tree, RBNode *z)
{
	while (z->parent && z->parent->color == RED)
	{
		RBNode *grandparent = z->parent->parent;
		if (z->parent == grandparent->left)
		{
			fix_red_black_violation(tree, &z, grandparent->right, left_rotate, right_rotate);
		}
		else
		{
			fix_red_black_violation(tree, &z, grandparent->left, right_rotate, left_rotate);
		}
	}
	tree->root->color = BLACK;
}

RBTree *rbtree_create()
{
	RBTree *tree = malloc(sizeof(RBTree));
	if (!tree)
		return NULL;
	tree->root = NULL;
	return tree;
}

RBNode *rbtree_insert(RBTree *tree, int key)
{
	if (!tree)
	{
		return NULL;
	}
	RBNode *current = tree->root;
	RBNode *parent = NULL;
	while (current != NULL)
	{
		if (key == current->key)
		{
			return NULL;
		}
		parent = current;
		current = key < current->key ? current->left : current->right;
	}
	RBNode *x = create_node(key);
	if (x == NULL)
	{
		return NULL;
	}
	x->parent = parent;
	if (parent != NULL)
	{
		if (key < parent->key)
		{
			parent->left = x;
		}
		else
		{
			parent->right = x;
		}
	}
	else
	{
		tree->root = x;
	}
	insert_fixup(tree, x);
	return x;
}

static void free_node(RBNode *node)
{
	if (!node)
		return;
	free_node(node->left);
	free_node(node->right);
	free(node);
}

void rbtree_free(RBTree *tree)
{
	if (!tree)
		return;
	free_node(tree->root);
	free(tree);
}
