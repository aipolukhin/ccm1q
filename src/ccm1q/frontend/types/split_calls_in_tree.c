#include "compiler_abi.h"
extern unsigned int __cdecl find_argument_sequence(int, unsigned char *);
extern unsigned int __cdecl split_argument_sequence(unsigned int, int, unsigned int, unsigned int);
int __cdecl split_calls_in_tree(unsigned int *block_slot, int split_item, int tree);

int __cdecl split_calls_in_tree(unsigned int *block_slot, int split_item, int tree)
{
  int split_any;
  int sequence;
  unsigned char marked_byte[4];

  sequence = find_argument_sequence(tree, marked_byte);
  if ( marked_byte[0] )
  {
    *(unsigned char *)(split_item + 20) |= 4u;
    split_any = 1;
  }
  else
  {
    split_any = 0;
  }
  if ( sequence )
  {
    split_any = 1;
    *block_slot = split_argument_sequence(*block_slot, split_item, *(unsigned int *)(sequence + 28), 0);
    split_calls_in_tree(block_slot, split_item, *(unsigned int *)(sequence + 32));
    *(unsigned char *)(sequence + 10) = 31;
    *(unsigned int *)(sequence + 28) = *(unsigned int *)(sequence + 32);
  }
  return split_any;
}
