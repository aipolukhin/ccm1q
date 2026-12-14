#include "compiler_abi.h"
#include "driver_streams.h"
#include "symbol_kinds.h"

int lib_flsbuf(int character, FILE *stream);
int check_output_stream(int);
int ccm_new_internal_name_id(void);
int put_stmt_label(unsigned int);
int put_internal_label(unsigned int);

int put_type_record_reference(SdsSymbol *record)
{
  if (!record || (record->flags & SDS_SYMBOL_SUPPRESS_OUTPUT)) {
    if (--asm_output->_cnt < 0)
      lib_flsbuf('0', asm_output);
    else
      *asm_output->_ptr++ = '0';
    check_output_stream((int)asm_output);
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
