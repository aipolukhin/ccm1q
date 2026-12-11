/* 00476376. Collect references used by a candidate expression. */
#include "ccm1q_raw.h"
#include "subexpression_analysis.h"

extern void __cdecl add_orefs(SdsSubexpressionCandidate *candidate, SdsNodeCandidate *expression) __asm__("FUN_00476376");
extern SdsSubexpressionReference *__cdecl push_oref_pair(SdsSubexpressionCandidate *candidate, SdsSourceUseRecordCandidate *reference) __asm__("FUN_0047646a");
extern SdsSubexpressionReference *__cdecl copy_orefs(SdsSubexpressionCandidate *candidate, const SdsSubexpressionOccurrence *occurrence) __asm__("FUN_004764a7");

extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_add_orefs[] __asm__("s_add_orefs_004ae180");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");

void __cdecl add_orefs(SdsSubexpressionCandidate *candidate, SdsNodeCandidate *expression)
{
  if (!expression)
    return;
  const SdsSubexpressionOccurrence *occurrence = node_subexpression_occurrence(expression);
  if (occurrence)
  {
    copy_orefs(candidate, occurrence);
    return;
  }

  if (expression->source_use_14)
    push_oref_pair(candidate, (SdsSourceUseRecordCandidate *)expression->source_use_14);
  int opcode = (signed char)expression->opcode;
  if (backend_opcode_class_flags[opcode] & 0x20)
  {
    add_orefs(candidate, (SdsNodeCandidate *)expression->value_or_left_1c);
  }
  else if (backend_opcode_class_flags[opcode] & 0x40)
  {
    add_orefs(candidate, (SdsNodeCandidate *)expression->value_hi_or_right_20);
    add_orefs(candidate, (SdsNodeCandidate *)expression->value_or_left_1c);
  }
  else if (opcode == 96 || opcode == 97)
  {
    ccm_template_error(str_add_orefs);
  }
}
