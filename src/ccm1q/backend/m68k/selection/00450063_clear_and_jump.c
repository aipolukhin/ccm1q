/* 00450063 clear_and_jump (READ: reuse_entries_clear(0) and emit_jump_to_label) */
#include "ccm1q_raw.h"
extern void __cdecl reuse_entries_clear(int) __asm__("FUN_004837e2");
extern void __cdecl emit_jump_to_label(int, unsigned int, char *suffix) __asm__("FUN_00450010");
void __cdecl clear_and_jump(int condition, int label_number, char *suffix) __asm__("FUN_00450063");

void __cdecl clear_and_jump(int condition, int label_number, char *suffix)
{
  reuse_entries_clear(0);
  emit_jump_to_label(condition, label_number, suffix);
}
