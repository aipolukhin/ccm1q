/* Print one block's predecessors, wrapping after ten entries. */
#include "compiler_abi.h"
extern int lib_fprintf(FILE *, const char *, ...);
int __cdecl print_block_predecessor_row(const SdsSourceFlowBlock *, FILE *);

int __cdecl print_block_predecessor_row(const SdsSourceFlowBlock *block, FILE *stream)
{
    const SdsSourceNeighborChunk *chunk = block->neighbor_chunks;
    if (!chunk)
        return lib_fprintf(stream, "Block %4u = none\n", block->dominator_index);

    unsigned int emitted = 0;
    for (; chunk; chunk = chunk->next) {
        const unsigned char *start = (const unsigned char *)chunk
            + __builtin_offsetof(SdsSourceNeighborChunk, first_neighbor);
        for (unsigned int i = 0; i < chunk->count; ++i) {
            const SdsSourceFlowBlock *neighbor;
            __builtin_memcpy(&neighbor, start + i * sizeof(neighbor), sizeof(neighbor));
            if (emitted == 0)
                lib_fprintf(stream, "Block %4u = ", block->dominator_index);
            else if (emitted % 10 == 0)
                lib_fprintf(stream, "\n             ");
            else
                lib_fprintf(stream, ",  ");
            lib_fprintf(stream, "%4u", neighbor->dominator_index);
            ++emitted;
        }
    }
    return lib_fprintf(stream, "\n");
}
