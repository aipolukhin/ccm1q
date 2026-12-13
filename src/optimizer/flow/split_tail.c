#include "compiler_abi.h"
extern int new_block();
extern void __cdecl replace_in_successor_preds(int *, int *);
extern void __cdecl add_predecessor(int, int);
extern int __cdecl bbc_hascode(int);
int __cdecl split_tail(int block, int merge_action);

int __cdecl split_tail(int block, int merge_action)
{
  unsigned int *before_merge;
  int branch_block;
  int block_end;
  int branch_end;

  branch_block = new_block();
  *(unsigned int *)(branch_block + 56) = 0;
  *(unsigned char *)(branch_block + 36) = *(unsigned char *)(block + 36);
  *(unsigned int *)(branch_block + 4) |= 0x20Au;
  *(unsigned char *)(block + 36) = 1;
  *(unsigned int *)(branch_block + 40) = *(unsigned int *)(block + 40);
  *(unsigned int *)(branch_block + 44) = *(unsigned int *)(block + 44);
  *(unsigned int *)(branch_block + 48) = *(unsigned int *)(block + 48);
  *(unsigned int *)(branch_block + 52) = *(unsigned int *)(block + 52);
  branch_end = *(unsigned int *)(branch_block + 20);
  block_end = *(unsigned int *)(block + 20);
  before_merge = *(unsigned int **)(merge_action + 4);
  if ( before_merge )
    *before_merge = branch_end;
  else
    *(unsigned int *)(block + 16) = branch_end;
  *(unsigned int *)(branch_end + 4) = before_merge;
  *(unsigned int *)(block + 20) = branch_end;
  *(unsigned int *)(merge_action + 4) = 0;
  *(unsigned int *)(branch_block + 16) = merge_action;
  *(unsigned int *)(branch_block + 20) = block_end;
  *(unsigned int *)branch_block = *(unsigned int *)block;
  *(unsigned int *)block = branch_block;
  replace_in_successor_preds((int *)block, (int *)branch_block);
  add_predecessor(branch_block, block);
  bbc_hascode(branch_block);
  bbc_hascode(block);
  return branch_block;
}
