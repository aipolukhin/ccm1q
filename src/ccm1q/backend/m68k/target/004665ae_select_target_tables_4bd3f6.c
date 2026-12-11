/* 004665ae select_target_tables_4bd3f6 (READ: with flag 2 of DAT_004bd3f6: select_tables_4aa190 and select_table_4aa0dc) */
#include "ccm1q_raw.h"
extern __int16 target_option_word_2 __asm__("DAT_004bd3f6");
extern int select_tables_4aa190(void) __asm__("FUN_004665e8");
extern int select_table_4aa0dc(void) __asm__("FUN_004665d3");
__int16 select_target_tables_4bd3f6() __asm__("FUN_004665ae");

__int16 select_target_tables_4bd3f6()
{
  __int16 result; // ax

  result = target_option_word_2;
  if ( (target_option_word_2 & 2) != 0 )
  {
    select_tables_4aa190();
    return select_table_4aa0dc();
  }
  return result;
}
