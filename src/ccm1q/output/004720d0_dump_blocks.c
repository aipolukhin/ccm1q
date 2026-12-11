/* 004720d0. Print the current block chain to the default debug stream. */
#include "ccm1q_raw.h"
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern int __cdecl dump_blocks_to_stream(FILE *, const SdsCompilerBlockCandidate *) __asm__("FUN_004720f0");
int __cdecl dump_blocks(const SdsCompilerBlockCandidate *) __asm__("FUN_004720d0");

int __cdecl dump_blocks(const SdsCompilerBlockCandidate *first_block)
{
    return dump_blocks_to_stream(&debug_output_file, first_block);
}
