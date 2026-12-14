#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"
#include "symbol_kinds.h"

int ccm_new_internal_name_id(void);

int put_type_record_reference(SdsSymbol *record)
{
  if (!record || (record->flags & SDS_SYMBOL_SUPPRESS_OUTPUT)) {
    stream_write_byte(asm_output, '0');
    check_stream_error(asm_output);
    return 0;
  }

  if (!record->generated_label) {
    record->generated_label = ccm_new_internal_name_id();
    record->flags |= SDS_SYMBOL_SOURCE_LABEL;
  }
  if (record->flags & SDS_SYMBOL_SOURCE_LABEL)
    put_stmt_label(record->generated_label);
  else
    put_internal_label(record->generated_label);
  return 1;
}
