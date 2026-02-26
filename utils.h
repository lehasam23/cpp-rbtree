#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>
struct RBTree;
typedef struct RBTree RBTree;
typedef enum
{
	SUCCESS,
	ERROR_CANNOT_OPEN_FILE,
	ERROR_DATA_INVALID,
	ERROR_OUT_OF_MEMORY,
	ERROR_WRITING_TO_FILE,
	ERROR_READING_FILE
} ErrorCode;

typedef struct Context
{
	ErrorCode error_code;
	FILE *fin;
	FILE *fout;
	RBTree *tree;
} Context;

RBTree *read_input(const char *input_file, Context *context);
int write_output(const char *output_file, const RBTree *tree, Context *context);
int release_context(const Context *ctx, ErrorCode err_code);
#endif
