#include "compiler_abi.h"
#include "ir_actions.h"

void append_expression_sequence(SdsExpression **, SdsExpression *);
extern int statement_kinds_seen;
extern int home_frames_off;
void add_or_note_expression(SdsExpression *statement_tree)
{
  if ( home_frames_off )
  {
    if ( !statement_kinds_seen )
      append_expression_sequence(&single_expression_record, statement_tree);
  }
  else
  {
    add_statement_expression(statement_tree);
  }
}
