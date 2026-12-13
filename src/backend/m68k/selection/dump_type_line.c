#include "compiler_abi.h"
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern unsigned int __cdecl hex_text_slot_a(SdsDerivationEntry *);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char type_dump_comment_prefix[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char type_dump_open_parenthesis[];
extern char type_dump_close_parenthesis[];
extern char ccm1q_ref_text_c_0[];
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern char ccm1q_ref_text_v_0[];
extern char str_s_3[];
extern char type_dump_separator[];
extern char type_dump_line_end[];
extern char empty_type_dump_suffix[4];
extern char empty_type_dump_name[4];
int __cdecl dump_type_line(SdsTypeHeader *type_header, int indent, FILE *stream, const char *symbol_name);

int __cdecl dump_type_line(SdsTypeHeader *type_header, int indent, FILE *stream, const char *symbol_name)
{
  int type_class;
  char *class_text;
  char *slot_text;
  char line[20];

  type_class = backend_type_class(type_header);
  class_text = (char *)hex_text_slot_a(type_class);
  lib_fprintf(stream, type_dump_comment_prefix);
  print_hex_word(stream, (int)type_header);
  lib_strcpy(line, class_text);
  if ( (*(unsigned short *)&type_header[1].kind_qualifiers & 4) != 0 )
  {
    lib_strcat(line, type_dump_open_parenthesis);
    slot_text = (char *)hex_text_slot_a(type_header[5].derivation_table);
    lib_strcat(line, slot_text);
    lib_strcat(line, type_dump_close_parenthesis);
  }
  if ( ccm_qualifier_test(type_header, 0x40u, 1u) )
    lib_strcat(line, ccm1q_ref_text_c_0);
  if ( ccm_qualifier_test(type_header, 0x80u, 2u) )
    lib_strcat(line, ccm1q_ref_text_v_0);
  if ( symbol_name )
    return lib_fprintf(
             stream,
             str_s_3,
             line,
             indent + 1,
             type_dump_separator,
             symbol_name,
             &type_dump_line_end[(empty_type_dump_suffix - type_dump_line_end) & ((symbol_name != 0) - 1)]);
  else
    return lib_fprintf(stream, str_s_3, line, indent + 1, type_dump_separator, empty_type_dump_name, empty_type_dump_suffix);
}
