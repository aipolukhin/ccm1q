/* 004627b7 count_alias_use_26 (READ: the current handle's class use, its counter +0x26) */
#include "ccm1q_raw.h"
extern SdsSourceUseRecordCandidate *__cdecl add_alias_class_use(void *current_context, unsigned int alias_class) __asm__("FUN_00462709");
extern void *current_use_context __asm__("DAT_004b8790");
extern void __cdecl set_expression_use(SdsNodeCandidate *expression_or_null, void *source_use) __asm__("FUN_00461c06");
int __cdecl count_alias_use_26(unsigned int alias_class, SdsNodeCandidate *expression_or_null) __asm__("FUN_004627b7");

int __cdecl count_alias_use_26(unsigned int alias_class, SdsNodeCandidate *expression_or_null)
{
  int result; // eax
  SdsSourceUseRecordCandidate *source_use; // [esp+Ch] [ebp-4h]

  source_use = add_alias_class_use(current_use_context, alias_class);
  set_expression_use(expression_or_null, source_use);
  result = (char)source_use->class_definition_count_26 + 1;
  source_use->class_definition_count_26 = result;
  return result;
}
