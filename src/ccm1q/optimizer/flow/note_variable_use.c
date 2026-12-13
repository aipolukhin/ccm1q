#include "compiler_abi.h"
extern void *current_use_context;
extern SdsExpression *__cdecl make_variable_node(int);
extern SdsSourceScopeOwner *__cdecl ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
extern char __cdecl alias_access_kind(int, SdsTypeHeader *type_header);
extern void __cdecl set_owner_access(int, char, unsigned int *, SdsExpression *expression, unsigned int *);
extern unsigned int operand_cost_by_class[42];
extern void __cdecl note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);
void __cdecl note_variable_use(void *current_context, void *source_record);

void __cdecl note_variable_use(void *current_context, void *source_record)
{
  SdsSourceScopeOwner *owner_or_null;
  SdsExpression *expression;
  char access_kind;

  current_use_context = current_context;
  expression = make_variable_node((int)source_record);
  owner_or_null = ccm_get_expression_owner(expression, 4, source_record);
  access_kind = alias_access_kind((int)source_record, (SdsTypeHeader *)source_record + 3);
  set_owner_access((int)owner_or_null, access_kind, &operand_cost_by_class[2 * access_kind], 0, 0);
  note_use_related(expression, owner_or_null, 0);
}
