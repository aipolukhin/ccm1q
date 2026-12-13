/* Print a loop block index and its e and t membership markers. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
int __cdecl print_loop_block(FILE *, const SdsSourceFlowBlock *, char);

int __cdecl print_loop_block(FILE *stream, const SdsSourceFlowBlock *block, char flags)
{
    return lib_fprintf(stream, "\t%4u%c%c", block->dominator_index,
                       flags & 2 ? 'e' : ' ', flags & 1 ? 't' : ' ');
}
