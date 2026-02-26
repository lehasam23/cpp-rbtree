#include "utils.h"

int main(int argc, char **argv)
{
	if (argc != 3)
	{
		fputs("Exactly 2 arguments are required.\n", stderr);
		return 1;
	}
	Context ctx = { 0 };
	RBTree *tree = read_input(argv[1], &ctx);
	if (!tree)
	{
		return release_context(&ctx, ctx.error_code);
	}

	if (write_output(argv[2], tree, &ctx))
	{
		return release_context(&ctx, ctx.error_code);
	}
	return release_context(&ctx, SUCCESS);
}
