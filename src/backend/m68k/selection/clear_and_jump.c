#include "compiler_abi.h"

void reuse_entries_clear(int);
void emit_jump_to_label(int, unsigned int, char *suffix);
void clear_and_jump(int condition, int label_number, char *suffix)
{
  reuse_entries_clear(0);
  emit_jump_to_label(condition, label_number, suffix);
}
