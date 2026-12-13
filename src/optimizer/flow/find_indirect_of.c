/* Find the first indirect read belonging to the owner. */
#include "compiler_abi.h"
#include "compiler_operators.h"

extern int __cdecl backend_type_class(SdsTypeHeader *type);
extern int __cdecl class_size_bytes(unsigned int type_class);
int __cdecl find_indirect_of(SdsExpression *expression, const SdsSourceScopeOwner *owner,
                             SdsExpression **result, int byte_width);

int __cdecl find_indirect_of(SdsExpression *expression, const SdsSourceScopeOwner *owner,
                             SdsExpression **result, int byte_width)
{
  if (!expression)
    return 0;

  int opcode = (signed char)expression->opcode;
  SdsExpression *left = (SdsExpression *)expression->value_or_left;
  if (opcode == EXPR_INDIRECTION)
  {
    if (class_size_bytes(backend_type_class(&expression->type_header)) == byte_width && left->opcode == EXPR_INDIRECTION)
    {
      const SdsExpression *address = (const SdsExpression *)left->value_or_left;
      if (address->rewrite_owner == (unsigned int)owner)
      {
        *result = expression;
        return 1;
      }
    }
    if (left->rewrite_owner == (unsigned int)owner)
    {
      *result = expression;
      return 2;
    }
  }

  *result = 0;
  if (backend_opcode_class_flags[opcode] & EXPR_CLASS_LEAF)
    return 0;
  int match = find_indirect_of(left, owner, result, byte_width);
  if (match)
    return match;
  if (!(backend_opcode_class_flags[opcode] & EXPR_CLASS_UNARY))
  {
    match = find_indirect_of((SdsExpression *)expression->high_word_or_right,
                             owner, result, byte_width);
    if (match)
      return match;
  }
  if (opcode == EXPR_CONDITIONAL || opcode == EXPR_CONDITIONAL_EFFECTS)
    return find_indirect_of((SdsExpression *)expression->flags_or_third,
                            owner, result, byte_width);
  return 0;
}
