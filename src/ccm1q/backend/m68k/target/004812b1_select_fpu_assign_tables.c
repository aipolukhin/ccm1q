/* 004812b1 select_fpu_assign_tables (READ: init_target_description, when target_cpu_flags & 2: the FPU assignment rules (select_fpu_assign_rules) and conversion rules (copy_fpu_conversion_rules). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern __int16 select_fpu_assign_rules() __asm__("FUN_004812c6");
extern _DWORD *copy_fpu_conversion_rules() __asm__("FUN_0048135e");
_DWORD *select_fpu_assign_tables() __asm__("FUN_004812b1");

_DWORD *select_fpu_assign_tables()
{
  select_fpu_assign_rules();
  return copy_fpu_conversion_rules();
}
