/* Print the current block chain to the default debug stream. */
#include "compiler_abi.h"
#include "flow_blocks.h"

extern FILE debug_output_file;

int dump_blocks(const SdsSourceFlowBlock *first_block)
{
    return dump_blocks_to_stream(&debug_output_file, first_block);
}
