#include "compiler_abi.h"
#include "inline_assembly.h"

SdsAsmTextRecord *append_asm_text_char(SdsAsmTextRecord *record, char character)
{
  if ( record->length >= SDS_ASM_TEXT_LIMIT )
  {
    terminate_counted_text(record);
    record->next = new_asm_text_record(record->raw_mode);
    record = record->next;
  }
  record->text[record->length++] = character;
  return record;
}
