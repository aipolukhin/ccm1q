/* 00471b9b side_expression (BINARY_TAG: string side_expression) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_0x00[] __asm__("s_;_0x00_004ad198");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char ccm1q_ref_004ad1a4[] __asm__("DAT_004ad1a4");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern char str_s_004ad1cc[] __asm__("s_%-15s%*s%s_004ad1cc");
extern char ccm1q_ref_004ad1c4[] __asm__("DAT_004ad1c4");
extern char ccm1q_ref_004ad1c0[] __asm__("DAT_004ad1c0");
extern char str_side_expression[] __asm__("s_side_expression_004ad1ac");
extern _DWORD __cdecl hex_text_slot_b(int) __asm__("FUN_00472050");
extern int __cdecl dump_type_line(int, int, FILE *Stream, int) __asm__("FUN_00471eaf");
extern char ccm1q_ref_004ad1dc[] __asm__("DAT_004ad1dc");
extern char ccm1q_ref_004ad1e0[] __asm__("DAT_004ad1e0");
extern _DWORD __cdecl hex_text_slot_c(_DWORD) __asm__("FUN_0047208f");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char *__cdecl hex_byte_text(char *Buffer, int a2) __asm__("FUN_00471825");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
FILE *__cdecl side_expression(int dumped_node, int indent, FILE *stream) __asm__("FUN_00471b9b");

FILE *__cdecl side_expression(int dumped_node, int indent, FILE *stream)
{
  int opcode_text_slot; // eax
  char *formatted_opcode; // eax
  int pending_list; // [esp+10h] [ebp-2Ch]
  int binary_opcode; // [esp+18h] [ebp-24h]
  char opcode_text[28]; // [esp+1Ch] [ebp-20h] BYREF
  char *unary_text; // [esp+38h] [ebp-4h]

  if ( !dumped_node )
    return (FILE *)lib_fputs(str_0x00, stream);
  if ( *(_DWORD *)(dumped_node + 16) )
  {
    pending_list = *(_DWORD *)(dumped_node + 16);
    *(_DWORD *)(dumped_node + 16) = 0;
    side_expression(dumped_node, indent + 2, stream);
    *(_DWORD *)(dumped_node + 16) = pending_list;
    lib_fprintf(stream, ccm1q_ref_004ad1a4);
    print_hex_word(stream, dumped_node);
    lib_fprintf(stream, str_s_004ad1cc, ccm1q_ref_004ad1c4, indent + 1, ccm1q_ref_004ad1c0, str_side_expression);
    return side_expression(pending_list, indent + 2, stream);
  }
  else if ( (backend_opcode_class_flags[*(char *)(dumped_node + 10)] & 0x40) != 0 )
  {
    binary_opcode = *(char *)(dumped_node + 10);
    side_expression(*(_DWORD *)(dumped_node + 28), indent + 2, stream);
    opcode_text_slot = hex_text_slot_b(binary_opcode);
    dump_type_line(dumped_node, indent, stream, opcode_text_slot);
    return side_expression(*(_DWORD *)(dumped_node + 32), indent + 2, stream);
  }
  else if ( *(_BYTE *)(dumped_node + 10) == 96 || *(_BYTE *)(dumped_node + 10) == 97 )
  {
    side_expression(*(_DWORD *)(dumped_node + 28), indent + 2, stream);
    dump_type_line(dumped_node, indent, stream, (int)ccm1q_ref_004ad1dc);
    side_expression(*(_DWORD *)(dumped_node + 32), indent + 2, stream);
    dump_type_line(dumped_node, indent, stream, (int)ccm1q_ref_004ad1e0);
    return side_expression(*(_DWORD *)(dumped_node + 36), indent + 2, stream);
  }
  else
  {
    dump_type_line(dumped_node, indent, stream, 0);
    if ( (backend_opcode_class_flags[*(char *)(dumped_node + 10)] & 0x20) != 0 )
    {
      unary_text = (char *)hex_text_slot_c(*(char *)(dumped_node + 10));
      lib_fputs(unary_text, stream);
      if ( --stream->_cnt < 0 )
        lib_flsbuf(10, stream);
      else
        *stream->_ptr++ = 10;
      return side_expression(*(_DWORD *)(dumped_node + 28), indent + 2, stream);
    }
    else
    {
      formatted_opcode = hex_byte_text(opcode_text, *(char *)(dumped_node + 10));
      lib_fputs(formatted_opcode, stream);
      if ( --stream->_cnt < 0 )
      {
        return (FILE *)lib_flsbuf(10, stream);
      }
      else
      {
        *stream->_ptr++ = 10;
        return stream;
      }
    }
  }
}
