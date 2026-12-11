/* 004547c1 reset_name_list (READ: the named record list DAT_004b8688 emptied and DAT_004a7b78 (the list kept) set (begin_unit)) */
#include "ccm1q_raw.h"
extern int name_list_head __asm__("DAT_004b8688");
extern char name_list_kept __asm__("DAT_004a7b78");
void reset_name_list() __asm__("FUN_004547c1");

void reset_name_list()
{
  name_list_head = 0;
  name_list_kept = 1;
}
