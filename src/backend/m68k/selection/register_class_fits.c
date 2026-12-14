#include "compiler_abi.h"
#include "type_queries.h"
#include "m68k_selection.h"
#include "instruction_rules.h"

int register_class_fits(SdsTypeHeader *target_type, SdsExpression *node)
{
  int register_class;
  int target_class;
  SdsInstructionRule **rule_cursor;
  const SdsInstructionRule *rule;

  if ( node->opcode == EXPR_REGISTER )
  {
    target_class = backend_type_class(target_type);
    register_class = backend_type_class(&node->type_header);
    if ( !register_class_conversion(register_class, target_class) )
    {
      rule_cursor = backend_parent_rules_by_opcode[EXPR_EXTEND_IN_PLACE];
      if ( rule_cursor )
      {
        while ( (rule = *rule_cursor++) != 0 )
        {
          if ( (rule->type_class_mask & (1 << target_class)) != 0
            && backend_match_operand_rule_list(rule->left_rule_list, node, 0, -1, 0) )
          {
            return rule->template_pointer[0] == '\0';
          }
        }
      }
    }
  }
  return 0;
}
