#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
#include "symbol_operands.h"

int poll_break(void);
extern int poll_break_counter;
int ccm_raw_template_message(char *Source);
extern char str_assigning_to_a_variable_declared[];
int report_message_0x12(char *Source);
extern int const_assignment_allowed;
int ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
int check_const_assignments(int tree)
{
  int tree_opcode_code;
  SdsExpression *node = (SdsExpression *)tree;
  SdsSymbol *flagged_symbol;

  if ( (unsigned int)++poll_break_counter >= 0xA )
    poll_break();
  if ( !tree )
    return 0;
  tree_opcode_code = (signed char)node->opcode;
  if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_LEAF) == 0 )
  {
    check_const_assignments(node->pending_effects);
    if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_ASSIGNMENT) != 0 )
    {
      if ( !const_assignment_allowed && ccm_qualifier_test((SdsTypeHeader *)node->value_or_left, CCM1Q_TYPE_CONST, 1u) )
      {
        if ( compiler_options.dialect )
          ccm_raw_template_message(str_assigning_to_a_variable_declared);
        else
          report_message_0x12(str_assigning_to_a_variable_declared);
      }
      const_assignment_allowed = 0;
      check_const_assignments(node->high_word_or_right);
      enum SdsSymbolOperand operand_kind = find_flagged_symbol(
        (const SdsExpression *)node->value_or_left, &flagged_symbol, SDS_SYMBOL_LOCAL_OBJECT);
      if ( operand_kind == SDS_INDIRECT_SYMBOL_OPERAND )
        flagged_symbol->flags |= SDS_OBJECT_ASSIGNED_INDIRECTLY;
      else
        check_const_assignments(node->value_or_left);
    }
    else
    {
      const_assignment_allowed = 0;
      check_const_assignments(node->value_or_left);
      if ( (backend_opcode_class_flags[tree_opcode_code] & EXPR_CLASS_UNARY) == 0 )
        check_const_assignments(node->high_word_or_right);
      if ( tree_opcode_code == EXPR_CONDITIONAL || tree_opcode_code == EXPR_CONDITIONAL_EFFECTS )
        check_const_assignments(node->flags_or_third);
    }
  }
  return tree;
}
