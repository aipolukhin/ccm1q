/* 0044d0f0 load (BINARY_TAG: strings "load(wantpl=..."; materializes a node into a register through the ASSIGN list) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_load_wantpl_0x_en[] __asm__("s_load(_wantpl=0x%lX,_en=_004a75f0");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_flags_0x[] __asm__("s_,_flags=0x%X_)_004a7608");
extern char opt_37 __asm__("DAT_004be677");
extern SdsNodeCandidate *__cdecl backend_copy_expression_node(const void *) __asm__("FUN_00455323");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl make_node(unsigned __int8, unsigned int, unsigned int, _DWORD *) __asm__("FUN_0040b6ba");
extern int __cdecl crunch(SdsNodeCandidate *node, SdsRuleCandidate *rule, int a3, int *a4, int a5, int *a6) __asm__("FUN_00421eaf");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern void __cdecl ccm_release_tree_registers(int) __asm__("FUN_00420fc8");
extern int __cdecl tmpreg(SdsRuleCandidate *record, int allow_busy_special) __asm__("FUN_004213f1");
extern int __cdecl reuse_register_matches(int, int) __asm__("FUN_00485536");
extern SdsReuseEntryCandidate *__cdecl copy_register_reuse_entries(int destination_register, int source_register) __asm__("FUN_0048479a");
extern int load_hook_false() __asm__("FUN_004711d7");
extern void __cdecl reuse_register_value(unsigned int) __asm__("FUN_00485255");
extern int conflict_register_mask __asm__("DAT_004bdc70");
extern unsigned int register_masks[24] __asm__("DAT_004bc490");
extern void __cdecl ccm_walk_temporary_register_nodes(int, void (__cdecl *)(int, int), int) __asm__("FUN_00420edd");
extern SdsTypeHeaderCandidate *codegen_expression_root __asm__("DAT_004bdca0");
extern void __cdecl ccm_spill_if_conflicting(int, int) __asm__("FUN_004211fb");
extern int __cdecl vfree(char *, unsigned int) __asm__("FUN_0048efd2");
extern void *node_pool __asm__("DAT_004a2b28");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
extern int registers_taken __asm__("DAT_004bdc24");
extern void __cdecl invalidate_dependency_mask(unsigned int invalidated_mask) __asm__("FUN_00483d69");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl backend_query_type_selector(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0046fea0");
extern int load_rule_table __asm__("DAT_004bd32c");
extern int __cdecl backend_match_operand_rule_list(SdsRuleCandidate **records, SdsNodeCandidate *node, unsigned int operand_mask, int wanted_register, unsigned int flags) __asm__("FUN_0045e840");
extern int __cdecl backend_count_required_temporaries(int selector, unsigned int excluded_mask) __asm__("FUN_0044da2c");
extern int backend_operand_mask __asm__("DAT_004bdc58");
extern int backend_pending_node_bits __asm__("DAT_004bdc64");
extern BOOL __cdecl ccm_rule_list_accepts_register(int, int *, int, int Val) __asm__("FUN_0044da7c");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern char *type_selector_sets __asm__("PTR_DAT_004acff0");
extern SdsNodeCandidate *__cdecl ccm_make_register_load(_DWORD *, unsigned int) __asm__("FUN_00421496");
extern int __cdecl inst(SdsRuleCandidate **records, SdsNodeCandidate *node, SdsRuleCandidate *wanted_record, unsigned int flags) __asm__("FUN_0044db64");
extern int backend_pending_rule_bits __asm__("DAT_004bdc68");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_load_0x[] __asm__("s_load_0x%X_004a7618");
int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int load_flags) __asm__("FUN_0044d0f0");

int __cdecl load(SdsRuleCandidate *rule, SdsNodeCandidate *node, int load_flags)
{
  SdsRuleCandidate *records[2]; // [esp+Ch] [ebp-108h] BYREF
  int released_copy; // [esp+14h] [ebp-100h]
  _BYTE node_after_spill[48]; // [esp+18h] [ebp-FCh] BYREF
  int old_tree_copy; // [esp+48h] [ebp-CCh]
  _BYTE loaded_node[48]; // [esp+4Ch] [ebp-C8h] BYREF
  int load_done; // [esp+7Ch] [ebp-98h]
  unsigned int loaded_register; // [esp+80h] [ebp-94h]
  _BYTE node_before[48]; // [esp+84h] [ebp-90h] BYREF
  const void *indexed_offset; // [esp+B4h] [ebp-60h]
  SdsNodeCandidate *negated_offset; // [esp+B8h] [ebp-5Ch]
  _DWORD indexed_type[2]; // [esp+BCh] [ebp-58h] BYREF
  _DWORD *indexed_base; // [esp+C4h] [ebp-50h]
  ccm1q_node_candidate *indexed_sum; // [esp+C8h] [ebp-4Ch]
  const void *rule14_offset; // [esp+CCh] [ebp-48h]
  SdsNodeCandidate *rule14_negated_offset; // [esp+D0h] [ebp-44h]
  _DWORD rule14_type[2]; // [esp+D4h] [ebp-40h] BYREF
  _DWORD *rule14_base; // [esp+DCh] [ebp-38h]
  SdsNodeCandidate *rule14_sum; // [esp+E0h] [ebp-34h]
  int type_selector; // [esp+E4h] [ebp-30h]
  int operands_matched; // [esp+E8h] [ebp-2Ch]
  int temporaries_needed; // [esp+ECh] [ebp-28h]
  int *rule_cursor; // [esp+F0h] [ebp-24h]
  int fallback_rule; // [esp+F4h] [ebp-20h]
  int nested_load; // [esp+F8h] [ebp-1Ch]
  SdsTypeHeaderCandidate *type_header; // [esp+FCh] [ebp-18h]
  unsigned int target_register; // [esp+100h] [ebp-14h]
  int load_rule; // [esp+104h] [ebp-10h]
  int load_opcode; // [esp+108h] [ebp-Ch]
  ccm1q_node_candidate *node_copy; // [esp+10Ch] [ebp-8h]
  int type_class_bit; // [esp+110h] [ebp-4h]
  unsigned int effective_flags; // [esp+124h] [ebp+10h]

  if ( opt_37 )
  {
    lib_printf(str_load_wantpl_0x_en, rule);
    print_hex_word(&debug_output_file, (int)node);
    lib_printf(str_flags_0x, load_flags);
  }
  nested_load = load_flags & 0x80;
  effective_flags = load_flags & 0xFFFFFF7F;
  if ( rule->node_opcode == 14 )
  {
    node_copy = (ccm1q_node_candidate *)backend_copy_expression_node(node);
    type_header = &node->type_header;
    node->opcode = 33;
    *(_WORD *)&type_header[1].kind_qualifiers = 0;
    if ( node_copy->opcode_0a == 92 || node_copy->opcode_0a == 93 )
    {
      rule14_base = (_DWORD *)node_copy->value_or_left_1c;
      rule14_offset = (const void *)node_copy->high_or_right_20;
      copy_words8(rule14_type, rule14_base);
      rule14_sum = make_node(0x34u, (unsigned int)rule14_base, (unsigned int)rule14_offset, rule14_type);
      if ( node_copy->opcode_0a == 92 )
      {
        rule14_negated_offset = backend_copy_expression_node(rule14_offset);
        rule14_negated_offset->value_or_left_1c = -rule14_negated_offset->value_or_left_1c;
        rule14_sum = make_node(0x48u, (unsigned int)rule14_sum, (unsigned int)rule14_negated_offset, rule14_type);
      }
      node->value_or_left_1c = (unsigned int)rule14_sum;
    }
    else
    {
      type_header[3].derivation_table = (SdsDerivationEntryCandidate *)node_copy;
    }
    crunch(node, nullptr, effective_flags, nullptr, 0, nullptr);
    return 1;
  }
  if ( node->opcode == 92 || node->opcode == 93 )
  {
    indexed_base = (_DWORD *)node->value_or_left_1c;
    indexed_offset = (const void *)node->value_hi_or_right_20;
    copy_words8(indexed_type, indexed_base);
    indexed_sum = (ccm1q_node_candidate *)make_node(0x34u, (unsigned int)indexed_base, (unsigned int)indexed_offset, indexed_type);
    if ( node->opcode == 92 )
    {
      negated_offset = backend_copy_expression_node(indexed_offset);
      negated_offset->value_or_left_1c = -negated_offset->value_or_left_1c;
      indexed_sum = (ccm1q_node_candidate *)make_node(0x48u, (unsigned int)indexed_sum, (unsigned int)negated_offset, indexed_type);
    }
    copy_words48((ccm1q_node_candidate *)node, indexed_sum);
  }
  crunch(node, rule, effective_flags, nullptr, 0, nullptr);
  while ( 2 )
  {
    target_register = rule->opcode_dependent_aux;
    type_header = &node->type_header;
    load_opcode = (char)node->opcode;
    if ( load_opcode == 10 )
    {
      if ( type_header[3].derivation_table == (SdsDerivationEntryCandidate *)target_register )
        return 1;
      if ( type_header[3].derivation_table == (SdsDerivationEntryCandidate *)-1
        || reuse_register_matches((int)node, target_register) )
      {
        if ( type_header[3].derivation_table != (SdsDerivationEntryCandidate *)-1 )
          ccm_release_tree_registers((int)node);
        tmpreg(rule, 0);
        node->value_or_left_1c = target_register;
        return 1;
      }
      if ( load_hook_false() )
      {
        tmpreg(rule, 0);
        copy_register_reuse_entries(target_register, node->value_or_left_1c);
        type_header = &node->type_header;
        node->opcode = 10;
        type_header[3].derivation_table = (SdsDerivationEntryCandidate *)target_register;
        return 1;
      }
    }
    if ( load_opcode != 10 && (effective_flags & 0x80u) == 0 )
    {
      qmemcpy(node_before, node, sizeof(node_before));
      reuse_register_value((unsigned int)node);
      if ( node->opcode == 10 )
      {
        loaded_register = node->value_or_left_1c;
        if ( (register_masks[loaded_register] & ccm_busy_register_mask) != 0
          && (register_masks[loaded_register] & registers_taken) == 0 )
        {
          if ( loaded_register == target_register )
          {
            qmemcpy(loaded_node, node, sizeof(loaded_node));
            qmemcpy(node, node_before, sizeof(SdsNodeCandidate));
            conflict_register_mask = register_masks[target_register];
            ccm_walk_temporary_register_nodes(
              (int)codegen_expression_root,
              ccm_spill_if_conflicting,
              0);
            qmemcpy(node, loaded_node, sizeof(SdsNodeCandidate));
            load_done = 1;
          }
          else
          {
            if ( (register_masks[target_register] & ccm_busy_register_mask) != 0 )
            {
              qmemcpy(node_after_spill, node, sizeof(node_after_spill));
              qmemcpy(node, node_before, sizeof(SdsNodeCandidate));
              conflict_register_mask = register_masks[target_register];
              ccm_walk_temporary_register_nodes(
                (int)codegen_expression_root,
                ccm_spill_if_conflicting,
                0);
              qmemcpy(node, node_after_spill, sizeof(SdsNodeCandidate));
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
      qmemcpy(node, node_before, sizeof(SdsNodeCandidate));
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
    for ( rule_cursor = (int *)load_rule_table; ; ++rule_cursor )
    {
      load_rule = *rule_cursor;
      if ( !load_rule )
        break;
      if ( (*(_DWORD *)load_rule & type_class_bit) != 0 && (!type_selector || lib_strchr((&type_selector_sets)[*(unsigned __int8 *)(load_rule + 4)], type_selector)) )
      {
        if ( ccm_rule_list_accepts_register(rule->opcode_dependent_aux, *(int **)(load_rule + 8), type_class_bit, type_selector) )
        {
          operands_matched = backend_match_operand_rule_list(
                  *(SdsRuleCandidate ***)(load_rule + 12),
                  node,
                  register_masks[target_register],
                  -1,
                  0x20u);
          temporaries_needed = backend_count_required_temporaries(
                  *(unsigned __int8 *)(load_rule + 7),
                  backend_operand_mask | register_masks[rule->opcode_dependent_aux]);
          if ( temporaries_needed != -1 && (!temporaries_needed || (effective_flags & 0x40) == 0) )
          {
            if ( operands_matched )
              goto LABEL_54;
            if ( !fallback_rule && backend_pending_node_bits && (SdsNodeCandidate *)backend_pending_node_bits != node )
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
LABEL_54:
        records[0] = (SdsRuleCandidate *)load_rule;
        records[1] = nullptr;
        tmpreg(rule, 0);
        node_copy = (ccm1q_node_candidate *)backend_copy_expression_node(node);
        node_copy = (ccm1q_node_candidate *)ccm_make_register_load(node_copy, target_register);
        type_header = &node->type_header;
        copy_words48((ccm1q_node_candidate *)node, node_copy);
        inst(records, node, nullptr, effective_flags | 0x14);
        continue;
      }
    }
    break;
  }
  if ( !nested_load )
  {
    if ( (effective_flags & 0x40) == 0 )
    {
      for ( rule_cursor = (int *)load_rule_table; ; ++rule_cursor )
      {
        load_rule = *rule_cursor;
        if ( !load_rule )
          break;
        if ( (*(_DWORD *)load_rule & type_class_bit) != 0 && (!type_selector || lib_strchr((&type_selector_sets)[*(unsigned __int8 *)(load_rule + 4)], type_selector)) )
        {
          if ( ccm_rule_list_accepts_register(rule->opcode_dependent_aux, *(int **)(load_rule + 8), type_class_bit, type_selector) )
          {
            backend_match_operand_rule_list(
              *(SdsRuleCandidate ***)(load_rule + 12),
              node,
              register_masks[target_register],
              -1,
              0x20u);
            if ( backend_count_required_temporaries(
                   *(unsigned __int8 *)(load_rule + 7),
                   backend_operand_mask | register_masks[rule->opcode_dependent_aux]) != -1
              && backend_pending_node_bits
              && load(
                   (SdsRuleCandidate *)backend_pending_rule_bits,
                   (SdsNodeCandidate *)backend_pending_node_bits,
                   128) )
            {
              goto LABEL_54;
            }
          }
        }
      }
    }
    ccm1q_table_failure(str_load_0x, effective_flags);
  }
  return 0;
}
