#include "compiler_abi.h"
#include "driver_streams.h"
#include "symbol_kinds.h"

int select_section(int);
int ccm_new_internal_name_id(void);
int put_internal_label(unsigned int);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char *align_directive_text;
int lib_flsbuf(int Ch, FILE *File);
extern char label_alignment_flush_digits[];
extern char label_alignment_digits[];
int check_output_stream(int);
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
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(label_alignment_flush_digits[alignment], asm_output);
    else
      *asm_output->_ptr++ = label_alignment_digits[alignment];
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  check_output_stream((int)asm_output);
  result = new_valued_label_symbol(label_id, 8);
  ((SdsSymbol *)result)->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  return result;
}
