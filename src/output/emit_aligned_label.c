#include "compiler_abi.h"
#include "assembly_output.h"
#include "stream_io.h"
#include "driver_streams.h"
#include "symbol_kinds.h"

int ccm_new_internal_name_id(void);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
extern char label_alignment_digits[];
int new_valued_label_symbol(int, int);
int emit_aligned_label(int section, int alignment)
{
  int result;
  int label_id;

  select_section(section);
  label_id = ccm_new_internal_name_id();
  put_internal_label(label_id);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    stream_write_byte(asm_output, label_alignment_digits[alignment]);
  }
  stream_write_byte(asm_output, '\n');
  check_stream_error(asm_output);
  result = new_valued_label_symbol(label_id, 8);
  ((SdsSymbol *)result)->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  return result;
}
