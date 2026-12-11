/* 004866cd. Read the byte size of a type. Diagnose zero size and substitute one. */
#include "ccm1q_raw.h"
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_zero_sized_object[] __asm__("s_invalid_zero_sized_object_004b4bd8");
int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");

int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header)
{
  int object_bytes; // [esp+Ch] [ebp-4h]

  object_bytes = sizeof_units(type_header);
  if ( object_bytes )
    return object_bytes;
  ccm_raw_template_message(str_invalid_zero_sized_object);
  return 1;
}
