/* 00404aae copy_ian_asn (READ: set_ian_asn of an input with a context's get_ian_asn) */
#include "ccm1q_raw.h"
extern __int64 __cdecl get_ian_asn(void *source_context) __asm__("FUN_00406540");
extern int __cdecl set_ian_asn(int, int, int) __asm__("FUN_00406678");
int __cdecl copy_ian_asn(int destination, void *source_context) __asm__("FUN_00404aae");

int __cdecl copy_ian_asn(int destination, void *source_context)
{
  __int64 packed_assignment; // rax

  packed_assignment = get_ian_asn(source_context);
  return set_ian_asn(destination, packed_assignment, SHIDWORD(packed_assignment));
}
