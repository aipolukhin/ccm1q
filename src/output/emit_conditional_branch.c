#include "compiler_abi.h"
#include "assembly_output.h"

int condition_code(SdsTypeHeader *condition, int jump_pair);
void emit_conditional_branch(SdsTypeHeader *condition, unsigned int target_label, const char *branch_comment)
{
  unsigned int jump_pair[2] = { target_label, 0 };
  int branch_code = condition_code(condition, (int)jump_pair);
  emit_jump_to_label(branch_code, target_label, branch_comment);
  if ( jump_pair[1] )
    put_internal_label_line(jump_pair[1]);
}
