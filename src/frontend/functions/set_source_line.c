#include "compiler_abi.h"
extern int current_source_line;
extern int current_character_line;
int __cdecl set_source_line(int line_number);

int __cdecl set_source_line(int line_number)
{
  current_source_line = line_number;
  current_character_line = line_number;
  return line_number;
}
