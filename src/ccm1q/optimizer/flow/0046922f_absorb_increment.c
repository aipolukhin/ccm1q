/* 0046922f. Absorb an increment at the first eligible neighbouring use. */
#include "ccm1q_raw.h"
#include "address_increments.h"

extern int __cdecl chkalias(int first, int second) __asm__("FUN_00483ea9");
extern int __cdecl item_tree(int item) __asm__("FUN_004452d4");
extern int __cdecl find_indirect_of(SdsNodeCandidate *expression, const SdsSourceScopeOwnerCandidate *owner,
                                    SdsNodeCandidate **result, int byte_width) __asm__("FUN_004696e5");
extern int __cdecl copy_words8(void *destination, const void *source) __asm__("FUN_004291da");
extern int __cdecl make_typed_constant(int value, const SdsTypeHeaderCandidate *type) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl copy_expression_tree(SdsNodeCandidate *expression) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl make_node(unsigned char opcode, unsigned int left, unsigned int right, SdsTypeHeaderCandidate *type) __asm__("FUN_0040b6ba");
extern void __cdecl copy_words48(SdsNodeCandidate *destination, const SdsNodeCandidate *source) __asm__("FUN_004291a0");
extern int lib_printf(const char *const format, ...) __asm__("FID_conflict:_wprintf");
extern char str_ignoring_expression_regular_ac[] __asm__("s_Ignoring_expression(regular):_ac_004ac850");
extern int __cdecl print_hex_word(FILE *stream, int word) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char ccm1q_ref_004ac878[] __asm__("DAT_004ac878");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern int __cdecl find_obj_an(int block, int action) __asm__("FUN_004633fd");
extern void __cdecl lv_repair_action(int item) __asm__("FUN_004571e9");
extern int __cdecl is_flagged_variable_indirection(int expression) __asm__("FUN_004557da");
extern int __cdecl find_single_occurrence(SdsNodeCandidate *node, int expression) __asm__("FUN_00420bbd");
extern SdsPendingAddressIncrement **__cdecl allocate_block36_28(SdsPendingAddressIncrement **slot) __asm__("FUN_00429e8f");
extern SdsPendingAddressIncrement *__cdecl append_chain_24(SdsPendingAddressIncrement *increment) __asm__("FUN_004698dc");
extern char str_ignoring_expression_post_pre_a[] __asm__("s_Ignoring_expression(post/pre):_a_004ac824");
extern char ccm1q_ref_004ac84c[] __asm__("DAT_004ac84c");
int __cdecl absorb_increment(SdsCompilerBlockCandidate *block, SdsSourceStatementCandidate *item, SdsSourceScopeOwnerCandidate *owner,
                             int step, int backward, SdsNodeCandidate *step_tree) __asm__("FUN_0046922f");

int __cdecl absorb_increment(SdsCompilerBlockCandidate *block, SdsSourceStatementCandidate *item, SdsSourceScopeOwnerCandidate *owner,
                             int step, int backward, SdsNodeCandidate *step_tree)
{
  SdsSourceStatementCandidate *other = backward ? item->previous_08 : item->next_04;
  for (; other; other = backward ? other->previous_08 : other->next_04)
  {
    if (!other->next_04 && ((SdsCompilerBlockCandidate *)other->block_candidate_0c)->branch_kind_24 == 7)
      continue;

    for (SdsSourceUseRecordCandidate *use = other->use_head_1c; use; use = use->next)
    {
      if (use->polymorphic_0c)
      {
        if (owner->memory_alias_class_28 && chkalias(use->polymorphic_0c, owner->memory_alias_class_28))
          return 0;
        continue;
      }
      if (use->owner_identity_10 != owner)
        continue;
      if (use->routing_flag_21)
        return 0;
      unsigned int use_count = (owner->binding_success_flags_14 & 4)
                               ? use->routing_flag_20 : use->multiplicity_24;
      if (use_count > 1)
        return 0;
      if (!use_count)
        continue;

      SdsNodeCandidate *other_tree = (SdsNodeCandidate *)item_tree((int)other);
      SdsNodeCandidate *indirection;
      int indirect_count = find_indirect_of(other_tree, owner, &indirection, abs32(step));
      const char *trace_prefix;
      const char *trace_suffix;

      if (indirect_count == 2)
      {
        SdsNodeCandidate *target = (SdsNodeCandidate *)other_tree->value_or_left_1c;
        if (other_tree->opcode != 51 || !is_flagged_variable_indirection((int)target))
          return 0;
        SdsNodeCandidate *last_tree = (SdsNodeCandidate *)item_tree((int)((SdsSourceFlowBlockCandidate *)block)->last_statement_or_phase_pointer_1c);
        if (!find_single_occurrence(last_tree, (int)target))
          return 0;

        SdsTypeHeaderCandidate saved_type;
        copy_words8(&saved_type, indirection);
        const SdsNodeCandidate *step_value = (const SdsNodeCandidate *)step_tree->value_hi_or_right_20;
        unsigned int negated_step = 0u - step_value->value_or_left_1c;
        int step_constant = make_typed_constant((int)negated_step, &saved_type);
        SdsNodeCandidate *step_copy = copy_expression_tree(step_tree);
        SdsNodeCandidate *adjustment = make_node(72, (unsigned int)step_copy, (unsigned int)step_constant, &saved_type);
        copy_words48(indirection, adjustment);
        trace_prefix = str_ignoring_expression_regular_ac;
        trace_suffix = ccm1q_ref_004ac878;
      }
      else
      {
        if (indirect_count != 1 || (indirection->flags_candidate & 0x30))
          return 0;
        SdsPendingAddressIncrement *pending;
        allocate_block36_28(&pending);
        pending->block = block;
        pending->increment_item = item;
        pending->owner = owner;
        pending->use_item = other;
        pending->use = use;
        pending->step = step;
        pending->flags = backward ? SDS_INCREMENT_BACKWARD : 0;
        pending->indirection = indirection;
        pending->next = nullptr;
        append_chain_24(pending);
        indirection->flags_candidate |= backward ? 0x10 : 0x20;
        trace_prefix = str_ignoring_expression_post_pre_a;
        trace_suffix = ccm1q_ref_004ac84c;
      }

      SdsCompilerActionCandidate *increment_action = item->action_or_phase_payload_10;
      increment_action->kind_15 = 29;
      if (opt_5b_function_dump)
      {
        lib_printf(trace_prefix);
        print_hex_word(&debug_output_file, (int)increment_action);
        lib_printf(trace_suffix);
      }
      find_obj_an((int)block, (int)increment_action);
      find_obj_an((int)block, (int)other->action_or_phase_payload_10);
      lv_repair_action((int)item);
      lv_repair_action((int)other);
      return 1;
    }
  }
  return 0;
}
