#include "compiler_abi.h"
extern int ccm1q_index_chunks;
extern int __cdecl ccm_template_error(char *Source);
extern char str_get_ian_asn_3[];
long long __cdecl get_ian_asn_entry(int assignment_context);

long long __cdecl get_ian_asn_entry(int assignment_context)
{
  unsigned int remaining_index;
  int chunk;

  remaining_index = *(unsigned int *)(assignment_context + 24);
  for ( chunk = ccm1q_index_chunks; chunk && *(unsigned short *)(chunk + 4) <= remaining_index; chunk = *(unsigned int *)chunk )
    remaining_index -= *(unsigned short *)(chunk + 4);
  if ( !chunk )
    ccm_template_error(str_get_ian_asn_3);
  return *(unsigned long long *)(chunk + 8 * remaining_index + 120);
}
