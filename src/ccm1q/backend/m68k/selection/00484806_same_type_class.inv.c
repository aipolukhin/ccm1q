/* Inverse of same_type_class (00484806), from its code: 1 when both headers have the same
   backend type class and that class is 1..12, 20, 21, 31, or 19 with the same struct
   descriptor; 0 else (13..18, the bit fields, never).  So for the first header: the second
   headers giving 1 have its class (inv_backend_type_class's ways) and for 19 its
   descriptor; 0 the rest (complement). */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl backend_type_class_same(void *header) __asm__("FUN_00486135");
extern void *__cdecl struct_descriptor_same(void *header) __asm__("FUN_00486495");

int inv_same_type_class(void *first, int value, InvSameTypeClass *second)
{
  int c = backend_type_class_same(first);
  second->type_class = c, second->complement = !value, second->descriptor = 0;
  second->possible = (c >= 1 && c <= 12) || c == 20 || c == 21 || c == 31 || c == 19;
  if ( c == 19 )
    second->descriptor = struct_descriptor_same(first);
  return second->possible || !value;
}

int inv_same_type_class_holds(const InvSameTypeClass *s, void *second)
{
  int in = s->possible && backend_type_class_same(second) == s->type_class && (s->type_class != 19 || struct_descriptor_same(second) == s->descriptor);
  return in != s->complement;
}
