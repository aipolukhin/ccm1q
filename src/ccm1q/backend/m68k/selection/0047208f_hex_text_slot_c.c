/* 0047208f hex_text_slot_c (READ: side_expression dumps: hex_byte_text into the buffer at 004b98e8) */
#include "ccm1q_raw.h"
extern char *__cdecl hex_byte_text(char *Buffer, int a2) __asm__("FUN_00471825");
extern char ccm1q_ref_004b98e8[24] __asm__("DAT_004b98e8");
char *__cdecl hex_text_slot_c(int number) __asm__("FUN_0047208f");

char *__cdecl hex_text_slot_c(int number)
{
  return hex_byte_text(ccm1q_ref_004b98e8, number);
}
