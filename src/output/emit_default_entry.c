#include "compiler_abi.h"
#include "label_text.h"
#include "driver_streams.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_empty_22[];
extern char str_default[];
int emit_default_entry(const char *directive, const char *base, unsigned int label_number)
{
  const char *label;

  label = format_internal_label(label_number);
  return lib_fprintf(asm_output, str_empty_22, directive, label, base, str_default);
}
