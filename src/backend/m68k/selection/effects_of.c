#include "compiler_abi.h"

unsigned int only_effects(int, int *);
int effects_of(int effects_expression)
{
  int pending;
  int effects_found;

  pending = 0;
  effects_found = only_effects(effects_expression, &pending);
  if ( !effects_found )
    return pending;
  ((SdsExpression *)effects_found)->pending_effects = pending;
  return effects_found;
}
