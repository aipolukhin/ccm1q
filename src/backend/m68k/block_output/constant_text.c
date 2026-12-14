#include "compiler_abi.h"
#include "type_queries.h"
#include "expression_operands.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_flt[];
extern char integer_constant_format[];
char *format_number(char *Destination, unsigned int, int);
char *constant_text(char *text_out, const SdsExpression *node, int plain_format)
{
  const SdsTypeHeader *type_header = &node->type_header;
  int signed_value;

  if ( !ccm_header_is_integer(type_header) && !header_is_pointer(type_header) )
    return (char *)lib_sprintf(
                     text_out,
                     str_flt,
                     node->constant_word,
                     node->constant_high_word);
  signed_value = (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) == 0 && ccm_header_is_integer(type_header);
  if ( (node->flags & EXPR_STACK_OFFSET) != 0 )
  {
    *text_out++ = '%';
    if ( !signed_value || (int)node->constant_word >= 0 )
      *text_out++ = '+';
    plain_format = 0;
  }
  if ( plain_format )
    return (char *)lib_sprintf(text_out, integer_constant_format, node->constant_word);
  else
    return format_number(text_out, (unsigned int)node->constant_word, signed_value);
}
