#include "compiler_abi.h"
#include "compiler_operators.h"

int init_operand_record(SdsExpression *record, int register_id)
{
  record->type_header.kind_qualifiers = 0;
  record->type_header.derivation_count = 1;
  record->type_header.derivation_index = -4;
  record->source_owner = 0;
  record->effects_before_value = 0;
  record->opcode = EXPR_REGISTER;
  record->register_id = register_id;
  return register_id;
}
