#include "compiler_abi.h"
extern int __cdecl select_section(int);
extern unsigned char *__cdecl gensym(unsigned int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl lib_strncat(char *Destination, const char *Source, size_t Count);
extern void __cdecl emit_branch(int, char *);
void __cdecl emit_jump_to_label(int condition, unsigned int label_number, char *suffix);

void __cdecl emit_jump_to_label(int condition, unsigned int label_number, char *suffix)
{
  const char *digits;
  char label[80];

  select_section(0);
  digits = gensym(label_number);
  lib_strcpy(label, digits);
  lib_strncat(label, suffix, 0x41u);
  emit_branch(condition, label);
}
