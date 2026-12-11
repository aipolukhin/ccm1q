/* Inverse of test_and_mark_binding (004035da), from its code: the binding's symbol (+0x18)
   byte +0x14's bit 0x20 is the value and is set.  So the value gives the bit before (0x20
   set, 0 clear); 1 when the bit is set after, else 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_test_and_mark_binding(const unsigned char *binding, int value, int *bit_before)
{
  const unsigned char *symbol = *(const unsigned char *const *)(binding + 24);
  *bit_before = value == 0x20;
  return (symbol[20] & 0x20) && (value == 0 || value == 0x20);
}
