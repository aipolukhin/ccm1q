/* 0048168b close_call_spills (READ: closes the spill records of the tree's flagged calls (spill_record_close) while records are open) */
#include "ccm1q_raw.h"
extern void __cdecl spill_record_close(SdsSpillBookkeepingCandidate *record) __asm__("FUN_004815c2");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern SdsSpillBookkeepingCandidate *spill_open_records __asm__("DAT_004b9d38");
void __cdecl close_call_spills(int tree) __asm__("FUN_0048168b");

void __cdecl close_call_spills(int tree)
{
  int visited_opcode; // [esp+10h] [ebp-4h]

  if ( spill_open_records && tree )
  {
    visited_opcode = *(char *)(tree + 10);
    if ( visited_opcode == 19 && (*(_WORD *)(tree + 8) & 1) != 0 )
    {
      spill_record_close(*(SdsSpillBookkeepingCandidate **)(tree + 40));
    }
    else if ( (backend_opcode_class_flags[visited_opcode] & 0x10) == 0 )
    {
      close_call_spills(*(_DWORD *)(tree + 28));
      if ( spill_open_records )
      {
        if ( (backend_opcode_class_flags[visited_opcode] & 0x20) != 0 || (close_call_spills(*(_DWORD *)(tree + 32)), spill_open_records) )
        {
          if ( visited_opcode == 96 || visited_opcode == 97 )
            close_call_spills(*(_DWORD *)(tree + 36));
        }
      }
    }
  }
}
