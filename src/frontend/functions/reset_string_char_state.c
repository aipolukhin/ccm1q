#include "compiler_abi.h"

extern char string_char_state;
void reset_string_char_state(void)
{
  string_char_state = 0;
}
