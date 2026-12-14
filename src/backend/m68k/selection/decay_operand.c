#include "expression_operands.h"
#include "options_file.h"
#include "type_queries.h"

void cxx_normalize_member_or_constant_operand(SdsExpression **operand);
SdsExpression *take_address(SdsExpression *operand);
void ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);

SdsExpression *decay_operand(void *record)
{
  SdsExpression *operand = record;
  if (compiler_options.dialect)
    cxx_normalize_member_or_constant_operand(&operand);

  int base = type_base_code(&operand->type_header);
  if (base == SDS_BASE_CODE_ARRAY || base == SDS_BASE_CODE_FUNCTION) {
    operand = take_address(operand);
    if (base == SDS_BASE_CODE_ARRAY) {
      SdsTypeHeader element_type;
      ccm_header_base_step(&operand->type_header, &element_type);
      ccm_header_base_step(&element_type, &element_type);
      make_pointer_type(&element_type, &operand->type_header);
    }
  }
  return operand;
}
