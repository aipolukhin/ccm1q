/* 004747d8. Print one block's predecessors, wrapping after ten entries. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
int __cdecl print_block_predecessor_row(const SdsSourceFlowBlockCandidate *, FILE *) __asm__("FUN_004747d8");

int __cdecl print_block_predecessor_row(const SdsSourceFlowBlockCandidate *block, FILE *stream)
{
    const SdsSourceNeighborChunkCandidate *chunk = block->neighbor_chunks_60;
    if (!chunk)
        return lib_fprintf(stream, "Block %4u = none\n", block->relation_index_3c);

    unsigned int emitted = 0;
    for (; chunk; chunk = chunk->next) {
        const unsigned char *start = (const unsigned char *)chunk
            + __builtin_offsetof(SdsSourceNeighborChunkCandidate, first_neighbor_08);
        for (unsigned int i = 0; i < chunk->count; ++i) {
            const SdsSourceFlowBlockCandidate *neighbor;
            __builtin_memcpy(&neighbor, start + i * sizeof(neighbor), sizeof(neighbor));
            if (emitted == 0)
                lib_fprintf(stream, "Block %4u = ", block->relation_index_3c);
            else if (emitted % 10 == 0)
                lib_fprintf(stream, "\n             ");
            else
                lib_fprintf(stream, ",  ");
            lib_fprintf(stream, "%4u", neighbor->relation_index_3c);
            ++emitted;
        }
    }
    return lib_fprintf(stream, "\n");
}
