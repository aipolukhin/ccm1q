#include "compiler_abi.h"
#include "object_uses.h"

void set_expression_use(SdsExpression *expression, SdsSourceUseRecord *source_use)
{
  if ( expression )
    expression->source_use = source_use;
}
