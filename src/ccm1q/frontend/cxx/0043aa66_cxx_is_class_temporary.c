/* 0043aa66 cxx_is_class_temporary (READ: IDA. Checks for an aggregate comma expression whose right operand dereferences a symbol with both temporary flags set.) */
#include "ccm1q_raw.h"
extern int __cdecl is_struct_or_union_type(const SdsTypeHeaderCandidate *) __asm__("FUN_0042f647");
int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *expression) __asm__("FUN_0043aa66");

int __cdecl cxx_is_class_temporary(const SdsNodeCandidate *expression)
{
  if ( !is_struct_or_union_type(&expression->type_header) || expression->opcode != 49 )
    return 0;
  const SdsNodeCandidate *indirection = (const SdsNodeCandidate *)expression->value_hi_or_right_20;
  if ( indirection->opcode != 19 )
    return 0;
  const SdsNodeCandidate *symbol_expression = (const SdsNodeCandidate *)indirection->value_or_left_1c;
  if ( symbol_expression->opcode != 9 )
    return 0;
  const SdsNominalRecordCandidate *symbol = (const SdsNominalRecordCandidate *)symbol_expression->value_or_left_1c;
  return (symbol->flags_08 & 0x108) == 0x108;
}
