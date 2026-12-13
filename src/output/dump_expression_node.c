/* Print a side-expression tree to the debug stream and flush it. */
#include "compiler_abi.h"
extern FILE *__cdecl side_expression(int, int, FILE *);
extern int __cdecl lib_fflush(FILE *);
extern FILE debug_output_file;
int __cdecl dump_expression_node(int node);

int __cdecl dump_expression_node(int node)
{
    side_expression(node, 0, &debug_output_file);
    return lib_fflush(&debug_output_file);
}
