/* Match an operand against an ordered rule list and keep the selected rule's packed
 * score. */
/* Match the operand against the instruction rules.
 * Rule order, short-circuit order, signed opcode reads, packed low/high scores,
 * unknown snapshot words and recursive operand swapping are preserved.
 */
#include "ccm_matcher_views.h"
#include "instruction_rules.h"
extern int backend_context_register_mask;
extern int backend_blocked_register_mask;
extern int backend_auxiliary_node_bits;
extern int backend_pending_node_bits;
extern int backend_pending_rule_bits;
extern int backend_operand_mask;
extern int backend_pending_score_bits;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl backend_query_type_selector(SdsTypeHeader *type_header);
extern char *__cdecl lib_strchr(const char *Str, int type_selector);
extern unsigned int backend_register_masks[24];
extern unsigned int ccm_busy_register_mask;
extern int __cdecl ccm_count_tree_nodes(SdsExpression *node);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern int __cdecl ccm_frame_offset_fit_allowed(int);
extern int __cdecl chkcon(int, int, SdsTypeHeader *);
extern unsigned int __cdecl backend_expand_rule_template(SdsInstructionRule *record, SdsExpression *node, unsigned int excluded_mask, char *left_buffer, char *right_buffer);
extern char *backend_operand_text;
extern char ccm_output_storage;
extern unsigned int backend_operand_header_words[2];
extern int __cdecl ccm_header_is_floating(unsigned char *);
extern int __cdecl chkfcon(unsigned int *, int);
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_modes[];
extern int backend_auxiliary_rule_bits;
extern int backend_auxiliary_operand_mask;
extern int backend_auxiliary_score_bits;
extern char *__cdecl backend_save_operand_text(char *Source);
extern void __cdecl backend_release_operand_text(int);
extern SdsTypeHeader ccm_left_header;
extern SdsTypeHeader ccm_right_header;
int __cdecl backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int flags);

int __cdecl backend_match_operand_rule_list(
        SdsInstructionRule **records,
        SdsExpression *node,
        unsigned int operand_mask,
        int wanted_register,
        unsigned int flags)
{
  int operand_measure;
  SdsDerivationEntry *left_derivation_word;
  SdsDerivationEntry *right_derivation_word;
  int left_matched;
  int old_register_available;
  int new_register_available;
  char *left_buffer;
  int operand_type_class;
  int type_selector;
  unsigned int excluded_register_mask;
  unsigned int candidate_register_mask;
  int left_operand_mask;
  backend_match_state32 best_match;
  int right_operand_mask;
  int operands_swapped;
  backend_match_state32 saved_match;
  unsigned int consider_auxiliary_operand;
  int candidate_high_score;
  SdsInstructionRule **next_rule;
  SdsTypeHeader right_type;
  int matched_result;
  char *right_buffer;
  SdsTypeHeader left_type;
  SdsExpression *swapped_node;
  SdsDerivationEntry *register_carrier;
  SdsInstructionRule *record;
  int candidate_opcode;
  SdsDerivationEntry *left_carrier;
  int operand_type_mask;
  int candidate_score;
  backend_node_snapshot48 node_snapshot;

  matched_result = 1;
  excluded_register_mask = backend_context_register_mask | operand_mask & ~backend_blocked_register_mask;
  consider_auxiliary_operand = flags & 2;
  if ( (flags & 2) != 0 )
  {
    backend_auxiliary_node_bits = 0;
    flags &= ~2u;
  }
  ccm_copy_bytes_forward(node_snapshot.headers, node, sizeof(node_snapshot.headers));
  /* Original clears only the three candidate words, not the full snapshot. */
  memset(&best_match.matched_node_address, 0, 12);
  best_match.operand_register_mask = 0;
  if ( !records )
  {
publish_unmatched_candidate:
    backend_pending_node_bits = best_match.matched_node_address;
    backend_pending_rule_bits = best_match.matched_rule_address;
    backend_operand_mask = best_match.operand_register_mask;
    backend_pending_score_bits = best_match.packed_score;
    return 0;
  }
  operand_type_class = backend_type_class(node_snapshot.headers);
  operand_type_mask = 1 << operand_type_class;
  if ( operand_type_class == 19 )
    type_selector = backend_query_type_selector(node_snapshot.headers);
  else
    type_selector = 0;
  next_rule = records;
  while ( 1 )
  {
    while ( 1 )
    {
      while ( 1 )
      {
        while ( 1 )
        {
          do
          {
try_next_rule:
            record = *next_rule++;
            if ( !record )
              goto publish_unmatched_candidate;
            candidate_opcode = BACKEND_NODE_OPCODE_SIGNED(node_snapshot.headers);
          }
          while ( (record->type_class_mask & operand_type_mask) == 0 || type_selector && !lib_strchr(type_selector_sets[record->size_set], type_selector) );
          if ( consider_auxiliary_operand || record->node_opcode != EXPR_REGISTER )
            break;
          register_carrier = (SdsDerivationEntry *)record->opcode_dependent_aux;
          candidate_register_mask = backend_register_masks[(unsigned int)register_carrier];
          left_carrier = BACKEND_LEFT_CARRIER(node_snapshot.headers);
          if ( (candidate_register_mask & excluded_register_mask) == 0
            && ((backend_blocked_register_mask & candidate_register_mask) == 0
             || candidate_opcode == EXPR_REGISTER && left_carrier == register_carrier) )
          {
            if ( candidate_opcode == EXPR_REGISTER && left_carrier == register_carrier )
              goto match_leaf_or_children;
            candidate_score = candidate_opcode == EXPR_REGISTER && left_carrier == (SdsDerivationEntry *)-1;
            if ( (SdsDerivationEntry *)wanted_register == register_carrier )
              ++candidate_score;
            if ( !best_match.matched_node_address
              || (new_register_available = (backend_register_masks[(unsigned int)register_carrier] & ccm_busy_register_mask) == 0,
                  old_register_available = (backend_register_masks[*(unsigned char *)(best_match.matched_rule_address + 6)] & ccm_busy_register_mask) == 0,
                  new_register_available > old_register_available)
              || new_register_available == old_register_available && CCM1Q_LOW_I16(best_match.packed_score) < candidate_score )
            {
              best_match.matched_node_address = node;
              best_match.matched_rule_address = record;
              best_match.operand_register_mask = candidate_register_mask;
              best_match.packed_score = (unsigned short)candidate_score;
            }
          }
        }
        if ( consider_auxiliary_operand || record->node_opcode != EXPR_NO_VALUE )
          break;
        if ( candidate_opcode == EXPR_NO_VALUE )
          goto match_leaf_or_children;
        candidate_score = 1;
        if ( !best_match.matched_node_address || CCM1Q_LOW_I16(best_match.packed_score) < candidate_score )
        {
          best_match.matched_node_address = node;
          best_match.matched_rule_address = record;
          best_match.operand_register_mask = 0;
          best_match.packed_score = (unsigned short)candidate_score;
        }
      }
      if ( record->node_opcode == SDS_RULE_DELEGATE )
      {
        candidate_opcode = SDS_RULE_DELEGATE;
        break;
      }
      if ( (char)record->node_opcode == candidate_opcode )
      {
        if ( candidate_opcode != EXPR_INDIRECTION
          || !record->opcode_dependent_aux
          || (operand_measure = ccm_count_tree_nodes(node), operand_measure >= record->opcode_dependent_aux) )
        {
          if ( candidate_opcode != EXPR_COMPARE && candidate_opcode != EXPR_COMPARE_REGISTER
            || ((int)BACKEND_THIRD_CARRIER(node_snapshot.headers) & 1) != 0
            || record->opcode_dependent_aux != 1 )
          {
            break;
          }
        }
      }
    }
match_leaf_or_children:
    if ( (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_LEAF) == 0 )
      break;
    switch ( candidate_opcode )
    {
      case EXPR_CONSTANT:
        if ( !ccm_header_is_integer(node_snapshot.headers) && !header_is_pointer(node_snapshot.headers) )
          goto test_floating_constant_constraint;
        if ( (node_snapshot.headers[1].kind_qualifiers & 8) != 0 )
        {
          if ( !ccm_frame_offset_fit_allowed(record->opcode_dependent_aux) )
            goto try_next_rule;
        }
        else if ( !chkcon(
                     (int)BACKEND_LEFT_CARRIER(node_snapshot.headers),
                     record->opcode_dependent_aux,
                     node_snapshot.headers) )
        {
          goto try_next_rule;
        }
test_floating_constant_constraint:
        if ( !ccm_header_is_floating(node_snapshot.headers)
          || chkfcon(&BACKEND_LEFT_CARRIER(node_snapshot.headers), record->opcode_dependent_aux) )
        {
expand_operand_template:
          backend_expand_rule_template(record, node, 0, 0, 0);
          backend_operand_text = &ccm_output_storage;
          backend_operand_mask = 0;
          *(SdsTypeHeader *)backend_operand_header_words = node_snapshot.headers[0];
          return matched_result;
        }
        break;
      case EXPR_REGISTER:
        if ( (candidate_register_mask & backend_context_register_mask) != 0 )
          goto try_next_rule;
        backend_operand_mask = candidate_register_mask;
        backend_expand_rule_template(record, node, 0, 0, 0);
        backend_operand_text = &ccm_output_storage;
        *(SdsTypeHeader *)backend_operand_header_words = node_snapshot.headers[0];
        return matched_result;
      case EXPR_SYMBOL:
      case EXPR_PC_RELATIVE_SYMBOL:
        goto expand_operand_template;
      case EXPR_NO_VALUE:
        backend_operand_mask = 0;
        ccm_output_storage = 0;
        backend_operand_text = &ccm_output_storage;
        *(SdsTypeHeader *)backend_operand_header_words = node_snapshot.headers[0];
        return matched_result;
      default:
        ccm1q_table_failure(str_modes, candidate_opcode);
        goto match_child_lists;
    }
  }
match_child_lists:
  /* Try children in original order, then only the enumerated commutative
   * opcodes may retry with swapped carriers. Nested calls share state. */
  for ( operands_swapped = 0; ; operands_swapped = 1 )
  {
    if ( candidate_opcode == SDS_RULE_DELEGATE )
      left_matched = backend_match_operand_rule_list(record->left_rule_list, node, operand_mask, wanted_register, flags);
    else
      left_matched = backend_match_operand_rule_list(
             record->left_rule_list,
             (SdsExpression *)BACKEND_LEFT_CARRIER(node_snapshot.headers),
             operand_mask,
             -1,
             flags);
    if ( !left_matched )
    {
      if ( candidate_opcode != EXPR_DECREMENT_IN_PLACE && candidate_opcode != EXPR_INCREMENT_IN_PLACE && backend_pending_node_bits )
      {
        candidate_high_score = (SdsDerivationEntry *)backend_pending_node_bits == BACKEND_LEFT_CARRIER(node_snapshot.headers)
           && (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
            ? 1
            : CCM1Q_HIGH_I16(backend_pending_score_bits);
        if ( (!candidate_high_score || (flags & 0x20) != 0 && *(unsigned char *)(backend_pending_node_bits + 10) != 14) && !best_match.matched_node_address
          || CCM1Q_LOW_I16(best_match.packed_score) < (short)backend_pending_score_bits )
        {
          ccm_copy_bytes_forward(&saved_match, &best_match, sizeof(saved_match));
          best_match.matched_node_address = backend_pending_node_bits;
          best_match.matched_rule_address = backend_pending_rule_bits;
          best_match.operand_register_mask = backend_operand_mask;
          CCM1Q_LOW_U16(best_match.packed_score) = backend_pending_score_bits;
          CCM1Q_HIGH_U16(best_match.packed_score) = candidate_high_score;
          if ( (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_BINARY) != 0 )
          {
            if ( backend_match_operand_rule_list(
                   record->right_rule_list,
                   (SdsExpression *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_snapshot.headers),
                   operand_mask | best_match.operand_register_mask,
                   -1,
                   flags) )
            {
              backend_auxiliary_node_bits = 0;
              best_match.operand_register_mask |= backend_operand_mask;
            }
            else if ( consider_auxiliary_operand && backend_pending_node_bits && (!backend_auxiliary_node_bits || (short)backend_auxiliary_score_bits < (short)backend_pending_score_bits) )
            {
              backend_auxiliary_node_bits = backend_pending_node_bits;
              backend_auxiliary_rule_bits = backend_pending_rule_bits;
              backend_auxiliary_operand_mask = backend_operand_mask;
              backend_auxiliary_score_bits = backend_pending_score_bits;
            }
            else
            {
              ccm_copy_bytes_forward(&best_match, &saved_match, sizeof(best_match));
            }
          }
        }
      }
      goto retry_swapped_operands;
    }
    left_buffer = backend_save_operand_text(backend_operand_text);
    left_operand_mask = backend_operand_mask;
    left_derivation_word = (SdsDerivationEntry *)backend_operand_header_words[1];
    *(unsigned int *)&left_type.kind_qualifiers = backend_operand_header_words[0];
    left_type.derivation_table = left_derivation_word;
    if ( (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_BINARY) == 0 )
      break;
    if ( backend_match_operand_rule_list(
           record->right_rule_list,
           (SdsExpression *)(ccm1q_u32)BACKEND_RIGHT_WORD(node_snapshot.headers),
           operand_mask | backend_operand_mask,
           -1,
           flags) )
    {
      right_buffer = backend_save_operand_text(backend_operand_text);
      right_operand_mask = backend_operand_mask;
      right_derivation_word = (SdsDerivationEntry *)backend_operand_header_words[1];
      *(unsigned int *)&right_type.kind_qualifiers = backend_operand_header_words[0];
      right_type.derivation_table = right_derivation_word;
      goto publish_matched_operands;
    }
    if ( candidate_opcode != EXPR_DECREMENT_IN_PLACE && candidate_opcode != EXPR_INCREMENT_IN_PLACE )
    {
      backend_release_operand_text((int)left_buffer);
      if ( backend_pending_node_bits )
      {
        if ( !best_match.matched_node_address || CCM1Q_LOW_I16(best_match.packed_score) < (short)backend_pending_score_bits )
        {
          backend_auxiliary_node_bits = 0;
          best_match.matched_node_address = backend_pending_node_bits;
          best_match.matched_rule_address = backend_pending_rule_bits;
          best_match.operand_register_mask = left_operand_mask | backend_operand_mask;
          best_match.packed_score = backend_pending_score_bits;
        }
      }
    }
retry_swapped_operands:
    if ( candidate_opcode == EXPR_ADD
      || candidate_opcode == EXPR_MULTIPLY
      || candidate_opcode == EXPR_MULTIPLY_BYTES
      || candidate_opcode == EXPR_MULTIPLY_WORDS
      || candidate_opcode == EXPR_BITWISE_AND
      || candidate_opcode == EXPR_BITWISE_OR
      || candidate_opcode == EXPR_BITWISE_XOR )
    {
      swapped_node = node;
      node->value_or_left = BACKEND_RIGHT_WORD(node_snapshot.headers);
      swapped_node->high_word_or_right = (unsigned int)BACKEND_LEFT_CARRIER(node_snapshot.headers);
      BACKEND_LEFT_CARRIER(node_snapshot.headers) = (SdsDerivationEntry *)swapped_node->value_or_left;
      BACKEND_RIGHT_WORD(node_snapshot.headers) = swapped_node->high_word_or_right;
      if ( !operands_swapped )
        continue;
    }
    goto try_next_rule;
  }
  right_buffer = 0;
  right_operand_mask = 0;
publish_matched_operands:
  /* Publish the exact captured headers/masks; no snapshot-wide zeroing. */
  ccm_left_header = left_type;
  ccm_right_header = right_type;
  backend_expand_rule_template(record, node, 0, left_buffer, right_buffer);
  backend_operand_text = &ccm_output_storage;
  backend_operand_mask = right_operand_mask | left_operand_mask;
  *(SdsTypeHeader *)backend_operand_header_words = node_snapshot.headers[0];
  backend_release_operand_text((int)left_buffer);
  if ( right_buffer )
    backend_release_operand_text((int)right_buffer);
  if ( operands_swapped )
  {
    swapped_node = node;
    node->value_or_left = BACKEND_RIGHT_WORD(node_snapshot.headers);
    swapped_node->high_word_or_right = (unsigned int)BACKEND_LEFT_CARRIER(node_snapshot.headers);
    BACKEND_LEFT_CARRIER(node_snapshot.headers) = (SdsDerivationEntry *)swapped_node->value_or_left;
    BACKEND_RIGHT_WORD(node_snapshot.headers) = swapped_node->high_word_or_right;
  }
  return matched_result;
}
