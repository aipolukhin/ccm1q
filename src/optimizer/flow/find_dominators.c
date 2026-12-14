#include "compiler_abi.h"
#include "ir_action_codes.h"

int block_ordinal(int);
extern unsigned int block_set_bits;
unsigned int padded_size_b(int);
extern int block_ordinal_count;
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void bv_and(unsigned int *, int *);
int bv_cmp(const SdsBitmapChunk *first, const SdsBitmapChunk *second);
int free_bitmap(SdsBitmapChunk *bitmap);

int find_dominators(unsigned int *first_block)
{
  SdsSourceFlowBlock *first = (SdsSourceFlowBlock *)first_block;
  for (SdsSourceFlowBlock *block = first; block; block = block->next)
    block->dominator_index = block_ordinal((int)block);

  block_set_bits = padded_size_b(block_ordinal_count);
  for (SdsSourceFlowBlock *block = first; block; block = block->next) {
    block->dominator_depth = 0;
    if (block->neighbor_chunks && (block->flags & SDS_BLOCK_REACHABLE)) {
      if (block->flags & SDS_BLOCK_PRESERVED_REACHABILITY_ROOT) {
        block->dominators = bv_new(block_set_bits, 0);
        bv_set(block->dominators, block->dominator_index, 1);
        bv_set(block->dominators, first->dominator_index, 1);
      } else {
        block->dominators = bv_new(block_set_bits, 1);
      }
    } else {
      block->dominators = bv_new(block_set_bits, 0);
      bv_set(block->dominators, block->dominator_index, 1);
    }
  }

  SdsBitmapChunk *previous_set = bv_new(block_set_bits, 0);
  int changed;
  do {
    changed = 0;
    for (SdsSourceFlowBlock *block = first; block; block = block->next) {
      if (!block->neighbor_chunks || !(block->flags & SDS_BLOCK_REACHABLE))
        continue;

      SdsBitmapChunk *dominators = block->dominators;
      if (!changed)
        bv_cpy(previous_set, dominators);
      for (const SdsSourceNeighborChunk *chunk = block->neighbor_chunks; chunk; chunk = chunk->next) {
        for (unsigned int index = 0; index < chunk->count; ++index)
          bv_and((unsigned int *)dominators, (int *)chunk->neighbors[index]->dominators);
      }
      bv_set(dominators, block->dominator_index, 1);
      if (!changed)
        changed = bv_cmp(previous_set, dominators);
    }
  } while (changed);

  return free_bitmap(previous_set);
}
