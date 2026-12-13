#include "compiler_abi.h"
extern int __cdecl chkalias(int, int);
int __cdecl statements_alias(int first_item, int second_item);

int __cdecl statements_alias(int first_item, int second_item)
{
  int second_alias_class;
  int *second_reference;
  unsigned int *first_reference;

  for ( second_reference = *(int **)(second_item + 28); second_reference && !*((unsigned char *)second_reference + 39); second_reference = (int *)*second_reference )
    ;
  if ( second_reference )
  {
    second_alias_class = second_reference[3];
    for ( first_reference = *(unsigned int **)(first_item + 28); first_reference; first_reference = (unsigned int *)*first_reference )
    {
      if ( first_reference[3] && chkalias(second_alias_class, first_reference[3]) )
        return 1;
    }
  }
  return 0;
}
