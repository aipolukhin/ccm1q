#include "compiler_abi.h"
void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use);

void __cdecl set_expression_use(SdsExpression *expression_or_null, void *source_use)
{
  if ( expression_or_null )
    expression_or_null->source_use = (unsigned int)source_use;
}
