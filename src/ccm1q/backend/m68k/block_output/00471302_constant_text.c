/* 00471302 constant_text (READ: "flt:" words, or the value with "%"/"+" for an address-flagged node) */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_flt[] __asm__("s_flt:%08.08lX%08.08lX_004ad070");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern char ccm1q_ref_004ad06c[] __asm__("DAT_004ad06c");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
char *__cdecl constant_text(char *text_out, SdsTypeHeaderCandidate *type_header, int plain_format) __asm__("FUN_00471302");

char *__cdecl constant_text(char *text_out, SdsTypeHeaderCandidate *type_header, int plain_format)
{
  BOOL signed_value; // [esp+Ch] [ebp-4h]

  if ( !ccm_header_is_integer(type_header) && !header_is_pointer(type_header) )
    return (char *)lib_sprintf(
                     text_out,
                     str_flt,
                     type_header[3].derivation_table,
                     *(_DWORD *)&type_header[4].kind_qualifiers);
  signed_value = (type_header->kind_qualifiers & 0x20) == 0 && ccm_header_is_integer(type_header);
  if ( (*(_WORD *)&type_header[1].kind_qualifiers & 8) != 0 )
  {
    *text_out++ = 37;
    if ( !signed_value || (int)type_header[3].derivation_table >= 0 )
      *text_out++ = 43;
    plain_format = 0;
  }
  if ( plain_format )
    return (char *)lib_sprintf(text_out, ccm1q_ref_004ad06c, type_header[3].derivation_table);
  else
    return format_number(text_out, (unsigned int)type_header[3].derivation_table, signed_value);
}
