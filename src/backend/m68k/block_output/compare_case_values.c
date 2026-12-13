#include "compiler_abi.h"
int __cdecl compare_case_values(unsigned int *case_first, unsigned int *case_second);

int __cdecl compare_case_values(unsigned int *case_first, unsigned int *case_second)
{
  if ( *case_second >= *case_first )
    return *case_second != *case_first;
  else
    return -1;
}
