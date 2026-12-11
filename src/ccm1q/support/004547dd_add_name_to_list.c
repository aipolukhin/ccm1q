/* 004547dd add_name_to_list (READ: while the named list is kept (DAT_004a7b78, reset_name_list): an internal symbol of the name (ccm_create_internal_symbol, class 0) flagged 8 pushed on the list (its +0x20 the old head DAT_004b8688); name_in_list reads it (#pragma noreturn). Restored in Phase 3.) */
#include "ccm1q_raw.h"
extern char name_list_kept __asm__("DAT_004a7b78");
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int) __asm__("FUN_004291f5");
extern int name_list_head __asm__("DAT_004b8688");
int __cdecl add_name_to_list(char *name) __asm__("FUN_004547dd");

int __cdecl add_name_to_list(char *name)
{
  int result; // eax
  int record; // [esp+Ch] [ebp-8h]
  int created; // [esp+10h] [ebp-4h] BYREF

  result = name_list_kept;
  if ( name_list_kept )
  {
    ccm_create_internal_symbol(&created, name, 0, 0);
    record = created;
    *(_DWORD *)(created + 8) |= 8u;
    *(_DWORD *)(record + 32) = name_list_head;
    name_list_head = created;
    return created;
  }
  return result;
}
