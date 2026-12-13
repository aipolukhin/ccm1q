#include "compiler_abi.h"
#include "inline_assembly.h"

SdsAsmTextRecord *split_asm_text_record(SdsAsmTextRecord *record, SdsSourceVariableAnalysis *symbol)
{
  terminate_counted_text(record);
  SdsAsmTextRecord *reference = allocate_asm_text_record();
  record->next = reference;
  reference->raw_mode = record->raw_mode;
  reference->kind = SDS_ASM_SYMBOL_REFERENCE;
  reference->symbol = symbol;
  reference->next = new_asm_text_record(record->raw_mode);
  return reference->next;
}
