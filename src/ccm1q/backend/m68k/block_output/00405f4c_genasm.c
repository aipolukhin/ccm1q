/* 00405f4c genasm (BINARY_PREFIX: strings genasm - ...) */
/* IDA 00405f4c. The assembly format that reaches this access treats the first word of source-analysis payload
 * +0x0c as a gensym ID. Zero elides the name. */
#include "ccm1q_raw.h"
extern _UNKNOWN *a6_offset_forms __asm__("PTR_DAT_004ae7d8");
extern _UNKNOWN *a7_offset_forms __asm__("PTR_DAT_004ae7f8");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern _DWORD __cdecl genasm_put_raw(char *, _BYTE *, _BYTE *, char) __asm__("FUN_0040632d");
extern void __cdecl get_local_data(SdsSourceVariableAnalysisCandidate *source_analysis, unsigned int event_index, signed __int8 *location_class, unsigned int *location_value) __asm__("FUN_0047b8af");
extern char ccm1q_ref_004a16bc[] __asm__("DAT_004a16bc");
extern _BYTE *__cdecl gensym(unsigned int) __asm__("FUN_004057f5");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern char ccm1q_ref_004a16b8[] __asm__("DAT_004a16b8");
extern int ccm_adjusted_negative_constant __asm__("DAT_004bd69c");
extern char *__cdecl ccm_register_text(unsigned __int8) __asm__("FUN_00466793");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_genasm_bad_symbol[] __asm__("s_genasm_-_bad_symbol_004a16c0");
extern char str_genasm_bad_type[] __asm__("s_genasm_-_bad_type_004a16d4");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char ccm1q_ref_004a16e8[] __asm__("DAT_004a16e8");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int __cdecl genasm(int *pieces, unsigned int event_index) __asm__("FUN_00405f4c");

int __cdecl genasm(int *pieces, unsigned int event_index)
{
  char *register_name; // eax
  _BYTE *gensym_text; // eax
  char register_raw_mode; // [esp-4h] [ebp-4Ch]
  char gensym_raw_mode; // [esp-4h] [ebp-4Ch]
  signed __int8 location_class[4]; // [esp+10h] [ebp-38h] BYREF
  char Destination[20]; // [esp+14h] [ebp-34h] BYREF
  SdsSourceVariableAnalysisCandidate *source_analysis; // [esp+28h] [ebp-20h]
  unsigned int location_value; // [esp+2Ch] [ebp-1Ch] BYREF
  _UNKNOWN **offset_forms; // [esp+30h] [ebp-18h]
  int *piece; // [esp+34h] [ebp-14h]
  int piece_raw_mode; // [esp+38h] [ebp-10h]
  _BYTE any_written[4]; // [esp+3Ch] [ebp-Ch] BYREF
  int *inline_text; // [esp+40h] [ebp-8h]
  _BYTE line_begun[4]; // [esp+44h] [ebp-4h] BYREF

  if ( frame_pointer_mode == 3 )
    offset_forms = &a6_offset_forms;
  else
    offset_forms = &a7_offset_forms;
  line_begun[0] = 0;
  any_written[0] = 0;
  for ( piece = pieces; piece; piece = (int *)*piece )
  {
    LOBYTE(piece_raw_mode) = *((_BYTE *)piece + 5);
    if ( *((_BYTE *)piece + 6) == 1 )
    {
      inline_text = piece + 2;
      genasm_put_raw(piece + 2, any_written, line_begun, piece_raw_mode);
    }
    else if ( *((_BYTE *)piece + 6) == 2 )
    {
      source_analysis = (SdsSourceVariableAnalysisCandidate *)piece[2];
      if ( source_analysis->storage_class_14 == 102 )
      {
        get_local_data(source_analysis, event_index, location_class, &location_value);
      }
      else
      {
        location_class[0] = source_analysis->storage_class_14;
        location_value = source_analysis->storage_value_04;
      }
      switch ( location_class[0] )
      {
        case 1:
        case 8:
        case 0x10:
          genasm_put_raw(ccm1q_ref_004a16bc, any_written, line_begun, piece_raw_mode);
          if ( *(_DWORD *)source_analysis->unknown_0c )
          {
            gensym_raw_mode = piece_raw_mode;
            gensym_text = gensym(*(_DWORD *)source_analysis->unknown_0c);
            genasm_put_raw(gensym_text, any_written, line_begun, gensym_raw_mode);
          }
          else
          {
            genasm_put_raw(source_analysis->name_prefix_30, any_written, line_begun, piece_raw_mode);
          }
          break;
        case 0x60:
          if ( (source_analysis->flags_08 & 0x100) != 0 )
          {
            format_number(Destination, -location_value, 0);
            genasm_put_raw(offset_forms[4], any_written, line_begun, piece_raw_mode);
            genasm_put_raw(ccm1q_ref_004a16b8, any_written, line_begun, piece_raw_mode);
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
  if ( (_BYTE)piece_raw_mode && any_written[0] )
    lib_fputs(ccm1q_ref_004a16e8, asm_output);
  return check_output_stream((int)asm_output);
}
