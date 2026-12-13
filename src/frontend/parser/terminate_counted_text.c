#include "compiler_abi.h"
#include "inline_assembly.h"

void terminate_counted_text(SdsAsmTextRecord *record)
{
  record->text[record->length] = '\0';
}
