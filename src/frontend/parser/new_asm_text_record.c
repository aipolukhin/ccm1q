#include "compiler_abi.h"
#include "inline_assembly.h"

SdsAsmTextRecord *new_asm_text_record(char raw_mode)
{
  SdsAsmTextRecord *record = allocate_asm_text_record();
  record->next = 0;
  record->raw_mode = raw_mode;
  record->kind = SDS_ASM_LITERAL_TEXT;
  record->length = 0;
  return record;
}
