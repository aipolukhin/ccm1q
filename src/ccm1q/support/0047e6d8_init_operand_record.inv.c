/* Inverse of init_operand_record (0047e6d8), from its code: the record's +0 0, +1 1, +2
   halfword -4, +0x0c and +0x10 0, +0x0a 10, +0x1c the word given; the value the word.  So
   those before are lost (any); now those and the value the word at +0x1c
   (inv_init_operand_record_holds: 1 when so, 0 not). */
#include "ccm1q_raw.h"
#include "inverse.h"
int inv_init_operand_record_holds(const unsigned char *record, int value)
{
  return !record[0] && record[1] == 1 && *(const short *)(record + 2) == -4 && !*(const int *)(record + 12) && !*(const int *)(record + 16) && record[10] == 10
         && *(const int *)(record + 28) == value;
}
