#include "compiler_abi.h"
#include "compiler_operators.h"
extern void __cdecl spill_record_close(SdsSpillBookkeeping *record);
extern SdsSpillBookkeeping *spill_open_records;
void __cdecl close_call_spills(int tree);

void __cdecl close_call_spills(int tree)
{
  int visited_opcode;

  if ( spill_open_records && tree )
  {
    visited_opcode = (char)((const SdsExpression *)tree)->opcode;
    if ( visited_opcode == EXPR_INDIRECTION && (*(unsigned short *)(tree + 8) & 1) != 0 )
    {
      spill_record_close(*(SdsSpillBookkeeping **)(tree + 40));
    }
    else if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_LEAF) == 0 )
    {
      close_call_spills(*(unsigned int *)(tree + 28));
      if ( spill_open_records )
      {
        if ( (backend_opcode_class_flags[visited_opcode] & EXPR_CLASS_UNARY) != 0 || (close_call_spills(*(unsigned int *)(tree + 32)), spill_open_records) )
        {
          if ( visited_opcode == EXPR_CONDITIONAL || visited_opcode == EXPR_CONDITIONAL_EFFECTS )
            close_call_spills(*(unsigned int *)(tree + 36));
        }
      }
    }
  }
}
