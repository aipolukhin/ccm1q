/* 0047699e. Insert a temporary definition and replace each occurrence with its use. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern SdsSubexpressionCandidate *subexpression_tail __asm__("DAT_004b990c");
extern int __cdecl replace_common_subexpression(void) __asm__("FUN_0047699e");

extern int lib_printf(const char *const format, ...) __asm__("FID_conflict:_wprintf");
extern char str_replacing_common_subexpression[] __asm__("s_replacing_common_subexpression_004ae18c");
extern char opt_5b_function_dump __asm__("DAT_004be69b");
extern void __cdecl make_pointer_type(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486adc");
extern SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");
extern SdsNodeCandidate *__cdecl copy_expression_tree(SdsNodeCandidate *expression) __asm__("FUN_00421931");
extern SdsNodeCandidate *__cdecl convert_for_address(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c15");
extern SdsNodeCandidate *__cdecl make_node(unsigned char opcode, unsigned int left, unsigned int right, SdsTypeHeaderCandidate *type) __asm__("FUN_0040b6ba");
extern SdsCompilerActionCandidate *__cdecl bb_iexp_an(int block, int anchor_action, int expression) __asm__("FUN_00407b38");
extern int __cdecl item_tree(int item_address) __asm__("FUN_004452d4");
extern int __cdecl refind_item_objects(void *item, SdsNodeCandidate *expression) __asm__("FUN_00461d9d");
extern int *__cdecl rebuild_block_items(void *block) __asm__("FUN_0040af9b");

int __cdecl replace_common_subexpression(void)
{
  int replaced_count = 0;
  for (const SdsSubexpressionCandidate *candidate = subexpression_tail; candidate; candidate = candidate->previous)
  {
    if (!candidate->promote)
      continue;

    if (opt_5b_function_dump)
      lib_printf(str_replacing_common_subexpression);
    ++replaced_count;
    SdsSubexpressionOccurrence *occurrence = candidate->first_occurrence;
    SdsNodeCandidate *expression = occurrence->expression;
    SdsTypeHeaderCandidate occurrence_type = expression->type_header;
    SdsNodeCandidate *temporary;
    SdsNodeCandidate *assign_target;

    if (expression->flags_candidate & 4)
    {
      SdsTypeHeaderCandidate pointer_type;
      make_pointer_type(&occurrence_type, &pointer_type);
      temporary = make_temporary(&pointer_type);
      assign_target = convert_for_address(copy_expression_tree(temporary), &occurrence_type);
    }
    else
    {
      temporary = make_temporary(&occurrence_type);
      assign_target = copy_expression_tree(temporary);
    }
    SdsNodeCandidate *value_copy = copy_expression_tree(expression);
    SdsNodeCandidate *assignment = make_node(51, (unsigned int)assign_target, (unsigned int)value_copy, &occurrence_type);
    SdsSourceStatementCandidate *first_item = occurrence->item;
    SdsCompilerActionCandidate *inserted_action = bb_iexp_an((int)first_item->block_candidate_0c,
                                                           (int)first_item->action_or_phase_payload_10,
                                                           (int)assignment);
    SdsNodeCandidate *inserted_tree = (SdsNodeCandidate *)item_tree(inserted_action->polymorphic_0c);
    refind_item_objects((void *)inserted_action->polymorphic_0c, inserted_tree);
    rebuild_block_items(first_item->block_candidate_0c);

    for (; occurrence; occurrence = occurrence->next)
    {
      expression = occurrence->expression;
      occurrence_type = expression->type_header;
      SdsNodeCandidate *temporary_copy = copy_expression_tree(temporary);
      *expression = *temporary_copy;
      expression->type_header = occurrence_type;
      SdsSourceStatementCandidate *item = occurrence->item;
      refind_item_objects(item, (SdsNodeCandidate *)item_tree((int)item));
    }
  }
  return replaced_count;
}
