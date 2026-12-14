#include "label_text.h"

char *format_statement_label(unsigned int number)
{
  char *digits = format_internal_label(number);
  *--digits = '8';
  return digits;
}
