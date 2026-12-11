/* 00485255 reuse_register_value (READ: a node equal to a reuse entry's expression (no volatile seen) replaced by that entry's register (004851e0)) */
#include "ccm1q_raw.h"
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern int compare_saw_volatile __asm__("DAT_004bb8ac");
extern int __cdecl claim_reused_register(int a1, __int16 a2, int a3) __asm__("FUN_004851e0");
extern int __cdecl ccm_same_expression(int a1, int a2) __asm__("FUN_004848f7");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl reuse_register_value(int node) __asm__("FUN_00485255");

void __cdecl reuse_register_value(int node)
{
  int entry; // [esp+10h] [ebp-8h]

  if ( reuse_entries && (backend_opcode_class_flags[*(char *)(node + 10)] & 0x10) == 0 )
  {
    for ( entry = reuse_entries; entry; entry = *(_DWORD *)entry )
    {
      compare_saw_volatile = 0;
      if ( ccm_same_expression(node, *(_DWORD *)(entry + 12)) && !compare_saw_volatile )
      {
        claim_reused_register(node, *(_WORD *)(entry + 8), 1);
        return;
      }
    }
  }
}
