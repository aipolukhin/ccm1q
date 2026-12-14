#include "compiler_abi.h"
#include "driver_streams.h"
#include "listing_text.h"
#include "type_queries.h"
#include "compiler_operators.h"

int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char type_dump_comment_prefix[];
char *lib_strcpy(char *Destination, const char *Source);
char *lib_strcat(char *Destination, const char *Source);
extern char type_dump_open_parenthesis[];
extern char type_dump_close_parenthesis[];
extern char type_dump_const_suffix[];
extern char type_dump_volatile_suffix[];
extern char str_s_3[];
extern char type_dump_separator[];
extern char type_dump_line_end[];
extern char empty_type_dump_suffix[4];
extern char empty_type_dump_name[4];
int dump_type_line(const SdsExpression *node, int indent, FILE *stream, const char *symbol_name)
{
  SdsTypeHeader type = node->type_header;
  int type_class;
  char *class_text;
  char *slot_text;
  char line[20];

  type_class = backend_type_class(&type);
  class_text = hex_text_slot_a(type_class);
  lib_fprintf(stream, type_dump_comment_prefix);
  print_debug_address(stream, node);
  lib_strcpy(line, class_text);
  if ( (node->flags & EXPR_SAVED_ADDRESS_CONVERSION) != 0 )
  {
    lib_strcat(line, type_dump_open_parenthesis);
    slot_text = hex_text_slot_a((int)node->saved_type_class);
    lib_strcat(line, slot_text);
    lib_strcat(line, type_dump_close_parenthesis);
  }
  if ( ccm_qualifier_test(&type, CCM1Q_TYPE_CONST, SDS_DERIVATION_CONST) )
    lib_strcat(line, type_dump_const_suffix);
  if ( ccm_qualifier_test(&type, CCM1Q_TYPE_VOLATILE, SDS_DERIVATION_VOLATILE) )
    lib_strcat(line, type_dump_volatile_suffix);
  if ( symbol_name )
    return lib_fprintf(
             stream,
             str_s_3,
             line,
             indent + 1,
             type_dump_separator,
             symbol_name,
             type_dump_line_end);
  else
    return lib_fprintf(stream, str_s_3, line, indent + 1, type_dump_separator, empty_type_dump_name, empty_type_dump_suffix);
}
