#include "compiler_abi.h"
extern long long __cdecl get_ian_asn(void *source_context);
extern int __cdecl set_ian_asn(int, int, int);
int __cdecl copy_ian_asn(int destination, void *source_context);

int __cdecl copy_ian_asn(int destination, void *source_context)
{
  long long packed_assignment; // rax

  packed_assignment = get_ian_asn(source_context);
  return set_ian_asn(destination, packed_assignment, CCM1Q_HIGH_I32(packed_assignment));
}
