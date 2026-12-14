#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "function_codegen.h"
#include "label_text.h"
#include "register_text.h"
#include "driver_streams.h"
#include "inline_assembly.h"

int genasm_put_raw(const char *text, unsigned char *written, unsigned char *begun, char raw_mode);
void get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);
extern char asm_base_label_prefix[];
char *format_number(char *offset_text, unsigned int, int);
extern char asm_negative_offset_sign[];
extern int ccm_adjusted_negative_constant;
extern char str_genasm_bad_symbol[];
extern char str_genasm_bad_type[];
int lib_flsbuf(int Ch, FILE *File);
int lib_fputs(const char *Buffer, FILE *Stream);
extern char asm_marker_line_end[];
int check_output_stream(int);
int genasm(const SdsAsmTextRecord *pieces, unsigned int event_index)
{
  const char *register_name;
  char *gensym_text;
  signed char location_class;
  char offset_text[20];
  SdsSourceVariableAnalysis *source_analysis;
  unsigned int location_value;
  const SdsFrameOffsetSyntax *offset_syntax;
  char piece_raw_mode = 0;
  unsigned char any_written = 0;
  unsigned char line_begun = 0;

  if ( frame_pointer_mode == SDS_FRAME_POINTER_REQUIRED )
    offset_syntax = &a6_frame_offset_syntax;
  else
    offset_syntax = &a7_frame_offset_syntax;
  for ( const SdsAsmTextRecord *piece = pieces; piece; piece = piece->next )
  {
    piece_raw_mode = piece->raw_mode;
    if ( piece->kind == SDS_ASM_LITERAL_TEXT )
    {
      genasm_put_raw(piece->text, &any_written, &line_begun, piece_raw_mode);
    }
    else if ( piece->kind == SDS_ASM_SYMBOL_REFERENCE )
    {
      source_analysis = (SdsSourceVariableAnalysis *)piece->symbol;
      if ( source_analysis->storage_class == 102 )
      {
        get_local_data(source_analysis, event_index, &location_class, &location_value);
      }
      else
      {
        location_class = source_analysis->storage_class;
        location_value = source_analysis->storage_value;
      }
      switch ( location_class )
      {
        case 1:
        case 8:
        case 0x10:
          genasm_put_raw(asm_base_label_prefix, &any_written, &line_begun, piece_raw_mode);
          if ( source_analysis->assembly_symbol.generated_label )
          {
            gensym_text = format_internal_label(source_analysis->assembly_symbol.generated_label);
            genasm_put_raw((const char *)gensym_text, &any_written, &line_begun, piece_raw_mode);
          }
          else
          {
            genasm_put_raw(source_analysis->name, &any_written, &line_begun, piece_raw_mode);
          }
          break;
        case 0x60:
          if ( (source_analysis->flags & 0x100) != 0 )
          {
            format_number(offset_text, -location_value, 0);
            genasm_put_raw(offset_syntax->negative_operand_prefix, &any_written, &line_begun, piece_raw_mode);
            genasm_put_raw(asm_negative_offset_sign, &any_written, &line_begun, piece_raw_mode);
            genasm_put_raw(offset_text, &any_written, &line_begun, piece_raw_mode);
            genasm_put_raw(offset_syntax->negative_operand_suffix, &any_written, &line_begun, piece_raw_mode);
            if ( frame_pointer_mode != SDS_FRAME_POINTER_REQUIRED )
              ccm_adjusted_negative_constant = 1;
          }
          else
          {
            format_number(offset_text, location_value, 0);
            genasm_put_raw(offset_syntax->nonnegative_operand_prefix, &any_written, &line_begun, piece_raw_mode);
            genasm_put_raw(offset_text, &any_written, &line_begun, piece_raw_mode);
            genasm_put_raw(offset_syntax->nonnegative_operand_suffix, &any_written, &line_begun, piece_raw_mode);
          }
          break;
        case 0x61:
          register_name = ccm_register_text(location_value);
          genasm_put_raw(register_name, &any_written, &line_begun, piece_raw_mode);
          break;
        default:
          report_internal_error(str_genasm_bad_symbol);
          break;
      }
    }
    else
    {
      report_internal_error(str_genasm_bad_type);
    }
  }
  if ( line_begun )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  if ( piece_raw_mode && any_written )
    lib_fputs(asm_marker_line_end, asm_output);
  return check_output_stream((int)asm_output);
}
