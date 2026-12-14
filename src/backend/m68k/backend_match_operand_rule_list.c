/* Match an operand against an ordered rule list and retain the best deferred match. */
#include "compiler_abi.h"
#include "record_copy.h"
#include "type_queries.h"
#include "template_output.h"
#include "m68k_selection.h"
#include "instruction_rules.h"

extern int backend_context_register_mask;
extern int registers_taken;
int backend_type_class(SdsTypeHeader *type_header);
int backend_query_type_selector(SdsTypeHeader *type_header);
char *lib_strchr(const char *Str, int type_selector);
extern unsigned int register_masks[24];
extern unsigned int ccm_busy_register_mask;
int ccm_count_tree_nodes(SdsExpression *node);
int ccm_frame_offset_fit_allowed(int);
int chkcon(int, int, SdsTypeHeader *);
int chkfcon(unsigned int *, int);
int ccm1q_table_failure(char *Format, int);
extern char str_modes[];
char *backend_save_operand_text(char *Source);
void backend_release_operand_text(int);
extern SdsTypeHeader left_operand_type;
extern SdsTypeHeader right_operand_type;

static void swap_matched_operands(SdsExpression *node, SdsExpression *snapshot)
{
  node->left_operand = snapshot->right_operand;
  node->right_operand = snapshot->left_operand;
  snapshot->left_operand = node->left_operand;
  snapshot->right_operand = node->right_operand;
}

static bool match_child_operands(SdsInstructionRule *record, SdsExpression *node,
                                 SdsExpression *snapshot, int candidate_opcode,
                                 unsigned int operand_mask, int wanted_register,
                                 unsigned int flags, bool consider_auxiliary_operand,
                                 SdsMatchResult *best_match)
{
  char *left_buffer;
  char *right_buffer;
  SdsTypeHeader left_type;
  SdsTypeHeader right_type = {0};
  int left_operand_mask;
  int right_operand_mask;
  int left_matched;
  int candidate_high_score;
  int operands_swapped;
  SdsMatchResult saved_match;

  /* Match children before trying swapped operands for commutative operators.
   Nested matches share the operand state. */
  for ( operands_swapped = 0; ; operands_swapped = 1 )
  {
    if ( candidate_opcode == SDS_RULE_DELEGATE )
      left_matched = backend_match_operand_rule_list(record->left_rule_list, node, operand_mask, wanted_register, flags);
    else
      left_matched = backend_match_operand_rule_list(
             record->left_rule_list,
             snapshot->left_operand,
             operand_mask,
             -1,
             flags);
    if ( !left_matched )
    {
      if ( candidate_opcode != EXPR_DECREMENT_IN_PLACE && candidate_opcode != EXPR_INCREMENT_IN_PLACE && matched_operand.deferred_node )
      {
        candidate_high_score = matched_operand.deferred_node == snapshot->left_operand
           && (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_CHANGES_OPERAND) != 0
            ? 1
            : matched_operand.score.destructive;
        if ( (!candidate_high_score || (flags & M68K_MATCH_ALLOW_DESTRUCTIVE_OPERAND) != 0 && matched_operand.deferred_node->opcode != EXPR_NO_VALUE) && !best_match->deferred_node
          || best_match->score.affinity < matched_operand.score.affinity )
        {
          saved_match = *best_match;
          best_match->deferred_node = matched_operand.deferred_node;
          best_match->deferred_rule = matched_operand.deferred_rule;
          best_match->register_mask = matched_operand.register_mask;
          best_match->score.affinity = matched_operand.score.affinity;
          best_match->score.destructive = candidate_high_score;
          if ( (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_BINARY) != 0 )
          {
            if ( backend_match_operand_rule_list(
                   record->right_rule_list,
                   snapshot->right_operand,
                   operand_mask | best_match->register_mask,
                   -1,
                   flags) )
            {
              matched_auxiliary_operand.deferred_node = 0;
              best_match->register_mask |= matched_operand.register_mask;
            }
            else if ( consider_auxiliary_operand && matched_operand.deferred_node && (!matched_auxiliary_operand.deferred_node || matched_auxiliary_operand.score.affinity < matched_operand.score.affinity) )
            {
              matched_auxiliary_operand.deferred_node = matched_operand.deferred_node;
              matched_auxiliary_operand.deferred_rule = matched_operand.deferred_rule;
              matched_auxiliary_operand.register_mask = matched_operand.register_mask;
              matched_auxiliary_operand.score = matched_operand.score;
            }
            else
            {
              *best_match = saved_match;
            }
          }
        }
      }
      goto retry_swapped_operands;
    }
    left_buffer = backend_save_operand_text(matched_operand.expansion);
    left_operand_mask = matched_operand.register_mask;
    left_type = matched_operand.matched_type;
    if ( (backend_opcode_class_flags[candidate_opcode] & EXPR_CLASS_BINARY) == 0 )
      break;
    if ( backend_match_operand_rule_list(
           record->right_rule_list,
           snapshot->right_operand,
           operand_mask | matched_operand.register_mask,
           -1,
           flags) )
    {
      right_buffer = backend_save_operand_text(matched_operand.expansion);
      right_operand_mask = matched_operand.register_mask;
      right_type = matched_operand.matched_type;
      goto publish_matched_operands;
    }
    if ( candidate_opcode != EXPR_DECREMENT_IN_PLACE && candidate_opcode != EXPR_INCREMENT_IN_PLACE )
    {
      backend_release_operand_text((int)left_buffer);
      if ( matched_operand.deferred_node )
      {
        if ( !best_match->deferred_node || best_match->score.affinity < matched_operand.score.affinity )
        {
          matched_auxiliary_operand.deferred_node = 0;
          best_match->deferred_node = matched_operand.deferred_node;
          best_match->deferred_rule = matched_operand.deferred_rule;
          best_match->register_mask = left_operand_mask | matched_operand.register_mask;
          best_match->score = matched_operand.score;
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
      swap_matched_operands(node, snapshot);
      if ( !operands_swapped )
        continue;
    }
    return 0;
  }
  right_buffer = 0;
  right_operand_mask = 0;
publish_matched_operands:
  left_operand_type = left_type;
  right_operand_type = right_type;
  backend_expand_rule_template(record, node, 0, left_buffer, right_buffer);
  matched_operand.expansion = asm_template_buffer;
  matched_operand.register_mask = right_operand_mask | left_operand_mask;
  matched_operand.matched_type = snapshot->type_header;
  backend_release_operand_text((int)left_buffer);
  if ( right_buffer )
    backend_release_operand_text((int)right_buffer);
  if ( operands_swapped )
  {
    swap_matched_operands(node, snapshot);
  }
  return 1;
}

static bool match_register_operand(SdsInstructionRule *rule, SdsExpression *node,
                                    const SdsExpression *snapshot, int opcode,
                                    unsigned int wanted_register, unsigned int excluded_mask,
                                    SdsMatchResult *best)
{
  unsigned int reg = rule->opcode_dependent_aux;
  unsigned int mask = register_masks[reg];
  bool already_in_register = opcode == EXPR_REGISTER && snapshot->register_id == reg;
  int score;

  if ((mask & excluded_mask) || ((registers_taken & mask) && !already_in_register))
    return 0;
  if (already_in_register)
    return 1;

  score = opcode == EXPR_REGISTER && snapshot->register_id == (unsigned int)-1;
  if (wanted_register == reg)
    ++score;
  if (best->deferred_node)
  {
    bool new_register_available = !(mask & ccm_busy_register_mask);
    bool old_register_available =
        !(register_masks[best->deferred_rule->opcode_dependent_aux] & ccm_busy_register_mask);

    if (new_register_available < old_register_available ||
        (new_register_available == old_register_available && best->score.affinity >= score))
      return 0;
  }

  best->deferred_node = node;
  best->deferred_rule = rule;
  best->register_mask = mask;
  best->score = (SdsMatchScore){.affinity = score};
  return 0;
}

static bool constant_fits_rule(SdsExpression *snapshot, SdsInstructionRule *rule)
{
  SdsTypeHeader *type = &snapshot->type_header;
  int constraint = rule->opcode_dependent_aux;

  if (ccm_header_is_integer(type) || header_is_pointer(type))
  {
    if (snapshot->flags & EXPR_STACK_OFFSET)
    {
      if (!ccm_frame_offset_fit_allowed(constraint))
        return 0;
    }
    else if (!chkcon((int)snapshot->constant_word, constraint, type))
      return 0;
  }
  return !ccm_header_is_floating(type) || chkfcon(&snapshot->constant_word, constraint);
}

int backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node,
                                    unsigned int operand_mask, int wanted_register,
                                    unsigned int flags)
{
  bool consider_auxiliary_operand = (flags & M68K_SELECT_AUXILIARY_OPERAND) != 0;
  unsigned int excluded_mask = backend_context_register_mask | (operand_mask & ~registers_taken);
  SdsMatchResult best = {0};
  SdsExpression snapshot;
  int type_class;
  unsigned int type_class_mask;
  int type_selector;

  if (consider_auxiliary_operand)
  {
    matched_auxiliary_operand.deferred_node = 0;
    flags &= ~M68K_SELECT_AUXILIARY_OPERAND;
  }
  copy_expression_record(&snapshot, node);
  if (!records)
    goto publish_deferred_match;

  type_class = backend_type_class(&snapshot.type_header);
  type_class_mask = 1u << type_class;
  type_selector = type_class == M68K_TYPE_CLASS_AGGREGATE_OR_MEMBER_POINTER
      ? backend_query_type_selector(&snapshot.type_header) : 0;

  for (SdsInstructionRule **next = records; *next; ++next)
  {
    SdsInstructionRule *rule = *next;
    int opcode = (signed char)snapshot.opcode;
    unsigned int register_mask = 0;

    if (!(rule->type_class_mask & type_class_mask) ||
        (type_selector && !lib_strchr(type_selector_sets[rule->size_set], type_selector)))
      continue;

    if (!consider_auxiliary_operand && rule->node_opcode == EXPR_REGISTER)
    {
      if (!match_register_operand(rule, node, &snapshot, opcode, wanted_register, excluded_mask, &best))
        continue;
    }
    else if (!consider_auxiliary_operand && rule->node_opcode == EXPR_NO_VALUE)
    {
      if (opcode != EXPR_NO_VALUE)
      {
        if (!best.deferred_node || best.score.affinity < 1)
        {
          best.deferred_node = node;
          best.deferred_rule = rule;
          best.register_mask = 0;
          best.score = (SdsMatchScore){.affinity = 1};
        }
        continue;
      }
    }
    else if (rule->node_opcode == SDS_RULE_DELEGATE)
    {
      opcode = SDS_RULE_DELEGATE;
    }
    else
    {
      if ((signed char)rule->node_opcode != opcode)
        continue;
      if (opcode == EXPR_INDIRECTION && rule->opcode_dependent_aux &&
          ccm_count_tree_nodes(node) < rule->opcode_dependent_aux)
        continue;
      if ((opcode == EXPR_COMPARE || opcode == EXPR_COMPARE_REGISTER) &&
          !(snapshot.comparison_options & M68K_COMPARE_ALLOW_MODE_DEPENDENT_RULES) &&
          rule->opcode_dependent_aux == M68K_COMPARE_RULE_MODE_DEPENDENT)
        continue;
    }

    if (!(backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF))
    {
      if (match_child_operands(rule, node, &snapshot, opcode, operand_mask, wanted_register,
                               flags, consider_auxiliary_operand, &best))
        return 1;
      continue;
    }

    switch (opcode)
    {
      case EXPR_CONSTANT:
        if (!constant_fits_rule(&snapshot, rule))
          continue;
        break;
      case EXPR_REGISTER:
        register_mask = register_masks[rule->opcode_dependent_aux];
        if (register_mask & backend_context_register_mask)
          continue;
        matched_operand.register_mask = register_mask;
        break;
      case EXPR_SYMBOL:
      case EXPR_PC_RELATIVE_SYMBOL:
      case EXPR_NO_VALUE:
        break;
      default:
        ccm1q_table_failure(str_modes, opcode);
        if (match_child_operands(rule, node, &snapshot, opcode, operand_mask, wanted_register,
                                 flags, consider_auxiliary_operand, &best))
          return 1;
        continue;
    }

    if (opcode != EXPR_NO_VALUE)
      backend_expand_rule_template(rule, node, 0, 0, 0);
    else
      asm_template_buffer[0] = '\0';
    matched_operand.expansion = asm_template_buffer;
    if (opcode != EXPR_REGISTER)
      matched_operand.register_mask = 0;
    matched_operand.matched_type = snapshot.type_header;
    return 1;
  }

publish_deferred_match:
  matched_operand.deferred_node = best.deferred_node;
  matched_operand.deferred_rule = best.deferred_rule;
  matched_operand.register_mask = best.register_mask;
  matched_operand.score = best.score;
  return 0;
}
