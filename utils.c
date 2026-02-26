#include "utils.h"

#include "RBTree.h"
#include <graphviz/cgraph.h>

RBTree *read_input(const char *input_file, Context *context)
{
	context->fin = fopen(input_file, "r");
	if (!context->fin)
	{
		context->error_code = ERROR_CANNOT_OPEN_FILE;
		return NULL;
	}
	Agraph_t *g = agread(context->fin, NULL);
	fclose(context->fin);
	context->fin = NULL;
	if (!g || agerrors() >= AGERR)
	{
		agerr(AGERR, "Error reading file\n");
		agreseterrors();
		context->error_code = ERROR_DATA_INVALID;
		return NULL;
	}

	RBTree *tree = rbtree_create();
	if (!tree)
	{
		context->error_code = ERROR_OUT_OF_MEMORY;
		agclose(g);
		return NULL;
	}
	context->tree = tree;
	for (Agnode_t *n = agfstnode(g); n; n = agnxtnode(g, n))
	{
		char *name = agnameof(n);
		int value;
		if (sscanf(name, "%d", &value) != 1)
		{
			agclose(g);
			context->error_code = ERROR_DATA_INVALID;
			return NULL;
		}
		if (rbtree_insert(tree, value) == NULL)
		{
			agclose(g);
			context->error_code = ERROR_DATA_INVALID;
			return NULL;
		}
	}
	agclose(g);
	agreseterrors();
	context->error_code = SUCCESS;
	return tree;
}

static Agnode_t *create_graph_node(Agraph_t *g, int key, Context *context)
{
	char name[32];
	int len = snprintf(name, sizeof(name), "%d", key);
	if (len < 0 || len >= sizeof(name))
	{
		context->error_code = ERROR_DATA_INVALID;
		return NULL;
	}
	Agnode_t *node = agnode(g, name, 1);
	if (!node || agerrors() >= AGERR)
	{
		agerr(AGERR, "Error creating graph node: %s\n", name);
		agreseterrors();
		context->error_code = ERROR_DATA_INVALID;
		return NULL;
	}
	return node;
}

static void process_child_node(Agraph_t *g, Agnode_t *parent_node, RBNode *child_node, Context *context);

static Agnode_t *node_write(Agraph_t *g, RBNode *node, Context *context)
{
	if (!node)
	{
		return NULL;
	}

	Agnode_t *g_node = create_graph_node(g, node->key, context);
	if (!g_node)
	{
		return NULL;
	}
	agsafeset(g_node, "color", node->color == RED ? "red" : "black", "");
	process_child_node(g, g_node, node->left, context);
	process_child_node(g, g_node, node->right, context);
	return g_node;
}

static void process_child_node(Agraph_t *g, Agnode_t *parent_node, RBNode *child_node, Context *context)
{
	if (!child_node)
	{
		return;
	}
	Agnode_t *child = node_write(g, child_node, context);
	if (child)
	{
		agedge(g, parent_node, child, "", 1);
	}
}

int write_output(const char *output_file, const RBTree *tree, Context *context)
{
	context->fout = fopen(output_file, "w");
	if (!context->fout)
	{
		context->error_code = ERROR_WRITING_TO_FILE;
		return 1;
	}
	Agraph_t *g = agopen("g", Agdirected, NULL);
	if (!g || agerrors() >= AGERR)
	{
		agerr(AGERR, "Error creating graph\n");
		agreseterrors();
		context->error_code = ERROR_WRITING_TO_FILE;
		return 1;
	}
	if (tree && tree->root)
	{
		node_write(g, tree->root, context);
		if (context->error_code != SUCCESS)
		{
			agclose(g);
			return 1;
		}
	}
	if (agwrite(g, context->fout) != 0 || agerrors() >= AGERR)
	{
		agerr(AGERR, "Error writing graph to file\n");
		agreseterrors();
		context->error_code = ERROR_WRITING_TO_FILE;
		agclose(g);
		return 1;
	}
	agclose(g);
	agreseterrors();
	context->error_code = SUCCESS;
	return 0;
}

static const char *error_message_table
	[] = { [SUCCESS] = "", [ERROR_CANNOT_OPEN_FILE] = "Cannot open file", [ERROR_DATA_INVALID] = "Invalid data", [ERROR_OUT_OF_MEMORY] = "Out of memory", [ERROR_WRITING_TO_FILE] = "Writing to file", [ERROR_READING_FILE] = "Reading file error" };

int release_context(const Context *ctx, const ErrorCode err_code)
{
	if (ctx->fin)
		fclose(ctx->fin);
	if (ctx->fout)
		fclose(ctx->fout);
	if (ctx->tree)
		rbtree_free(ctx->tree);
	if (err_code)
		fprintf(stderr, "%s\n", error_message_table[err_code]);
	return err_code != SUCCESS ? 1 : 0;
}
