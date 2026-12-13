#include "compiler_abi.h"
extern unsigned char *__cdecl gensym(unsigned int);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_empty_22[];
extern char str_default[];
int __cdecl emit_default_entry(const char *directive, const char *base, unsigned int label_number);

int __cdecl emit_default_entry(const char *directive, const char *base, unsigned int label_number)
{
  const char *label;

  label = gensym(label_number);
  return lib_fprintf(asm_output, str_empty_22, directive, label, base, str_default);
}
