/* Print a side-expression tree to the debug stream and flush it. */
#include "compiler_abi.h"
#include "expression_listing.h"

int lib_fflush(FILE *);
extern FILE debug_output_file;
int dump_expression_node(const SdsExpression *node)
{
    side_expression(node, 0, &debug_output_file);
    return lib_fflush(&debug_output_file);
}
