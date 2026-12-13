/* The assembly format that reaches this access treats the first word of source-analysis payload
 * +0x0c as a gensym ID. Zero elides the name. */
#include "compiler_abi.h"
extern char *a6_offset_forms;
extern char *a7_offset_forms;
extern char frame_pointer_mode;
extern unsigned int __cdecl genasm_put_raw(char *, unsigned char *, unsigned char *, char);
extern void __cdecl get_local_data(SdsSourceVariableAnalysis *source_analysis, unsigned int event_index, signed char *location_class, unsigned int *location_value);
extern char asm_base_label_prefix[];
extern unsigned char *__cdecl gensym(unsigned int);
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern char asm_negative_offset_sign[];
extern int ccm_adjusted_negative_constant;
extern char *__cdecl ccm_register_text(unsigned char);
extern int __cdecl ccm_template_error(char *Source);
extern char str_genasm_bad_symbol[];
extern char str_genasm_bad_type[];
extern int __cdecl lib_flsbuf(int Ch, FILE *File);
extern FILE *asm_output;
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char asm_marker_line_end[];
extern int __cdecl check_output_stream(int);
int __cdecl genasm(int *pieces, unsigned int event_index);

int __cdecl genasm(int *pieces, unsigned int event_index)
{
  char *register_name;
  unsigned char *gensym_text;
  char register_raw_mode;
  char gensym_raw_mode;
  signed char location_class[4];
  char Destination[20];
  SdsSourceVariableAnalysis *source_analysis;
  unsigned int location_value;
  char **offset_forms;
  int *piece;
  int piece_raw_mode;
  unsigned char any_written[4];
  int *inline_text;
  unsigned char line_begun[4];

  if ( frame_pointer_mode == 3 )
    offset_forms = &a6_offset_forms;
  else
    offset_forms = &a7_offset_forms;
  line_begun[0] = 0;
  any_written[0] = 0;
  for ( piece = pieces; piece; piece = (int *)*piece )
  {
    CCM1Q_LOW_U8(piece_raw_mode) = *((unsigned char *)piece + 5);
    if ( *((unsigned char *)piece + 6) == 1 )
    {
      inline_text = piece + 2;
      genasm_put_raw(piece + 2, any_written, line_begun, piece_raw_mode);
    }
    else if ( *((unsigned char *)piece + 6) == 2 )
    {
      source_analysis = (SdsSourceVariableAnalysis *)piece[2];
      if ( source_analysis->storage_class == 102 )
      {
        get_local_data(source_analysis, event_index, location_class, &location_value);
      }
      else
      {
        location_class[0] = source_analysis->storage_class;
        location_value = source_analysis->storage_value;
      }
      switch ( location_class[0] )
      {
        case 1:
        case 8:
        case 0x10:
          genasm_put_raw(asm_base_label_prefix, any_written, line_begun, piece_raw_mode);
          if ( source_analysis->assembly_symbol.generated_label )
          {
            gensym_raw_mode = piece_raw_mode;
            gensym_text = gensym(source_analysis->assembly_symbol.generated_label);
            genasm_put_raw(gensym_text, any_written, line_begun, gensym_raw_mode);
          }
          else
          {
            genasm_put_raw(source_analysis->name, any_written, line_begun, piece_raw_mode);
          }
          break;
        case 0x60:
          if ( (source_analysis->flags & 0x100) != 0 )
          {
            format_number(Destination, -location_value, 0);
            genasm_put_raw(offset_forms[4], any_written, line_begun, piece_raw_mode);
            genasm_put_raw(asm_negative_offset_sign, any_written, line_begun, piece_raw_mode);
            genasm_put_raw(Destination, any_written, line_begun, piece_raw_mode);
            genasm_put_raw(offset_forms[5], any_written, line_begun, piece_raw_mode);
            if ( frame_pointer_mode != 3 )
              ccm_adjusted_negative_constant = 1;
          }
          else
          {
            format_number(Destination, location_value, 0);
            genasm_put_raw(offset_forms[6], any_written, line_begun, piece_raw_mode);
            genasm_put_raw(Destination, any_written, line_begun, piece_raw_mode);
            genasm_put_raw(offset_forms[7], any_written, line_begun, piece_raw_mode);
          }
          break;
        case 0x61:
          register_raw_mode = piece_raw_mode;
          register_name = ccm_register_text(location_value);
          genasm_put_raw(register_name, any_written, line_begun, register_raw_mode);
          break;
        default:
          ccm_template_error(str_genasm_bad_symbol);
          break;
      }
    }
    else
    {
      ccm_template_error(str_genasm_bad_type);
    }
  }
  if ( line_begun[0] )
  {
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
  }
  if ( (unsigned char)piece_raw_mode && any_written[0] )
    lib_fputs(asm_marker_line_end, asm_output);
  return check_output_stream((int)asm_output);
}
