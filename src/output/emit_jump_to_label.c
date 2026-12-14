#include "compiler_abi.h"
#include "assembly_output.h"
#include "label_text.h"

char *lib_strcpy(char *Destination, const char *Source);
char *lib_strncat(char *Destination, const char *Source, size_t Count);
void emit_branch(int, char *);
void emit_jump_to_label(int condition, unsigned int label_number, const char *suffix)
{
  const char *digits;
  char label[80];

  select_section(0);
  digits = format_internal_label(label_number);
  lib_strcpy(label, digits);
  lib_strncat(label, suffix, 0x41u);
  emit_branch(condition, label);
}
