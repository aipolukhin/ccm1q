#include "compiler_abi.h"
extern long long get_ian_asn(void *source_context);
extern int set_ian_asn(int, int, int);
int copy_ian_asn(int destination, void *source_context)
{
  long long packed_assignment; // rax

  packed_assignment = get_ian_asn(source_context);
  return set_ian_asn(destination, packed_assignment, CCM1Q_HIGH_I32(packed_assignment));
}
