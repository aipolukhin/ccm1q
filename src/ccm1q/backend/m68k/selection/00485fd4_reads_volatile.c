/* 00485fd4 reads_volatile (READ: a tree reads a volatile object (ispvol of indirections, qualifier test 0x80/2), polling the break counter) */
#include "ccm1q_raw.h"
extern int poll_break(void) __asm__("FUN_0048e538");
extern int poll_break_counter __asm__("DAT_004bedc0");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern BOOL __cdecl header_is_pointer(int a1) __asm__("FUN_00485bb3");
extern _DWORD __cdecl ispvol(_DWORD *) __asm__("FUN_00485f64");
extern int __cdecl ccm_qualifier_test(_BYTE *a1, int a2, int a3) __asm__("FUN_00485dc3");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl reads_volatile(int tree) __asm__("FUN_00485fd4");

int __cdecl reads_volatile(int tree)
{
  _DWORD pointed_type[2]; // [esp+10h] [ebp-Ch] BYREF
  int visited_opcode; // [esp+18h] [ebp-4h]

  if ( (unsigned int)++poll_break_counter >= 0x32 )
    poll_break();
  if ( !tree )
    return 0;
  if ( *(_BYTE *)(tree + 10) == 19 )
  {
    copy_words8(pointed_type, *(_DWORD **)(tree + 28));
    if ( header_is_pointer((int)pointed_type) ? ispvol(pointed_type) : ccm_qualifier_test((_BYTE *)tree, 128, 2) )
      return 1;
  }
  visited_opcode = *(char *)(tree + 10);
  if ( (backend_opcode_class_flags[visited_opcode] & 0x10) != 0 )
    return ccm_qualifier_test((_BYTE *)tree, 128, 2);
  if ( reads_volatile(*(_DWORD *)(tree + 28)) )
    return 1;
  if ( (backend_opcode_class_flags[visited_opcode] & 0x20) == 0 && reads_volatile(*(_DWORD *)(tree + 32)) )
    return 1;
  if ( visited_opcode == 96 || visited_opcode == 97 )
    return reads_volatile(*(_DWORD *)(tree + 36));
  else
    return ccm_qualifier_test((_BYTE *)tree, 128, 2);
}
