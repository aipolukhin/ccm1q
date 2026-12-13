/* Rewrites an indirect member reference or a constant symbol into the expression used by the backend. Its three callers discard EAX. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern SdsExpression *__cdecl cxx_resolve_member_from_implicit_object(SdsExpression *operand);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsExpression *__cdecl make_typed_constant(unsigned int, unsigned int *);
extern char second_frame_used;
extern int __cdecl derivation_has_kind16(SdsTypeHeader *type_header);
void __cdecl cxx_normalize_member_or_constant_operand(SdsExpression **operand_slot);

void __cdecl cxx_normalize_member_or_constant_operand(SdsExpression **operand_slot)
{
  SdsExpression *indirection = *operand_slot;
  if ( indirection->opcode != EXPR_INDIRECTION )
    return;

  SdsExpression *address = (SdsExpression *)indirection->value_or_left;
  if ( address->opcode == EXPR_SYMBOL && derivation_has_kind16(&address->type_header) )
  {
    SdsExpression *member = cxx_resolve_member_from_implicit_object(address);
    if ( member->opcode == EXPR_CONSTANT )
      *operand_slot = member;
    else
      indirection->value_or_left = (unsigned int)member;
    return;
  }

  if ( address->opcode != EXPR_VARIABLE && address->opcode != EXPR_SYMBOL )
  {
    if ( !second_frame_used || address->opcode != EXPR_ADD )
      return;
    address = (SdsExpression *)address->high_word_or_right;
    if ( address->opcode != EXPR_SYMBOL )
      return;
  }

  SdsSymbol *symbol = (SdsSymbol *)address->value_or_left;
  if ( symbol->record_class == SDS_SYMBOL_INTEGRAL_CONSTANT )
  {
    SdsTypeHeader type;
    copy_words8((unsigned int *)&type, (const unsigned int *)&symbol->type_header);
    *operand_slot = make_typed_constant(symbol->payload, (unsigned int *)&type);
  }
}
