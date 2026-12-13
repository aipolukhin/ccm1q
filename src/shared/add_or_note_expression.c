#include "compiler_abi.h"
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
extern int single_expression_record;
extern int statement_kinds_seen;
extern SdsAction *__cdecl add_statement_expression(int);
extern int home_frames_off;
void __cdecl add_or_note_expression(int statement_tree);

void __cdecl add_or_note_expression(int statement_tree)
{
  if ( home_frames_off )
  {
    if ( !statement_kinds_seen )
      append_expression_sequence((SdsExpression **)&single_expression_record, (SdsExpression *)statement_tree);
  }
  else
  {
    add_statement_expression(statement_tree);
  }
}
