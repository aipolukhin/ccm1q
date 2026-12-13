#include "compiler_abi.h"
extern SdsSourceUseRecord *__cdecl add_alias_class_use(void *current_context, unsigned int alias_class);
extern void *current_use_context;
extern void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use);
int __cdecl note_alias_implicit_definition(unsigned int alias_class, SdsExpression *expression);

int __cdecl note_alias_implicit_definition(unsigned int alias_class, SdsExpression *expression)
{
  int result;
  SdsSourceUseRecord *source_use;

  source_use = add_alias_class_use(current_use_context, alias_class);
  set_expression_use(expression, source_use);
  result = source_use->implicit_alias_definition_count + 1;
  source_use->implicit_alias_definition_count = result;
  return result;
}
