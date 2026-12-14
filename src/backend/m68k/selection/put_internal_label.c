#include "compiler_abi.h"
#include "assembly_output.h"
#include "label_text.h"

void put_internal_label(unsigned int number)
{
  char *name;

  name = format_internal_label(number);
  put_label(name);
}
