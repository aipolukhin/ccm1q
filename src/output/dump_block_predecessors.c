/* Print the predecessor list of every block in graph order. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern int __cdecl print_block_predecessor_row(const SdsSourceFlowBlock *, FILE *);
extern FILE debug_output_file;
int __cdecl dump_block_predecessors(const SdsSourceFlowBlock *);

int __cdecl dump_block_predecessors(const SdsSourceFlowBlock *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n******************\nBlock Predecessors\n******************\n");
    for (const SdsSourceFlowBlock *block = first_block; block; block = block->next)
        print_block_predecessor_row(block, stream);
    return lib_fprintf(stream, "\n");
}
