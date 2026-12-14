#include "compiler_abi.h"
#include "label_text.h"
#include "driver_streams.h"
#include "switch_strategy.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char str_empty_20[];
extern char str_case_0x[];
extern char emit_case_entry_trace_end[];
int emit_case_entry(const char *directive, const char *base, const SdsSourceFlowBlock *target, int case_value)
{
  const char *label;

  label = format_internal_label(target->emission_label);
  lib_fprintf(asm_output, str_empty_20, directive, label, base);
  lib_fprintf(asm_output, str_case_0x, case_value, case_value);
  return lib_fprintf(asm_output, emit_case_entry_trace_end);
}
