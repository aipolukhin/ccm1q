#include "compiler_abi.h"

int condition_code(SdsTypeHeader *condition, int jump_pair);
int set_statement_position(SdsSymbol *);
unsigned int emit_pending_label(unsigned int, unsigned int, int);
void emit_jump_to_label(int, unsigned int, char *Source);
int put_internal_label_line(unsigned int);
void emit_folded_exit(SdsSymbol *statement, SdsTypeHeader *condition, unsigned int target_label, char *branch_comment)
{
  unsigned int jump_pair[2] = { target_label, 0 };
  int branch_code = condition_code(condition, (int)jump_pair);
  if ( statement )
  {
    set_statement_position(statement);
    emit_pending_label(0, statement->generated_label, 1);
  }
  emit_jump_to_label(branch_code, target_label, branch_comment);
  if ( jump_pair[1] )
    put_internal_label_line(jump_pair[1]);
}
