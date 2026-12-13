/* Print the current block chain to the default debug stream. */
#include "compiler_abi.h"
extern FILE debug_output_file;
extern int __cdecl dump_blocks_to_stream(FILE *, const SdsBasicBlock *);
int __cdecl dump_blocks(const SdsBasicBlock *);

int __cdecl dump_blocks(const SdsBasicBlock *first_block)
{
    return dump_blocks_to_stream(&debug_output_file, first_block);
}
