/* Insert the expanded address fragment after each percent marker. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "template_output.h"

extern char str_per_adjust_1[];
char *format_number(char *destination, unsigned int number, int is_signed);
extern int stack_alignment;
size_t lib_strlen(const char *text);
extern char str_per_adjust_2[];
extern char str_per_adjust_2_3[];
char *lib_strncpy(char *destination, const char *source, size_t count);
void *rt_memmove(void *destination, const void *source, size_t count);

void ccm_edit_address_fragment(const char *source, int source_length, char *operand,
                               char **operand_end, const char *limit)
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
        report_internal_error(str_per_adjust_1);
        return;
      }
      format_number(insertion + length, (unsigned int)stack_alignment, 0);
      length += lib_strlen(insertion + length);
    }
    else
    {
      if (length >= sizeof(insertion))
      {
        report_internal_error(str_per_adjust_2);
        return;
      }
      insertion[length++] = source[index];
    }
  }

  while (operand < *operand_end)
  {
    if (*operand++ != '%')
      continue;

    char *previous_end = *operand_end;
    if (previous_end > limit || length > (size_t)(limit - previous_end))
    {
      report_internal_error(str_per_adjust_2_3);
      return;
    }
    *operand_end = previous_end + length;
    /* Move the suffix before copying the replacement into place. */
    rt_memmove(operand + length, operand, (size_t)(previous_end - operand));
    lib_strncpy(operand, insertion, length);
    operand += length;
  }
}
