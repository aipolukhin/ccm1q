#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_too_many_lifetimes[];
extern int ccm1q_ref_lifetime_ordinal_count_storage;
extern int __cdecl append_index_entry(unsigned int *, int);
extern unsigned int ccm1q_ref_lifetime_handle_chunks[2];
unsigned int __cdecl lifetime_ordinal(SdsSourceBinding *binding);

unsigned int __cdecl lifetime_ordinal(SdsSourceBinding *binding)
{
  if ( binding->ordinal_index != -1 )
    return binding->ordinal_index;
  if ( (unsigned int)(ccm1q_ref_lifetime_ordinal_count_storage + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_lifetimes);
  append_index_entry(ccm1q_ref_lifetime_handle_chunks, (int)binding);
  return ccm1q_ref_lifetime_ordinal_count_storage++;
}
