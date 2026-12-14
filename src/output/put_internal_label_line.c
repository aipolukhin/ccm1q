#include "compiler_abi.h"
#include "assembly_output.h"
#include "label_text.h"

void put_internal_label_line(unsigned int number)
{
  char *digits;

  digits = format_internal_label(number);
  put_label_line(digits);
}
