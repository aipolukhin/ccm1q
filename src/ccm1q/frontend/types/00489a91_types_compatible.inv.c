/* Inverse of types_compatible (00489a91), from its code: 0 for a bit field second; a bit
   field first taken as its bit field kind code (no derivations); 1 for the same backend
   type class; else 0 unless the sizes (sizeof_units) are equal, then 1 for two integers or
   an integer with a pointer / kind-8 (always_true).  So for the first header: its class,
   size, integer and pointer-or-kind8 flags; the second headers giving 1 are those not a
   bit field with that class, or that size and integer/pointer as the rule says. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int __cdecl header_is_bit_field_compatible(void *header) __asm__("FUN_00485acf");
extern unsigned char __cdecl bit_field_kind_code_compatible(void *header) __asm__("FUN_00486dfd");
extern int __cdecl backend_type_class_compatible(void *header) __asm__("FUN_00486135");
extern int __cdecl sizeof_units_compatible(void *header) __asm__("FUN_0048656a");
extern int __cdecl header_is_integer_compatible(void *header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer_compatible(void *header) __asm__("FUN_00485bb3");
extern int __cdecl derivation_has_kind8_compatible(void *header) __asm__("FUN_0042f58d");

void inv_types_compatible(void *first, int value, InvTypesCompatible *second)
{
  unsigned char code[8];
  void *f = first;
  if ( header_is_bit_field_compatible(first) )
    memset(code, 0, 8), code[0] = bit_field_kind_code_compatible(first), f = code;
  second->type_class = backend_type_class_compatible(f), second->size = sizeof_units_compatible(f);
  second->integer = header_is_integer_compatible(f) != 0;
  second->pointer = header_is_pointer_compatible(f) || derivation_has_kind8_compatible(f);
  second->complement = !value;
}

int inv_types_compatible_holds(const InvTypesCompatible *s, void *second)
{
  int in;
  if ( header_is_bit_field_compatible(second) )
    in = 0;
  else if ( backend_type_class_compatible(second) == s->type_class )
    in = 1;
  else if ( sizeof_units_compatible(second) != s->size )
    in = 0;
  else
  {
    int integer = header_is_integer_compatible(second) != 0, pointer = header_is_pointer_compatible(second) || derivation_has_kind8_compatible(second);
    in = (s->integer && integer) || (s->integer && pointer) || (s->pointer && integer);
  }
  return in != s->complement;
}
