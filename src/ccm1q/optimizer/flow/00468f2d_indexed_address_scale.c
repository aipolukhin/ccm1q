/* 00468f2d. Extract the owner and step of an eligible compound increment. */
#include "ccm1q_raw.h"

extern BOOL __cdecl header_is_bit_field(const SdsTypeHeaderCandidate *type) __asm__("FUN_00485acf");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type) __asm__("FUN_00485bb3");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern BOOL __cdecl header_is_scalar(SdsTypeHeaderCandidate *type) __asm__("FUN_00485cd7");
extern BOOL __cdecl ccm_header_is_floating(const SdsTypeHeaderCandidate *type) __asm__("FUN_00485b0e");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type) __asm__("FUN_00485a6d");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl is_small_scale(int step) __asm__("FUN_004711e9");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
SdsSourceScopeOwnerCandidate *__cdecl indexed_address_scale(SdsNodeCandidate *expression, bool *nonnegative, int *step_out) __asm__("FUN_00468f2d");

SdsSourceScopeOwnerCandidate *__cdecl indexed_address_scale(SdsNodeCandidate *expression, bool *nonnegative, int *step_out)
{
  if (!expression || expression->opcode != 52 || header_is_bit_field(&expression->type_header))
    return nullptr;
  SdsTypeHeaderCandidate source = expression->type_header;
  const SdsNodeCandidate *right = (const SdsNodeCandidate *)expression->value_hi_or_right_20;
  const SdsNodeCandidate *left = (const SdsNodeCandidate *)expression->value_or_left_1c;
  const SdsNodeCandidate *address;
  int step;

  if (header_is_pointer(&source))
  {
    SdsTypeHeaderCandidate pointed_type;
    ccm_header_base_step(&source, &pointed_type);
    if (header_is_scalar(&pointed_type) && !ccm_header_is_floating(&pointed_type) &&
        right->opcode == 8 && !(right->flags_candidate & 8) &&
        (step = (int)right->value_or_left_1c, is_small_scale(step)) &&
        left->opcode == 19 &&
        (address = (const SdsNodeCandidate *)left->value_or_left_1c,
         backend_opcode_class_flags[(signed char)address->opcode] & 0x10))
    {
      /* A size mismatch leaves the pointed type for the integer fallback. */
      ccm_header_base_step(&source, &source);
      if (class_size_bytes(backend_type_class(&source)) == abs32(step))
        goto found;
    }
  }

  if (!ccm_header_is_integer(&source) || right->opcode != 8 || (right->flags_candidate & 8))
    return nullptr;
  step = (int)right->value_or_left_1c;
  if ((step != 1 && step != -1) || left->opcode != 19)
    return nullptr;
  address = (const SdsNodeCandidate *)left->value_or_left_1c;
  if (!(backend_opcode_class_flags[(signed char)address->opcode] & 0x10))
    return nullptr;

found:
  *nonnegative = step >= 0;
  *step_out = step;
  return (SdsSourceScopeOwnerCandidate *)address->rewrite_owner_0c;
}
