/* 00450010 emit_jump_to_label (READ: gensym(label) + suffix, emit_branch) */
#include "ccm1q_raw.h"
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count) __asm__("_strncat");
extern void __cdecl emit_branch(int, char *) __asm__("FUN_0041fdbc");
void __cdecl emit_jump_to_label(int condition, unsigned int label_number, char *suffix) __asm__("FUN_00450010");

void __cdecl emit_jump_to_label(int condition, unsigned int label_number, char *suffix)
{
  const char *digits; // eax
  char label[80]; // [esp+Ch] [ebp-50h] BYREF

  select_section(0);
  digits = gensym(label_number);
  lib_strcpy(label, digits);
  lib_strncat(label, suffix, 0x41u);
  emit_branch(condition, label);
}
