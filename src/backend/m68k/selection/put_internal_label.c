#include "compiler_abi.h"
#include "label_text.h"

int put_label(char *Buffer);
int put_internal_label(unsigned int number)
{
  char *name;

  name = format_internal_label(number);
  return put_label(name);
}
