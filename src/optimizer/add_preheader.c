/* Insert a unique entry block before the loop header, redirect the
 * incoming edges from outside the loop and splice the dominator links. */
#include "compiler_abi.h"
#include "options_file.h"
#include "dominator_links.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

int new_block(void);
int lib_printf(const char *const Format, ...);
extern char str_not_adding_preheader_to_very_fir[];
int ccm_template_error(char *Source);
extern char str_add_preheader_1[];
int list_contains(unsigned int *, int);
void sub_pred(int, int);
void add_predecessor(int, int);
int add_predecessors(int, int);
int rpl_succ(int, int, int);
extern char str_add_preheader_2[];
extern unsigned int block_set_bits;
extern int block_ordinal_count;
int block_ordinal(int);
SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
void bv_cpy(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern SdsSourceFlowBlock *dominator_root_head;
extern char str_add_preheader[];
void mark_tree_bit(int, unsigned int bit_index);
extern unsigned int definition_set_bits;
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int membership_set_bits;
unsigned int *add_member(int, int, char);
int add_preheader(SdsSourceFlowBlock *first_block, SdsLoopRecord *loop)
{
  SdsSourceFlowBlock *preheader = (SdsSourceFlowBlock *)new_block();
  preheader->statement_tail = preheader->last_action->source_statement;
  preheader->first_statement = preheader->statement_tail;

  SdsSourceFlowBlock *header = loop->entry_block;
  if (header == first_block) {
    if (compiler_options.dump_function_passes)
      lib_printf(str_not_adding_preheader_to_very_fir);
    return 0;
  }

  SdsSourceFlowBlock *previous = first_block;
  while (previous && previous->next != header)
    previous = previous->next;
  if (!previous)
    ccm_template_error(str_add_preheader_1);

  if ((header->flags & SDS_BLOCK_NO_FALL_THROUGH_ENTRY)
      && list_contains((unsigned int *)loop, (int)previous)) {
    SdsSourceFlowBlock *jump_from = 0;
    for (SdsSourceNeighborChunk *chunk = header->neighbor_chunks;
         !jump_from && chunk; chunk = chunk->next) {
      for (unsigned int index = 0; !jump_from && index < chunk->count; ++index) {
        SdsSourceFlowBlock *predecessor = chunk->neighbors[index];
        if (!list_contains((unsigned int *)loop, (int)predecessor)
            && (predecessor->branch_kind == SDS_BRANCH_JUMP
                || (predecessor->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION
                    && list_contains((unsigned int *)loop, (int)predecessor->next)))) {
          jump_from = predecessor;
          preheader->next = predecessor->next;
          predecessor->next = preheader;
          predecessor->branch_kind = SDS_BRANCH_FALL_THROUGH;
          preheader->branch_kind = SDS_BRANCH_JUMP;
          preheader->branch_target = header;
          chunk->neighbors[index] = predecessor;
        }
      }
    }
    if (!jump_from)
      return 0;
  } else {
    previous->next = preheader;
    preheader->next = header;
  }

  preheader->flags = header->flags | SDS_BLOCK_NO_FALL_THROUGH_ENTRY;
  for (SdsSourceNeighborChunk *chunk = header->neighbor_chunks; chunk; chunk = chunk->next) {
    unsigned int index = 0;
    while (index < chunk->count) {
      SdsSourceFlowBlock *predecessor = chunk->neighbors[index];
      if (list_contains((unsigned int *)loop, (int)predecessor)) {
        ++index;
      } else {
        /* Removing the edge moves another predecessor into this slot. */
        sub_pred((int)header, (int)predecessor);
        add_predecessor((int)preheader, (int)predecessor);
        if (rpl_succ((int)predecessor, (int)header, (int)preheader)) {
          add_predecessors((int)header, -1);
          add_predecessors((int)preheader, 1);
        }
      }
    }
  }
  add_predecessor((int)header, (int)preheader);

  if (block_set_bits <= block_ordinal_count)
    ccm_template_error(str_add_preheader_2);
  preheader->dominator_index = block_ordinal((int)preheader);
  preheader->depth_first_order = header->depth_first_order;
  preheader->next_in_reverse_flow_order = header->next_in_reverse_flow_order;
  header->next_in_reverse_flow_order = preheader;
  preheader->next_in_flow_order = header;
  if (preheader->next_in_reverse_flow_order)
    preheader->next_in_reverse_flow_order->next_in_flow_order = preheader;

  preheader->dominators = bv_new(block_set_bits, 0);
  bv_cpy(preheader->dominators, header->dominators);
  bv_set(preheader->dominators, header->dominator_index, 0);
  SdsSourceFlowBlock *parent = header->immediate_dominator;
  preheader->immediate_dominator = parent;
  preheader->first_dominator_child = header;
  preheader->next_dominator_sibling = header->next_dominator_sibling;
  header->immediate_dominator = preheader;
  header->next_dominator_sibling = 0;

  SdsSourceFlowBlock **tree_link = parent ? &parent->first_dominator_child : &dominator_root_head;
  if (*tree_link == header) {
    *tree_link = preheader;
  } else {
    SdsSourceFlowBlock *sibling = *tree_link;
    while (sibling && sibling->next_dominator_sibling != header)
      sibling = sibling->next_dominator_sibling;
    if (!sibling)
      ccm_template_error(str_add_preheader);
    sibling->next_dominator_sibling = preheader;
  }

  preheader->dominator_depth = header->dominator_depth - 1;
  mark_tree_bit((int)preheader, preheader->dominator_index);
  preheader->reaching_definitions_in = bv_new(definition_set_bits, 0);
  preheader->generated_definitions = bv_new(definition_set_bits, 0);
  preheader->killed_definitions = bv_new(definition_set_bits, 0);
  preheader->reaching_definitions_out = bv_new(definition_set_bits, 0);

  SdsBitmapChunk *definitions_in = preheader->reaching_definitions_in;
  for (const SdsSourceNeighborChunk *chunk = preheader->neighbor_chunks; chunk; chunk = chunk->next) {
    for (unsigned int index = 0; index < chunk->count; ++index)
      bv_or(definitions_in, chunk->neighbors[index]->reaching_definitions_out);
  }
  bv_cpy(preheader->reaching_definitions_out, definitions_in);

  SdsSourceStatement *statement = preheader->first_statement;
  statement->reaching_definitions_in = bv_new(definition_set_bits, 0);
  statement->generated_definitions = bv_new(definition_set_bits, 0);
  statement->killed_definitions = bv_new(definition_set_bits, 0);
  statement->reaching_definitions_out = bv_new(definition_set_bits, 0);
  bv_cpy(statement->reaching_definitions_in, definitions_in);
  bv_cpy(statement->reaching_definitions_out, definitions_in);

  preheader->live_in = bv_new(membership_set_bits, 0);
  preheader->live_gen = bv_new(membership_set_bits, 0);
  preheader->live_kill = bv_new(membership_set_bits, 0);
  preheader->live_out = bv_new(membership_set_bits, 0);
  bv_cpy(preheader->live_in, header->live_in);
  bv_cpy(preheader->live_out, preheader->live_in);

  statement = preheader->first_statement;
  statement->live_in = bv_new(membership_set_bits, 0);
  statement->live_gen = bv_new(membership_set_bits, 0);
  statement->live_kill = bv_new(membership_set_bits, 0);
  statement->live_out = bv_new(membership_set_bits, 0);
  bv_cpy(statement->live_in, preheader->live_in);
  bv_cpy(statement->live_out, preheader->live_in);

  SdsLoopRecord *outer_loop = loop->parent;
  preheader->loop_membership = (SdsLoopMembership *)outer_loop;
  if (outer_loop)
    preheader->weight_or_dominator_rank = outer_loop->pending_count;
  for (; outer_loop; outer_loop = outer_loop->parent) {
    if (header == outer_loop->entry_block) {
      add_member((int)outer_loop, (int)header, outer_loop->entry_flags);
      outer_loop->entry_block = preheader;
      outer_loop->entry_flags = 0;
    } else {
      add_member((int)outer_loop, (int)preheader, 0);
    }
  }
  return (int)preheader;
}
