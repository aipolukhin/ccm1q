#include "compiler_abi.h"
extern unsigned int __cdecl add_sclife(int, int, int, int, unsigned int);
extern unsigned int __cdecl add_lifetime_label(int, unsigned int, int, int, int);
int __cdecl add_location_life(int variable, int home_class, int home_value, int event);

int __cdecl add_location_life(int variable, int home_class, int home_value, int event)
{
  int result;

  result = add_sclife(variable, home_class, home_value, event, 0);
  if ( result )
  {
    if ( (*(unsigned char *)(variable + 8) & 8) != 0 )
      *(unsigned int *)(result + 8) |= 8u;
    else
      return add_lifetime_label(result, *(unsigned int *)(result + 44), home_class, home_value, variable);
  }
  return result;
}
