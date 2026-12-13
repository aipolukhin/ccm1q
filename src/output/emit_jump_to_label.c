#include "compiler_abi.h"
extern int select_section(int);
extern unsigned char *gensym(unsigned int);
extern char *lib_strcpy(char *Destination, const char *Source);
extern char *lib_strncat(char *Destination, const char *Source, size_t Count);
extern void emit_branch(int, char *);
void emit_jump_to_label(int condition, unsigned int label_number, char *suffix)
{
  const char *digits;
  char label[80];

  select_section(0);
  digits = gensym(label_number);
  lib_strcpy(label, digits);
  lib_strncat(label, suffix, 0x41u);
  emit_branch(condition, label);
}
