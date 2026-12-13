#include "compiler_abi.h"
#include "compiler_operators.h"
extern int poll_break();
extern int poll_break_counter;
extern void __cdecl repl_auto(unsigned int event_index, SdsExpression *load_parent, SdsExpression *address_node, int allow_direct);
void __cdecl repl_tree(unsigned int event_index, SdsExpression *load_parent, int allow_direct);

void __cdecl repl_tree(unsigned int event_index, SdsExpression *load_parent, int allow_direct)
{
  int opcode;

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( load_parent )
  {
    if ( load_parent->opcode == EXPR_INDIRECTION )
      repl_auto(event_index, load_parent, (SdsExpression *)load_parent->value_or_left, allow_direct);
    else
      repl_auto(event_index, 0, load_parent, allow_direct);
    opcode = (char)load_parent->opcode;
    if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      repl_tree(event_index, (SdsExpression *)load_parent->value_or_left, allow_direct);
      if ( (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY) == 0 )
        repl_tree(event_index, (SdsExpression *)load_parent->high_word_or_right, allow_direct);
      if ( opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS )
        repl_tree(event_index, (SdsExpression *)load_parent->flags_or_third, allow_direct);
    }
  }
}
