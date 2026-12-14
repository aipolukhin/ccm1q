#include "expression_operands.h"

SdsExpression *effects_of(SdsExpression *expression)
{
  SdsExpression *pending = 0;
  SdsExpression *effects = only_effects(expression, &pending);

  if (!effects)
    return pending;
  effects->effects_before_value = pending;
  return effects;
}
