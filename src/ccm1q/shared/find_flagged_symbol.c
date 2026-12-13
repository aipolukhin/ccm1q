#include "compiler_abi.h"
int __cdecl find_flagged_symbol(int node, int symbol_out, int flags_mask);

int __cdecl find_flagged_symbol(int node, int symbol_out, int flags_mask)
{
  int inner_symbol;
  int node_view;

  node_view = node;
  if ( *(unsigned char *)(node + 10) == 19 )
  {
    if ( find_flagged_symbol(*(unsigned int *)(node_view + 28), &inner_symbol, flags_mask) == 1 )
    {
      *(unsigned int *)symbol_out = inner_symbol;
      return 2;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    if ( *(unsigned char *)(node_view + 10) == 9 )
    {
      *(unsigned int *)symbol_out = *(unsigned int *)(node_view + 28);
    }
    else if ( *(unsigned char *)(node_view + 10) == 72
           && *(unsigned char *)(*(unsigned int *)(node_view + 28) + 10) == 8
           && *(unsigned char *)(*(unsigned int *)(node_view + 32) + 10) == 9 )
    {
      *(unsigned int *)symbol_out = *(unsigned int *)(*(unsigned int *)(node + 32) + 28);
    }
    else
    {
      node_view = node;
      if ( *(unsigned char *)(node + 10) != 72
        || *(unsigned char *)(*(unsigned int *)(node_view + 32) + 10) != 8
        || *(unsigned char *)(*(unsigned int *)(node_view + 28) + 10) != 9 )
      {
        return 0;
      }
      *(unsigned int *)symbol_out = *(unsigned int *)(*(unsigned int *)(node + 28) + 28);
    }
    return (*(unsigned int *)(*(unsigned int *)symbol_out + 8) & flags_mask) != 0;
  }
}
