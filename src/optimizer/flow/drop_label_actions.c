#include "compiler_abi.h"
extern unsigned int *__cdecl unlink_action(int, int *);
int __cdecl drop_label_actions(int block);

int __cdecl drop_label_actions(int block)
{
  int result;
  int label_symbol;
  int next_action;
  int action;

  result = *(unsigned int *)(block + 16);
  for ( action = result; action; action = next_action )
  {
    next_action = *(unsigned int *)action;
    if ( *(unsigned char *)(action + 21) == 5 )
    {
      label_symbol = *(unsigned int *)(action + 24);
      if ( *(unsigned char *)(label_symbol + 20) == 20 )
      {
        *(unsigned int *)(label_symbol + 8) |= 8u;
        unlink_action(block, (int *)action);
      }
      else
      {
        *(unsigned short *)(label_symbol + 18) = 0;
      }
    }
    result = next_action;
  }
  return result;
}
