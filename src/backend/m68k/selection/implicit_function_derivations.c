#include "compiler_abi.h"

extern int implicit_derivations_cache;
int stack_top_mode(void);
int *allocate_derivation_table(int *, short);
int begin_parameter_scope(SdsSymbol *);
unsigned int *implicit_function_derivations(void)
{
  unsigned int *entry;
  unsigned int *table;

  if ( implicit_derivations_cache && !stack_top_mode() )
    return (unsigned int *)implicit_derivations_cache;
  allocate_derivation_table((int *)&table, 1);
  entry = table;
  *table = 2;
  entry[1] = begin_parameter_scope(0);
  if ( !stack_top_mode() )
    implicit_derivations_cache = (int)table;
  return table;
}
