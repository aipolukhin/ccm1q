#include "compiler_abi.h"

int terminate_counted_text(int text_record)
{
  *(unsigned char *)(*(char *)(text_record + 4) + text_record + 8) = 0;
  return text_record;
}
