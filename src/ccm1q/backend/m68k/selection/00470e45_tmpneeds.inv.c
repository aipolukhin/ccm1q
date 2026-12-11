/* Inverse of tmpneeds (00470e45), from its switch: selectors 1..8 give their eight tables;
   9 gives table 1 and sets the special table mode (DAT_004bcd10) to 1; other selectors
   go to the failure message (outside).  So table k is selector k, and table 1 with the
   mode 1 also selector 9 (the mode before any; selector 1 leaves it as it was). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern void *requirement_table_1[] __asm__("PTR_PTR_004ab4c8");
extern void *requirement_table_2[] __asm__("PTR_PTR_004ab4d8");
extern void *requirement_table_3[] __asm__("PTR_PTR_004ab500");
extern void *requirement_table_4[] __asm__("PTR_PTR_004ab530");
extern void *requirement_table_5[] __asm__("PTR_PTR_004ab558");
extern void *requirement_table_6[] __asm__("PTR_PTR_004ab4e8");
extern void *requirement_table_7[] __asm__("PTR_PTR_004ab518");
extern void *requirement_table_8[] __asm__("PTR_PTR_004ab4d0");
extern char special_table_mode_inverse __asm__("DAT_004bcd10");

int inv_tmpneeds(const void *table, int selectors[2])
{
  static void **const tables[8] = {requirement_table_1, requirement_table_2, requirement_table_3, requirement_table_4,
                                   requirement_table_5, requirement_table_6, requirement_table_7, requirement_table_8};
  int k, n = 0;
  for ( k = 0; k < 8; ++k )
    if ( table == tables[k] )
      selectors[n++] = k + 1;
  if ( table == requirement_table_1 && special_table_mode_inverse == 1 )
    selectors[n++] = 9;
  return n;
}
