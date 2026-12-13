/* Insert a temporary definition and replace each occurrence with its use. */
#include "compiler_abi.h"
#include "options_file.h"
#include "subexpression_analysis.h"
#include "compiler_operators.h"

extern SdsSubexpression *subexpression_tail;
extern int __cdecl replace_common_subexpression(void);

extern int lib_printf(const char *const format, ...);
extern char str_replacing_common_subexpression[];
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_temporary(SdsTypeHeader *type_header);
extern SdsExpression *__cdecl copy_expression_tree(SdsExpression *expression);
extern SdsExpression *__cdecl convert_for_address(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_node(unsigned char opcode, unsigned int left, unsigned int right, SdsTypeHeader *type);
extern SdsAction *__cdecl bb_iexp_an(int block, int anchor_action, int expression);
extern int __cdecl item_tree(int item_address);
extern int __cdecl refind_item_objects(void *item, SdsExpression *expression);
extern int *__cdecl rebuild_block_items(void *block);

int __cdecl replace_common_subexpression(void)
{
  int replaced_count = 0;
  for (const SdsSubexpression *candidate = subexpression_tail; candidate; candidate = candidate->previous)
  {
    if (!candidate->promote)
      continue;

    if (compiler_options.dump_function_passes)
      lib_printf(str_replacing_common_subexpression);
    ++replaced_count;
    SdsSubexpressionOccurrence *occurrence = candidate->first_occurrence;
    SdsExpression *expression = occurrence->expression;
    SdsTypeHeader occurrence_type = expression->type_header;
    SdsExpression *temporary;
    SdsExpression *assign_target;

    if (expression->flags & 4)
    {
      SdsTypeHeader pointer_type;
      make_pointer_type(&occurrence_type, &pointer_type);
      temporary = make_temporary(&pointer_type);
      assign_target = convert_for_address(copy_expression_tree(temporary), &occurrence_type);
    }
    else
    {
      temporary = make_temporary(&occurrence_type);
      assign_target = copy_expression_tree(temporary);
    }
    SdsExpression *value_copy = copy_expression_tree(expression);
    SdsExpression *assignment = make_node(EXPR_ASSIGN, (unsigned int)assign_target, (unsigned int)value_copy, &occurrence_type);
    SdsSourceStatement *first_item = occurrence->item;
    SdsAction *inserted_action = bb_iexp_an((int)first_item->owner_block,
                                                           (int)first_item->action_or_context,
                                                           (int)assignment);
    SdsExpression *inserted_tree = (SdsExpression *)item_tree((int)inserted_action->source_statement);
    refind_item_objects(inserted_action->source_statement, inserted_tree);
    rebuild_block_items(first_item->owner_block);

    for (; occurrence; occurrence = occurrence->next)
    {
      expression = occurrence->expression;
      occurrence_type = expression->type_header;
      SdsExpression *temporary_copy = copy_expression_tree(temporary);
      *expression = *temporary_copy;
      expression->type_header = occurrence_type;
      SdsSourceStatement *item = occurrence->item;
      refind_item_objects(item, (SdsExpression *)item_tree((int)item));
    }
  }
  return replaced_count;
}
