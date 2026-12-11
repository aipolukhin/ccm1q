/* 004746fe. Print a loop block index and its e and t membership markers. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
int __cdecl print_loop_block(FILE *, const SdsSourceFlowBlockCandidate *, char) __asm__("FUN_004746fe");

int __cdecl print_loop_block(FILE *stream, const SdsSourceFlowBlockCandidate *block, char flags)
{
    return lib_fprintf(stream, "\t%4u%c%c", block->relation_index_3c,
                       flags & 2 ? 'e' : ' ', flags & 1 ? 't' : ' ');
}
