/* 0041ff4c. Insert the displacement before a register operand or its delimiter. */
#include "ccm1q_raw.h"

extern char *__cdecl format_number(char *destination, unsigned int number, int is_signed) __asm__("FUN_0048f510");
extern unsigned char register_count __asm__("DAT_004ac10c");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300");
extern char str_offmode[] __asm__("s_offmode_004a46c8");
extern char *__cdecl lib_strncpy(char *destination, const char *source, size_t count) __asm__("_strncpy");
extern void *rt_memmove(void *destination, const void *source, size_t count);
char *__cdecl ccm_edit_displacement(unsigned int displacement_bits, char *operand_begin, char **operand_end,
                                   unsigned int limit_address) __asm__("FUN_0041ff4c");

char *__cdecl ccm_edit_displacement(unsigned int displacement_bits, char *operand_begin, char **operand_end,
                                   unsigned int limit_address)
{
  char displacement_text[16];
  displacement_text[0] = '+';
  format_number(displacement_text + 1, displacement_bits, 0);
  const char *offset_text = displacement_text + 1;
  char *insert_at = operand_begin;
  char *previous_end = *operand_end;

  int starts_with_address_register = 0;
  if (operand_begin[0] == '(')
  {
    if (operand_begin[1] == 'A')
      starts_with_address_register = 1;
    else if (operand_begin[1] == '&')
    {
      int letter = operand_begin[2];
      int register_index = letter >= 'A' && letter <= 'Z' ? letter - 'A' : letter - 'a';
      starts_with_address_register = register_index < register_count && operand_begin[3] == '&';
    }
  }

  if (!starts_with_address_register)
  {
    offset_text = displacement_text;
    while (insert_at < previous_end &&
           (*insert_at == '(' || *insert_at == ')' || *insert_at == ','))
      ++insert_at;
    while (insert_at < previous_end &&
           *insert_at != '(' && *insert_at != ')' && *insert_at != ',')
      ++insert_at;
  }

  size_t length = lib_strlen(offset_text);
  unsigned int new_end = (unsigned int)previous_end + length;
  *operand_end = (char *)new_end;
  if (new_end > limit_address)
  {
    ccm_template_error(str_offmode);
    return nullptr;
  }
  if (insert_at < previous_end)
    rt_memmove(insert_at + length, insert_at, (size_t)(previous_end - insert_at));
  return lib_strncpy(insert_at, offset_text, length);
}
