#include "compiler_abi.h"
#include "register_reuse.h"
#include "assembly_output.h"

void clear_and_jump(int condition, int label_number, char *suffix)
{
  reuse_entries_clear(0);
  emit_jump_to_label(condition, label_number, suffix);
}
