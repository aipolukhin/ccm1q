/* 00472050 hex_text_slot_b (READ: side_expression dumps: hex_byte_text into the buffer at 004b98a0) */
#include "ccm1q_raw.h"
extern char *__cdecl hex_byte_text(char *Buffer, int a2) __asm__("FUN_00471825");
extern char ccm1q_ref_004b98a0[24] __asm__("DAT_004b98a0");
char *__cdecl hex_text_slot_b(int number) __asm__("FUN_00472050");

char *__cdecl hex_text_slot_b(int number)
{
  return hex_byte_text(ccm1q_ref_004b98a0, number);
}
