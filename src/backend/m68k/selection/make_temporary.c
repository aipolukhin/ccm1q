#include "compiler_abi.h"

unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
int header_is_bit_field(SdsTypeHeader *type_header);
int mkinter(const SdsTypeHeader *source_header);
SdsExpression *make_variable_node(int);
SdsExpression *make_indirection(SdsExpression *operand);
SdsExpression *make_temporary(SdsTypeHeader *type_header)
{
  SdsTypeHeader primitive_type = {0};

  if ( header_is_bit_field(type_header) )
  {
    /* The primitive temporary has no derivations. The old index and table
       bytes do not participate in qualification or the temporary's type. */
    primitive_type.kind_qualifiers = bit_field_kind_code(type_header);
    type_header = &primitive_type;
  }

  int temporary_symbol = mkinter(type_header);
  return make_indirection(make_variable_node(temporary_symbol));
}
