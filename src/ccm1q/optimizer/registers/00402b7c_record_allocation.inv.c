/* Inverse of record_allocation (00402b7c), from its code: (opt_5b: "Allocating: ", the
   binding's hex word, ", reg=%s" of the register for class 97 or ", offset=%ld", on
   stdout) a binding gets its +0x30 bit 1, the class (+0x5c) and the value (+0x58) and is
   appended to the allocation list (append_allocation).  So the binding after gives the
   arguments: the class and value; the bit before any; the list before
   (inv_append_allocation: *predecessor, *tail_none).  1, or 0 when the binding is not so.
   inv_record_allocation_text reads the opt_5b line: the binding, the class (97 or not)
   and the register's text or the value. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern char allocating_text[] __asm__("s_Allocating:_004a1470");
extern char reg_format[] __asm__("s_,_reg=%s_004a1480");
extern char offset_format[] __asm__("s_,_offset=%ld_004a148c");

int inv_record_allocation(const unsigned char *binding, int *location_class, int *value, const unsigned char **predecessor, int *tail_none)
{
  *location_class = (signed char)binding[92], *value = *(const int *)(binding + 88);
  return (binding[48] & 1) && inv_append_allocation(binding, predecessor, tail_none);
}

int inv_record_allocation_text(const char *text, unsigned int *binding, int *register_class, const char **register_text, int *value)
{
  unsigned int at = (unsigned int)strlen(allocating_text);
  int n;
  char tail[2];
  if ( strncmp(text, allocating_text, at) || inv_print_hex_word(text + at, binding) != 8 )
    return 0;
  text += at + 8;
  /* ", reg=" then the register's text to the end, or ", offset=" and a long */
  if ( !strncmp(text, reg_format, 6) )
    return *register_class = 1, *register_text = text + 6, 1;
  if ( strncmp(text, offset_format, 9) )
    return 0;
  *register_class = 0;
  n = sscanf(text + 9, "%d%1s", value, tail);
  return n == 1;
}
