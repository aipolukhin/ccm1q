#include "compiler_abi.h"
#include "compiler_operators.h"

int __cdecl init_operand_record(SdsExpression *record, int register_id);

int __cdecl init_operand_record(SdsExpression *record, int register_id)
{
  record->type_header.kind_qualifiers = 0;
  record->type_header.derivation_count = 1;
  record->type_header.derivation_index = -4;
  record->rewrite_owner = 0;
  record->pending_effects = 0;
  record->opcode = EXPR_REGISTER;
  record->value_or_left = register_id;
  return register_id;
}
