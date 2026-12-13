/* Extract the owner and step of an eligible compound increment. */
#include "compiler_abi.h"
#include "compiler_operators.h"

extern int __cdecl header_is_bit_field(const SdsTypeHeader *type);
extern int __cdecl header_is_pointer(SdsTypeHeader *type);
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl header_is_scalar(SdsTypeHeader *type);
extern int __cdecl ccm_header_is_floating(const SdsTypeHeader *type);
extern int __cdecl ccm_header_is_integer(SdsTypeHeader *type);
extern int __cdecl is_small_scale(int step);
extern int __cdecl backend_type_class(SdsTypeHeader *type);
extern int __cdecl class_size_bytes(unsigned int type_class);
SdsSourceScopeOwner *__cdecl indexed_address_scale(SdsExpression *expression, bool *nonnegative, int *step_out);

SdsSourceScopeOwner *__cdecl indexed_address_scale(SdsExpression *expression, bool *nonnegative, int *step_out)
{
  if (!expression || expression->opcode != EXPR_ADD_ASSIGN || header_is_bit_field(&expression->type_header))
    return 0;
  SdsTypeHeader source = expression->type_header;
  const SdsExpression *right = (const SdsExpression *)expression->high_word_or_right;
  const SdsExpression *left = (const SdsExpression *)expression->value_or_left;
  const SdsExpression *address;
  int step;

  if (header_is_pointer(&source))
  {
    SdsTypeHeader pointed_type;
    ccm_header_base_step(&source, &pointed_type);
    if (header_is_scalar(&pointed_type) && !ccm_header_is_floating(&pointed_type) &&
        right->opcode == EXPR_CONSTANT && !(right->flags & 8) &&
        (step = (int)right->value_or_left, is_small_scale(step)) &&
        left->opcode == EXPR_INDIRECTION &&
        (address = (const SdsExpression *)left->value_or_left,
         backend_opcode_class_flags[(signed char)address->opcode] & EXPR_CLASS_LEAF))
    {
      /* A size mismatch leaves the pointed type for the integer fallback. */
      ccm_header_base_step(&source, &source);
      if (class_size_bytes(backend_type_class(&source)) == abs32(step))
        goto found;
    }
  }

  if (!ccm_header_is_integer(&source) || right->opcode != EXPR_CONSTANT || (right->flags & 8))
    return 0;
  step = (int)right->value_or_left;
  if ((step != 1 && step != -1) || left->opcode != EXPR_INDIRECTION)
    return 0;
  address = (const SdsExpression *)left->value_or_left;
  if (!(backend_opcode_class_flags[(signed char)address->opcode] & EXPR_CLASS_LEAF))
    return 0;

found:
  *nonnegative = step >= 0;
  *step_out = step;
  return (SdsSourceScopeOwner *)address->rewrite_owner;
}
