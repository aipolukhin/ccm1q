#include "compiler_abi.h"
#include "fold_analysis.h"

int chkalias(int, int);

int statements_alias(const SdsSourceStatement *first, const SdsSourceStatement *second)
{
  int second_alias_class;
  const SdsSourceUseRecord *second_reference;
  const SdsSourceUseRecord *first_reference;

  for ( second_reference = second->first_use; second_reference && !second_reference->implicit_alias_definition_count; second_reference = second_reference->next )
    ;
  if ( second_reference )
  {
    second_alias_class = second_reference->alias_class;
    for ( first_reference = first->first_use; first_reference; first_reference = first_reference->next )
    {
      if ( first_reference->alias_class && chkalias(second_alias_class, first_reference->alias_class) )
        return 1;
    }
  }
  return 0;
}
