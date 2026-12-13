#include "compiler_abi.h"
extern int ccm1q_ref_current_character_line_storage;
int source_char_line();

int source_char_line()
{
  return ccm1q_ref_current_character_line_storage;
}
