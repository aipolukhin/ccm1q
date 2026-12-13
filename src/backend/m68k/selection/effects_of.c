#include "compiler_abi.h"
extern unsigned int __cdecl only_effects(int, int *);
int __cdecl effects_of(int effects_expression);

int __cdecl effects_of(int effects_expression)
{
  int pending;
  int effects_found;

  pending = 0;
  effects_found = only_effects(effects_expression, &pending);
  if ( !effects_found )
    return pending;
  *(unsigned int *)(effects_found + 16) = pending;
  return effects_found;
}
