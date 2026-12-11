/* 004712b0. Print a side-expression tree to the debug stream and flush it. */
#include "ccm1q_raw.h"
extern FILE *__cdecl side_expression(int, int, FILE *) __asm__("FUN_00471b9b");
extern int __cdecl lib_fflush(FILE *) __asm__("_fflush");
extern FILE debug_output_file __asm__("DAT_004b60a0");
int __cdecl dump_expression_node(int node) __asm__("FUN_004712b0");

int __cdecl dump_expression_node(int node)
{
    side_expression(node, 0, &debug_output_file);
    return lib_fflush(&debug_output_file);
}
