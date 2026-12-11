/* 0040b7cf has_side_effects (READ: a pending list (+0x10), class flags 0x86, a volatile read (ispvol), opcodes 32/33/92/93; operands by class 0x20/0x40, conditionals) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl ispvol(int) __asm__("FUN_00485f64");
extern int __cdecl ccm1q_table_failure(char *Format, int) __asm__("FUN_0048f790");
extern char str_has_effects[] __asm__("s_has_effects_%d_004a1ab8");
int __cdecl has_side_effects(int tree) __asm__("FUN_0040b7cf");

int __cdecl has_side_effects(int tree)
{
  int visited_opcode; // [esp+10h] [ebp-4h]

  if ( !tree )
    return 0;
  if ( *(_DWORD *)(tree + 16) )
    return 1;
  visited_opcode = *(char *)(tree + 10);
  if ( (backend_opcode_class_flags[visited_opcode] & 0x10) != 0 )
    return 0;
  if ( (backend_opcode_class_flags[visited_opcode] & 0x86) != 0
    || visited_opcode == 19 && ispvol(*(_DWORD *)(tree + 28))
    || visited_opcode == 32
    || visited_opcode == 92
    || visited_opcode == 93
    || visited_opcode == 33 )
  {
    return 1;
  }
  if ( (backend_opcode_class_flags[visited_opcode] & 0x20) != 0 )
    return has_side_effects(*(_DWORD *)(tree + 28));
  if ( (backend_opcode_class_flags[visited_opcode] & 0x40) != 0 )
  {
    if ( has_side_effects(*(_DWORD *)(tree + 28)) )
      return 1;
    else
      return has_side_effects(*(_DWORD *)(tree + 32));
  }
  else if ( visited_opcode == 96 || visited_opcode == 97 )
  {
    if ( has_side_effects(*(_DWORD *)(tree + 32)) )
    {
      return 1;
    }
    else
    {
      if ( !has_side_effects(*(_DWORD *)(tree + 36)) )
        return has_side_effects(*(_DWORD *)(tree + 28));
      return 1;
    }
  }
  else
  {
    return ccm1q_table_failure(str_has_effects, visited_opcode);
  }
}
