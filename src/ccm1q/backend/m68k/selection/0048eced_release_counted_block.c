/* 0048eced release_counted_block (READ: the allocated byte count lowered by the size, the block freed) */
#include "ccm1q_raw.h"
extern int allocated_bytes __asm__("DAT_004bb910");
extern void __cdecl ccm1q_ref_00497a60(void *Block) __asm__("FUN_00497a60");
void __cdecl release_counted_block(int unused, void *block, int block_size) __asm__("FUN_0048eced");

void __cdecl release_counted_block(int unused, void *block, int block_size)
{
  allocated_bytes -= block_size;
  ccm1q_ref_00497a60(block);
}
