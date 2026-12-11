/* 00474749. Print the predecessor list of every block in graph order. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl print_block_predecessor_row(const SdsSourceFlowBlockCandidate *, FILE *) __asm__("FUN_004747d8");
extern FILE debug_output_file __asm__("DAT_004b60a0");
int __cdecl dump_block_predecessors(const SdsSourceFlowBlockCandidate *) __asm__("FUN_00474749");

int __cdecl dump_block_predecessors(const SdsSourceFlowBlockCandidate *first_block)
{
    FILE *stream = &debug_output_file;
    lib_fprintf(stream, "\n******************\nBlock Predecessors\n******************\n");
    for (const SdsSourceFlowBlockCandidate *block = first_block; block; block = block->next)
        print_block_predecessor_row(block, stream);
    return lib_fprintf(stream, "\n");
}
