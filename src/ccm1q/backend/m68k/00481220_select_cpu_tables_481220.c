/* 00481220 select_cpu_tables_481220 (READ: by the target cpu flags DAT_004bd3fc: the sign bit: select_tables_4b3998 and 4b42cc; flag 0x40 of +1: select_tables_4b42ec) */
#include "ccm1q_raw.h"
extern void select_tables_4b3998() __asm__("FUN_00481254");
extern void select_tables_4b42cc() __asm__("FUN_00481292");
extern char target_cpu_flags __asm__("DAT_004bd3fc");
extern void select_tables_4b42ec() __asm__("FUN_00481273");
extern char ccm1q_ref_004bd3fd __asm__("DAT_004bd3fc+1");
void select_cpu_tables_481220() __asm__("FUN_00481220");

void select_cpu_tables_481220()
{
  if ( target_cpu_flags < 0 )
  {
    select_tables_4b3998();
    select_tables_4b42cc();
  }
  if ( (ccm1q_ref_004bd3fd & 0x40) != 0 )
    select_tables_4b42ec();
}
