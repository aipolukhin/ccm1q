#include "compiler_abi.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_flt[];
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type_header);
extern int __cdecl header_is_pointer(SdsTypeHeader *type_header);
extern char ccm1q_ref_text_ld[];
extern char *__cdecl format_number(char *Destination, unsigned int, int);
char *__cdecl constant_text(char *text_out, SdsTypeHeader *type_header, int plain_format);

char *__cdecl constant_text(char *text_out, SdsTypeHeader *type_header, int plain_format)
{
  int signed_value;

  if ( !ccm_header_is_integer(type_header) && !header_is_pointer(type_header) )
    return (char *)lib_sprintf(
                     text_out,
                     str_flt,
                     type_header[3].derivation_table,
                     *(unsigned int *)&type_header[4].kind_qualifiers);
  signed_value = (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) == 0 && ccm_header_is_integer(type_header);
  if ( (*(unsigned short *)&type_header[1].kind_qualifiers & 8) != 0 )
  {
    *text_out++ = 37;
    if ( !signed_value || (int)type_header[3].derivation_table >= 0 )
      *text_out++ = 43;
    plain_format = 0;
  }
  if ( plain_format )
    return (char *)lib_sprintf(text_out, ccm1q_ref_text_ld, type_header[3].derivation_table);
  else
    return format_number(text_out, (unsigned int)type_header[3].derivation_table, signed_value);
}
