/* 00491c33 set_word_4b59c4 (READ: the halfword DAT_004b59c4 set to 1 (read_options_file)) */
#include "ccm1q_raw.h"
extern __int16 pool_disk_disabled __asm__("DAT_004b59c4");
void set_word_4b59c4() __asm__("FUN_00491c33");

void set_word_4b59c4()
{
  pool_disk_disabled = 1;
}
