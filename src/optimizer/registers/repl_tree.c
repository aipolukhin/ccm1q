#include "compiler_abi.h"
#include "compiler_operators.h"

int poll_break(void);
extern int poll_break_counter;
void repl_auto(unsigned int event_index, SdsExpression *load_parent, SdsExpression *address_node, int allow_direct);
void repl_tree(unsigned int event_index, SdsExpression *load_parent, int allow_direct)
{
  int opcode;

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( load_parent )
  {
    if ( load_parent->opcode == EXPR_INDIRECTION )
      repl_auto(event_index, load_parent, load_parent->left_operand, allow_direct);
    else
      repl_auto(event_index, 0, load_parent, allow_direct);
    opcode = (char)load_parent->opcode;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      repl_tree(event_index, load_parent->left_operand, allow_direct);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        repl_tree(event_index, load_parent->right_operand, allow_direct);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        repl_tree(event_index, load_parent->third_operand, allow_direct);
    }
  }
}
