/* 0045630d requeue_def_class_one (READ: a block's statements of class 1 (+0x48) queued again (queue_by_def_class)) */
#include "ccm1q_raw.h"
extern int __cdecl queue_by_def_class(int a1) __asm__("FUN_00455f44");
int __cdecl requeue_def_class_one(int flow_block) __asm__("FUN_0045630d");

int __cdecl requeue_def_class_one(int flow_block)
{
  int result; // eax
  int statement_record; // [esp+Ch] [ebp-4h]

  result = *(_DWORD *)(flow_block + 24);
  for ( statement_record = result; statement_record; statement_record = result )
  {
    if ( *(_BYTE *)(statement_record + 72) == 1 )
      queue_by_def_class(statement_record);
    result = *(_DWORD *)(statement_record + 4);
  }
  return result;
}
