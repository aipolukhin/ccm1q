#include "compiler_abi.h"
extern void __cdecl reuse_entries_clear(int);
extern void __cdecl emit_jump_to_label(int, unsigned int, char *suffix);
void __cdecl clear_and_jump(int condition, int label_number, char *suffix);

void __cdecl clear_and_jump(int condition, int label_number, char *suffix)
{
  reuse_entries_clear(0);
  emit_jump_to_label(condition, label_number, suffix);
}
