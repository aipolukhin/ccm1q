/* Collect references used by a candidate expression. */
#include "compiler_abi.h"
#include "subexpression_analysis.h"
#include "compiler_operators.h"

extern void __cdecl add_orefs(SdsSubexpression *candidate, SdsExpression *expression);
extern SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpression *candidate, SdsSourceUseRecord *reference);
extern SdsSubexpressionReference *__cdecl copy_orefs(SdsSubexpression *candidate, const SdsSubexpressionOccurrence *occurrence);

extern char __cdecl ccm_template_error(char *message);
extern char str_add_orefs[];

void __cdecl add_orefs(SdsSubexpression *candidate, SdsExpression *expression)
{
  if (!expression)
    return;
  const SdsSubexpressionOccurrence *occurrence = expression->subexpression_occurrence;
  if (occurrence)
  {
    copy_orefs(candidate, occurrence);
    return;
  }

  if (expression->source_use)
    push_oref_pair(candidate, (SdsSourceUseRecord *)expression->source_use);
  int opcode = (signed char)expression->opcode;
  if (backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY)
  {
    add_orefs(candidate, (SdsExpression *)expression->value_or_left);
  }
  else if (backend_opcode_class_flags[opcode] & EXPR_CLASS_BINARY)
  {
    add_orefs(candidate, (SdsExpression *)expression->high_word_or_right);
    add_orefs(candidate, (SdsExpression *)expression->value_or_left);
  }
  else if (opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS)
  {
    ccm_template_error(str_add_orefs);
  }
}
