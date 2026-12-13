#include "compiler_abi.h"
#include "compiler_operators.h"
#include "register_reuse.h"

void spill_record_close(SdsSpillBookkeeping *record);
extern SdsSpillBookkeeping *spill_open_records;
void close_call_spills(SdsExpression *tree)
{
  int visited_opcode;

  if ( spill_open_records && tree )
  {
    visited_opcode = (signed char)tree->opcode;
    if ( visited_opcode == EXPR_INDIRECTION && (tree->flags & 1u) != 0 )
    {
      spill_record_close(tree->spill_record);
    }
    else if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      close_call_spills((SdsExpression *)tree->value_or_left);
      if ( spill_open_records )
      {
        if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_UNARY) != 0 || (close_call_spills((SdsExpression *)tree->high_word_or_right), spill_open_records) )
        {
          if ( visited_opcode == EXPR_CONDITIONAL || visited_opcode == EXPR_CONDITIONAL_EFFECTS )
            close_call_spills((SdsExpression *)tree->flags_or_third);
        }
      }
    }
  }
}
