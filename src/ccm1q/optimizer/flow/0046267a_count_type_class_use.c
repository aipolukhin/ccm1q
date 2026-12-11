/* 0046267a count_type_class_use (READ: count_alias_use_25 of a node's class (and its preserved one)) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl count_alias_use_25(unsigned int alias_class, SdsNodeCandidate *expression) __asm__("FUN_004626c3");
SdsNodeCandidate *__cdecl count_type_class_use(SdsNodeCandidate *type_header) __asm__("FUN_0046267a");

SdsNodeCandidate *__cdecl count_type_class_use(SdsNodeCandidate *type_header)
{
  unsigned int type_class; // eax
  SdsNodeCandidate *result; // eax

  type_class = backend_type_class(&type_header->type_header);
  count_alias_use_25(type_class, type_header);
  result = type_header;
  if ( (type_header->flags_candidate & 4) != 0 )
    return (SdsNodeCandidate *)count_alias_use_25(type_header->preserved_type_class_or_unknown_2c, type_header);
  return result;
}
