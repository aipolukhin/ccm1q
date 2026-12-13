/* Absorb an increment at the first eligible neighbouring use. */
#include "compiler_abi.h"
#include "options_file.h"
#include "address_increments.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"

extern int __cdecl chkalias(int first, int second);
extern int __cdecl item_tree(int item);
extern int __cdecl find_indirect_of(SdsExpression *expression, const SdsSourceScopeOwner *owner,
                                    SdsExpression **result, int byte_width);
extern int __cdecl copy_words8(void *destination, const void *source);
extern int __cdecl make_typed_constant(int value, const SdsTypeHeader *type);
extern SdsExpression *__cdecl copy_expression_tree(SdsExpression *expression);
extern SdsExpression *__cdecl make_node(unsigned char opcode, unsigned int left, unsigned int right, SdsTypeHeader *type);
extern void __cdecl copy_words48(SdsExpression *destination, const SdsExpression *source);
extern int lib_printf(const char *const format, ...);
extern char str_ignoring_expression_regular_ac[];
extern int __cdecl print_hex_word(FILE *stream, int word);
extern FILE debug_output_file;
extern char absorbed_regular_increment_trace_end[];
extern int __cdecl find_obj_an(int block, int action);
extern void __cdecl lv_repair_action(int item);
extern int __cdecl is_flagged_variable_indirection(int expression);
extern int __cdecl find_single_occurrence(SdsExpression *node, int expression);
extern SdsPendingAddressIncrement **__cdecl allocate_pending_address_increment(SdsPendingAddressIncrement **slot);
extern SdsPendingAddressIncrement *__cdecl append_pending_address_increment(SdsPendingAddressIncrement *increment);
extern char str_ignoring_expression_post_pre_a[];
extern char absorbed_address_increment_trace_end[];
int __cdecl absorb_increment(SdsBasicBlock *block, SdsSourceStatement *item, SdsSourceScopeOwner *owner,
                             int step, int backward, SdsExpression *step_tree);

int __cdecl absorb_increment(SdsBasicBlock *block, SdsSourceStatement *item, SdsSourceScopeOwner *owner,
                             int step, int backward, SdsExpression *step_tree)
{
  SdsSourceStatement *other = backward ? item->previous : item->next;
  for (; other; other = backward ? other->previous : other->next)
  {
    if (!other->next && ((SdsBasicBlock *)other->owner_block)->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION)
      continue;

    for (SdsSourceUseRecord *use = other->first_use; use; use = use->next)
    {
      if (use->alias_class)
      {
        if (owner->memory_alias_class && chkalias(use->alias_class, owner->memory_alias_class))
          return 0;
        continue;
      }
      if (use->owner_identity != owner)
        continue;
      if (use->definition_count)
        return 0;
      unsigned int use_count = (owner->binding_success_flags & 4)
                               ? use->use_count : use->multiplicity;
      if (use_count > 1)
        return 0;
      if (!use_count)
        continue;

      SdsExpression *other_tree = (SdsExpression *)item_tree((int)other);
      SdsExpression *indirection;
      int indirect_count = find_indirect_of(other_tree, owner, &indirection, abs32(step));
      const char *trace_prefix;
      const char *trace_suffix;

      if (indirect_count == 2)
      {
        SdsExpression *target = (SdsExpression *)other_tree->value_or_left;
        if (other_tree->opcode != EXPR_ASSIGN || !is_flagged_variable_indirection((int)target))
          return 0;
        SdsExpression *last_tree = (SdsExpression *)item_tree((int)((SdsSourceFlowBlock *)block)->statement_tail);
        if (!find_single_occurrence(last_tree, (int)target))
          return 0;

        SdsTypeHeader saved_type;
        copy_words8(&saved_type, indirection);
        const SdsExpression *step_value = (const SdsExpression *)step_tree->high_word_or_right;
        unsigned int negated_step = 0u - step_value->value_or_left;
        int step_constant = make_typed_constant((int)negated_step, &saved_type);
        SdsExpression *step_copy = copy_expression_tree(step_tree);
        SdsExpression *adjustment = make_node(EXPR_ADD, (unsigned int)step_copy, (unsigned int)step_constant, &saved_type);
        copy_words48(indirection, adjustment);
        trace_prefix = str_ignoring_expression_regular_ac;
        trace_suffix = absorbed_regular_increment_trace_end;
      }
      else
      {
        if (indirect_count != 1 || (indirection->flags & 0x30))
          return 0;
        SdsPendingAddressIncrement *pending;
        allocate_pending_address_increment(&pending);
        pending->block = block;
        pending->increment_item = item;
        pending->owner = owner;
        pending->use_item = other;
        pending->use = use;
        pending->step = step;
        pending->flags = backward ? SDS_INCREMENT_BACKWARD : 0;
        pending->indirection = indirection;
        pending->next = 0;
        append_pending_address_increment(pending);
        indirection->flags |= backward ? 0x10 : 0x20;
        trace_prefix = str_ignoring_expression_post_pre_a;
        trace_suffix = absorbed_address_increment_trace_end;
      }

      SdsAction *increment_action = item->action_or_context;
      increment_action->kind = SDS_ACTION_ELIDED_EXPRESSION;
      if (compiler_options.dump_function_passes)
      {
        lib_printf(trace_prefix);
        print_hex_word(&debug_output_file, (int)increment_action);
        lib_printf(trace_suffix);
      }
      find_obj_an((int)block, (int)increment_action);
      find_obj_an((int)block, (int)other->action_or_context);
      lv_repair_action((int)item);
      lv_repair_action((int)other);
      return 1;
    }
  }
  return 0;
}
