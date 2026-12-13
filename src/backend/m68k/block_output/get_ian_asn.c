#include "compiler_abi.h"
extern int ccm1q_index_chunks;
extern int __cdecl ccm_template_error(char *Source);
extern char str_get_ian_asn[];
extern unsigned int scratch_registers;
long long __cdecl get_ian_asn(void *source_context);

long long __cdecl get_ian_asn(void *source_context)
{
  long long result; // rax
  unsigned int index;
  int chunk;

  index = *((unsigned int *)source_context + 6);
  for ( chunk = ccm1q_index_chunks; chunk && *(unsigned short *)(chunk + 4) <= index; chunk = *(unsigned int *)chunk )
    index -= *(unsigned short *)(chunk + 4);
  if ( !chunk )
    ccm_template_error(str_get_ian_asn);
  CCM1Q_LOW_U32(result) = *(unsigned int *)(chunk + 8 * index + 120);
  CCM1Q_HIGH_U32(result) = ~scratch_registers & *(unsigned int *)(chunk + 8 * index + 124);
  return result;
}
