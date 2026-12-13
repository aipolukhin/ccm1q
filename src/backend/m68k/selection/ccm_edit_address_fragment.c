/* Insert the expanded address fragment after each percent marker. */
#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
extern char str_per_adjust_1[];
extern char *__cdecl format_number(char *destination, unsigned int number, int is_signed);
extern int stack_alignment;
extern size_t __cdecl lib_strlen(const char *text);
extern char str_per_adjust_2[];
extern char str_per_adjust_2_3[];
extern char *__cdecl lib_strncpy(char *destination, const char *source, size_t count);
extern void *rt_memmove(void *destination, const void *source, size_t count);
void __cdecl ccm_edit_address_fragment(char *source, int source_length, char *operand,
                                      unsigned int *operand_end_address, unsigned int limit_address);

void __cdecl ccm_edit_address_fragment(char *source, int source_length, char *operand,
                                      unsigned int *operand_end_address, unsigned int limit_address)
{
  if (!source_length)
    return;

  char insertion[128];
  size_t length = 0;
  for (int index = 0; index < source_length; ++index)
  {
    if (source[index] == '$' && source[index + 1] == 'm')
    {
      ++index;
      if (length + 12 >= sizeof(insertion))
      {
        ccm_template_error(str_per_adjust_1);
        return;
      }
      format_number(insertion + length, (unsigned int)stack_alignment, 0);
      length += lib_strlen(insertion + length);
    }
    else
    {
      if (length >= sizeof(insertion))
      {
        ccm_template_error(str_per_adjust_2);
        return;
      }
      insertion[length++] = source[index];
    }
  }

  while ((unsigned int)operand < *operand_end_address)
  {
    if (*operand++ != '%')
      continue;

    unsigned int previous_end = *operand_end_address;
    *operand_end_address = previous_end + length;
    if (*operand_end_address > limit_address)
    {
      ccm_template_error(str_per_adjust_2_3);
      return;
    }
    /* The original shifts the suffix at the exclusive end, before copying. */
    rt_memmove(operand + length, operand, previous_end - (unsigned int)operand);
    lib_strncpy(operand, insertion, length);
    operand += length;
  }
}
