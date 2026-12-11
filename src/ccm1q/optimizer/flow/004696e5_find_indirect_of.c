/* 004696e5. Find the first indirect read belonging to the owner. */
#include "ccm1q_raw.h"

extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
int __cdecl find_indirect_of(SdsNodeCandidate *expression, const SdsSourceScopeOwnerCandidate *owner,
                             SdsNodeCandidate **result, int byte_width) __asm__("FUN_004696e5");

int __cdecl find_indirect_of(SdsNodeCandidate *expression, const SdsSourceScopeOwnerCandidate *owner,
                             SdsNodeCandidate **result, int byte_width)
{
  if (!expression)
    return 0;

  int opcode = (signed char)expression->opcode;
  SdsNodeCandidate *left = (SdsNodeCandidate *)expression->value_or_left_1c;
  if (opcode == 19)
  {
    if (class_size_bytes(backend_type_class(&expression->type_header)) == byte_width && left->opcode == 19)
    {
      const SdsNodeCandidate *address = (const SdsNodeCandidate *)left->value_or_left_1c;
      if (address->rewrite_owner_0c == (unsigned int)owner)
      {
        *result = expression;
        return 1;
      }
    }
    if (left->rewrite_owner_0c == (unsigned int)owner)
    {
      *result = expression;
      return 2;
    }
  }

  *result = nullptr;
  if (backend_opcode_class_flags[opcode] & 0x10)
    return 0;
  int match = find_indirect_of(left, owner, result, byte_width);
  if (match)
    return match;
  if (!(backend_opcode_class_flags[opcode] & 0x20))
  {
    match = find_indirect_of((SdsNodeCandidate *)expression->value_hi_or_right_20,
                             owner, result, byte_width);
    if (match)
      return match;
  }
  if (opcode == 96 || opcode == 97)
    return find_indirect_of((SdsNodeCandidate *)expression->flags_or_third_24,
                            owner, result, byte_width);
  return 0;
}
