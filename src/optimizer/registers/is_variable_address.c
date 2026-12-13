/* VAR, ADD(CONST, VAR) or ADD(VAR, CONST); marks the entry +8 |= 0x800000 */
#include "compiler_abi.h"
int __cdecl is_variable_address(int node, unsigned int *entry_out);

int __cdecl is_variable_address(int node, unsigned int *entry_out)
{
  int variable;

  variable = node;
  if ( *(unsigned char *)(node + 10) == 9
    || *(unsigned char *)(node + 10) == 72
    && *(unsigned char *)(*(unsigned int *)(node + 28) + 10) == 8
    && (variable = *(unsigned int *)(node + 32), *(unsigned char *)(variable + 10) == 9)
    || *(unsigned char *)(node + 10) == 72
    && *(unsigned char *)(*(unsigned int *)(node + 32) + 10) == 8
    && (variable = *(unsigned int *)(node + 28), *(unsigned char *)(variable + 10) == 9) )
  {
    if ( entry_out )
      *entry_out = *(unsigned int *)(variable + 28);
    *(unsigned int *)(*(unsigned int *)(variable + 28) + 8) |= 0x800000u;
    return 1;
  }
  else
  {
    if ( entry_out )
      *entry_out = 0;
    return 0;
  }
}
