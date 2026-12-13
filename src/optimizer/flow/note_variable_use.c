#include "compiler_abi.h"
#include "object_uses.h"

extern void *current_use_context;
SdsExpression *make_variable_node(int);
SdsSourceScopeOwner *ccm_get_expression_owner(SdsExpression *expression, signed char flags, void *source_record);
char alias_access_kind(int, SdsTypeHeader *type_header);
void note_use_related(SdsExpression *expression, SdsSourceScopeOwner *owner_or_null, unsigned int mode);
void note_variable_use(SdsSourceStatement *current_context, SdsSymbol *source_record)
{
  SdsSourceScopeOwner *owner_or_null;
  SdsExpression *expression;
  char access_kind;

  current_use_context = current_context;
  expression = make_variable_node((int)source_record);
  owner_or_null = ccm_get_expression_owner(expression, 4, source_record);
  access_kind = alias_access_kind((int)source_record, &source_record->type_header);
  set_owner_access(owner_or_null, access_kind, &operand_cost_by_class[access_kind], 0, 0);
  note_use_related(expression, owner_or_null, 0);
}
