#include "compiler_abi.h"
int __cdecl is_flagged_variable_indirection(int node_address);

int __cdecl is_flagged_variable_indirection(int node_address)
{
  int address_expression;

  if ( !node_address )
    return 0;
  if ( *(unsigned char *)(node_address + 10) == 19 )
  {
    address_expression = *(unsigned int *)(node_address + 28);
    if ( *(unsigned char *)(address_expression + 10) == 9 && (*(unsigned char *)(*(unsigned int *)(address_expression + 28) + 10) & 0x40) != 0 )
      return 1;
  }
  return 0;
}
