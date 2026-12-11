/* 00480b70 select_cpu_tables_480b70 (READ: by the target cpu flags DAT_004bd3fc: the table selections of 00480be4..00480ce7, and 00480cbe under flag 0x80 of DAT_004bd3f4) */
#include "ccm1q_raw.h"
extern int select_table_4b023c(void) __asm__("FUN_00480be4");
extern char target_cpu_flags __asm__("DAT_004bd3fc");
extern int select_tables_4b0ef8(void) __asm__("FUN_00480bf9");
extern int select_tables_4b1058(void) __asm__("FUN_00480c2d");
extern int select_tables_4b11c0(void) __asm__("FUN_00480c61");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern int select_table_4b1d8c(void) __asm__("FUN_00480c94");
extern int select_table_4b23a0(void) __asm__("FUN_00480ca9");
extern int select_table_4b2458(void) __asm__("FUN_00480ce7");
extern int select_table_4b105c(void) __asm__("FUN_00480c18");
extern int select_table_4b11c4(void) __asm__("FUN_00480c4c");
extern char ccm1q_ref_004bd3fd __asm__("DAT_004bd3fc+1");
extern __int16 target_option_word __asm__("DAT_004bd3f4");
extern int select_fbcc_condition_rules(void) __asm__("FUN_00480cbe");
__int16 select_cpu_tables_480b70() __asm__("FUN_00480b70");

__int16 select_cpu_tables_480b70()
{
  __int16 result; // ax

  if ( target_cpu_flags < 0 )
    select_table_4b023c();
  if ( target_cpu_flags_3 < 0 )
  {
    select_tables_4b0ef8();
    select_tables_4b1058();
    select_tables_4b11c0();
  }
  if ( (ccm1q_ref_004bd3fd & 0x40) != 0 )
  {
    select_table_4b1d8c();
    select_table_4b23a0();
    select_table_4b2458();
    select_table_4b105c();
    select_table_4b11c4();
  }
  result = target_option_word;
  if ( (target_option_word & 0x80u) != 0 )
    return select_fbcc_condition_rules();
  return result;
}
