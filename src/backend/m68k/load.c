#include "compiler_abi.h"
#include "options_file.h"
#include "instruction_rules.h"
extern int lib_printf(const char *const Format, ...);
extern char str_load_wantpl_0x_en[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_flags_0x[];
extern SdsExpression *__cdecl backend_copy_expression_node(const void *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsExpression *__cdecl make_node(unsigned char, unsigned int, unsigned int, unsigned int *);
extern int __cdecl crunch(SdsExpression *node, SdsInstructionRule *rule, int, int *, int, int *);
extern void __cdecl copy_words48(ccm1q_expression_view *destination, ccm1q_expression_view *source);
extern void __cdecl ccm_release_tree_registers(int);
extern int __cdecl tmpreg(SdsInstructionRule *record, int allow_busy_special);
extern int __cdecl reuse_register_matches(int, int);
extern SdsReuseEntry *__cdecl copy_register_reuse_entries(int destination_register, int source_register);
extern int load_hook_false();
extern void __cdecl reuse_register_value(unsigned int);
extern int conflict_register_mask;
extern unsigned int register_masks[24];
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int);
extern SdsTypeHeader *codegen_expression_root;
extern void __cdecl ccm_spill_if_conflicting(int, int);
extern int __cdecl vfree(char *, unsigned int);
extern void *node_pool;
extern unsigned int ccm_busy_register_mask;
extern int registers_taken;
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl backend_query_type_selector(SdsTypeHeader *type_header);
extern int __cdecl backend_match_operand_rule_list(SdsInstructionRule **records, SdsExpression *node, unsigned int operand_mask, int wanted_register, unsigned int flags);
extern int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask);
extern int backend_operand_mask;
extern int backend_pending_node_bits;
extern int __cdecl ccm_rule_list_accepts_register(int, SdsInstructionRule *const *, int, int);
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern SdsExpression *__cdecl ccm_make_register_load(unsigned int *, unsigned int);
extern int __cdecl inst(SdsInstructionRule **records, SdsExpression *node, SdsInstructionRule *wanted_record, unsigned int flags);
extern int backend_pending_rule_bits;
extern int __cdecl ccm1q_table_failure(char *Format, int);
extern char str_load_0x[];
int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int load_flags);

int __cdecl load(SdsInstructionRule *rule, SdsExpression *node, int load_flags)
{
  SdsInstructionRule *records[2];
  int released_copy;
  unsigned char node_after_spill[48];
  int old_tree_copy;
  unsigned char loaded_node[48];
  int load_done;
  unsigned int loaded_register;
  unsigned char node_before[48];
  const void *indexed_offset;
  SdsExpression *negated_offset;
  unsigned int indexed_type[2];
  unsigned int *indexed_base;
  ccm1q_expression_view *indexed_sum;
  const void *rule14_offset;
  SdsExpression *rule14_negated_offset;
  unsigned int rule14_type[2];
  unsigned int *rule14_base;
  SdsExpression *rule14_sum;
  int type_selector;
  int operands_matched;
  int temporaries_needed;
  SdsInstructionRule **rule_cursor;
  SdsInstructionRule *fallback_rule;
  int nested_load;
  SdsTypeHeader *type_header;
  unsigned int target_register;
  SdsInstructionRule *load_rule;
  int load_opcode;
  ccm1q_expression_view *node_copy;
  int type_class_bit;
  unsigned int effective_flags;

  if ( compiler_options.trace_instruction_selection )
  {
    lib_printf(str_load_wantpl_0x_en, rule);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_flags_0x, load_flags);
  }
  nested_load = load_flags & 0x80;
  effective_flags = load_flags & 0xFFFFFF7F;
  if ( rule->node_opcode == EXPR_NO_VALUE )
  {
    node_copy = (ccm1q_expression_view *)backend_copy_expression_node(node);
    type_header = &node->type_header;
    node->opcode = EXPR_PUSH_ARGUMENT;
    *(unsigned short *)&type_header[1].kind_qualifiers = CCM1Q_TYPE_KIND_UNSPECIFIED;
    if ( node_copy->opcode == EXPR_DECREMENT_IN_PLACE || node_copy->opcode == EXPR_INCREMENT_IN_PLACE )
    {
      rule14_base = (unsigned int *)node_copy->value_or_left;
      rule14_offset = (const void *)node_copy->high_word_or_right;
      copy_words8(rule14_type, rule14_base);
      rule14_sum = make_node(EXPR_ADD_ASSIGN, (unsigned int)rule14_base, (unsigned int)rule14_offset, rule14_type);
      if ( node_copy->opcode == EXPR_DECREMENT_IN_PLACE )
      {
        rule14_negated_offset = backend_copy_expression_node(rule14_offset);
        rule14_negated_offset->value_or_left = -rule14_negated_offset->value_or_left;
        rule14_sum = make_node(EXPR_ADD, (unsigned int)rule14_sum, (unsigned int)rule14_negated_offset, rule14_type);
      }
      node->value_or_left = (unsigned int)rule14_sum;
    }
    else
    {
      type_header[3].derivation_table = (SdsDerivationEntry *)node_copy;
    }
    crunch(node, 0, effective_flags, 0, 0, 0);
    return 1;
  }
  if ( node->opcode == EXPR_DECREMENT_IN_PLACE || node->opcode == EXPR_INCREMENT_IN_PLACE )
  {
    indexed_base = (unsigned int *)node->value_or_left;
    indexed_offset = (const void *)node->high_word_or_right;
    copy_words8(indexed_type, indexed_base);
    indexed_sum = (ccm1q_expression_view *)make_node(EXPR_ADD_ASSIGN, (unsigned int)indexed_base, (unsigned int)indexed_offset, indexed_type);
    if ( node->opcode == EXPR_DECREMENT_IN_PLACE )
    {
      negated_offset = backend_copy_expression_node(indexed_offset);
      negated_offset->value_or_left = -negated_offset->value_or_left;
      indexed_sum = (ccm1q_expression_view *)make_node(EXPR_ADD, (unsigned int)indexed_sum, (unsigned int)negated_offset, indexed_type);
    }
    copy_words48((ccm1q_expression_view *)node, indexed_sum);
  }
  crunch(node, rule, effective_flags, 0, 0, 0);
  while ( 2 )
  {
    target_register = rule->opcode_dependent_aux;
    type_header = &node->type_header;
    load_opcode = (char)node->opcode;
    if ( load_opcode == EXPR_REGISTER )
    {
      if ( type_header[3].derivation_table == (SdsDerivationEntry *)target_register )
        return 1;
      if ( type_header[3].derivation_table == (SdsDerivationEntry *)-1
        || reuse_register_matches((int)node, target_register) )
      {
        if ( type_header[3].derivation_table != (SdsDerivationEntry *)-1 )
          ccm_release_tree_registers((int)node);
        tmpreg(rule, 0);
        node->value_or_left = target_register;
        return 1;
      }
      if ( load_hook_false() )
      {
        tmpreg(rule, 0);
        copy_register_reuse_entries(target_register, node->value_or_left);
        type_header = &node->type_header;
        node->opcode = EXPR_REGISTER;
        type_header[3].derivation_table = (SdsDerivationEntry *)target_register;
        return 1;
      }
    }
    if ( load_opcode != EXPR_REGISTER && (effective_flags & 0x80u) == 0 )
    {
      ccm_copy_bytes_forward(node_before, node, sizeof(node_before));
      reuse_register_value((unsigned int)node);
      if ( node->opcode == EXPR_REGISTER )
      {
        loaded_register = node->value_or_left;
        if ( (register_masks[loaded_register] & ccm_busy_register_mask) != 0
          && (register_masks[loaded_register] & registers_taken) == 0 )
        {
          if ( loaded_register == target_register )
          {
            ccm_copy_bytes_forward(loaded_node, node, sizeof(loaded_node));
            ccm_copy_bytes_forward(node, node_before, sizeof(SdsExpression));
            conflict_register_mask = register_masks[target_register];
            ccm_walk_temporary_register_nodes(
              (int)codegen_expression_root,
              ccm_spill_if_conflicting,
              0);
            ccm_copy_bytes_forward(node, loaded_node, sizeof(SdsExpression));
            load_done = 1;
          }
          else
          {
            if ( (register_masks[target_register] & ccm_busy_register_mask) != 0 )
            {
              ccm_copy_bytes_forward(node_after_spill, node, sizeof(node_after_spill));
              ccm_copy_bytes_forward(node, node_before, sizeof(SdsExpression));
              conflict_register_mask = register_masks[target_register];
              ccm_walk_temporary_register_nodes(
                (int)codegen_expression_root,
                ccm_spill_if_conflicting,
                0);
              ccm_copy_bytes_forward(node, node_after_spill, sizeof(SdsExpression));
              old_tree_copy = (int)backend_copy_expression_node(node_before);
              ccm_release_tree_registers(old_tree_copy);
              vfree((char *)node_pool, old_tree_copy);
            }
            registers_taken |= register_masks[loaded_register];
            load_done = load(rule, node, effective_flags | 0x80);
            registers_taken &= ~register_masks[loaded_register];
            invalidate_dependency_mask(register_masks[loaded_register]);
          }
          if ( load_done )
          {
            released_copy = (int)backend_copy_expression_node(node_before);
            ccm_release_tree_registers(released_copy);
            vfree((char *)node_pool, released_copy);
            return 1;
          }
        }
      }
      ccm_copy_bytes_forward(node, node_before, sizeof(SdsExpression));
      type_header = &node->type_header;
    }
    type_selector = backend_type_class(type_header);
    type_class_bit = 1 << type_selector;
    if ( type_selector == 19 )
      type_selector = backend_query_type_selector(type_header);
    else
      type_selector = 0;
    conflict_register_mask = register_masks[target_register];
    ccm_walk_temporary_register_nodes(
      (int)codegen_expression_root,
      ccm_spill_if_conflicting,
      0);
    fallback_rule = 0;
    for ( rule_cursor = backend_parent_rules_by_opcode[EXPR_ASSIGN]; ; ++rule_cursor )
    {
      load_rule = *rule_cursor;
      if ( !load_rule )
        break;
      if ( (load_rule->type_class_mask & type_class_bit) != 0 && (!type_selector || lib_strchr(type_selector_sets[load_rule->size_set], type_selector)) )
      {
        if ( ccm_rule_list_accepts_register(rule->opcode_dependent_aux, load_rule->left_rule_list, type_class_bit, type_selector) )
        {
          operands_matched = backend_match_operand_rule_list(
                  load_rule->right_rule_list,
                  node,
                  register_masks[target_register],
                  -1,
                  0x20u);
          temporaries_needed = backend_count_required_temporaries(
                  load_rule->temporary_selector_or_busy_preserve,
                  backend_operand_mask | register_masks[rule->opcode_dependent_aux]);
          if ( temporaries_needed != -1 && (!temporaries_needed || (effective_flags & 0x40) == 0) )
          {
            if ( operands_matched )
              goto build_load_rule_list;
            if ( !fallback_rule && backend_pending_node_bits && (SdsExpression *)backend_pending_node_bits != node )
              fallback_rule = load_rule;
          }
        }
      }
    }
    if ( (effective_flags & 0x40) == 0 )
    {
      load_rule = fallback_rule;
      if ( fallback_rule )
      {
build_load_rule_list:
        records[0] = load_rule;
        records[1] = 0;
        tmpreg(rule, 0);
        node_copy = (ccm1q_expression_view *)backend_copy_expression_node(node);
        node_copy = (ccm1q_expression_view *)ccm_make_register_load(node_copy, target_register);
        type_header = &node->type_header;
        copy_words48((ccm1q_expression_view *)node, node_copy);
        inst(records, node, 0, effective_flags | 0x14);
        continue;
      }
    }
    break;
  }
  if ( !nested_load )
  {
    if ( (effective_flags & 0x40) == 0 )
    {
      for ( rule_cursor = backend_parent_rules_by_opcode[EXPR_ASSIGN]; ; ++rule_cursor )
      {
        load_rule = *rule_cursor;
        if ( !load_rule )
          break;
        if ( (load_rule->type_class_mask & type_class_bit) != 0 && (!type_selector || lib_strchr(type_selector_sets[load_rule->size_set], type_selector)) )
        {
          if ( ccm_rule_list_accepts_register(rule->opcode_dependent_aux, load_rule->left_rule_list, type_class_bit, type_selector) )
          {
            backend_match_operand_rule_list(
              load_rule->right_rule_list,
              node,
              register_masks[target_register],
              -1,
              0x20u);
            if ( backend_count_required_temporaries(
                   load_rule->temporary_selector_or_busy_preserve,
                   backend_operand_mask | register_masks[rule->opcode_dependent_aux]) != -1
              && backend_pending_node_bits
              && load(
                   (SdsInstructionRule *)backend_pending_rule_bits,
                   (SdsExpression *)backend_pending_node_bits,
                   128) )
            {
              goto build_load_rule_list;
            }
          }
        }
      }
    }
    ccm1q_table_failure(str_load_0x, effective_flags);
  }
  return 0;
}
