#include "compiler_abi.h"

extern int current_character_line;
int source_char_line(void)
{
  return current_character_line;
}
