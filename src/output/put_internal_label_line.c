#include "compiler_abi.h"
#include "label_text.h"

int put_label_line(char *Buffer);
int put_internal_label_line(unsigned int number)
{
  char *digits;

  digits = format_internal_label(number);
  return put_label_line(digits);
}
