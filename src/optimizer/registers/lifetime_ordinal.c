#include "compiler_abi.h"

int ccm_template_error(char *Source);
extern char str_too_many_lifetimes[];
extern int lifetime_ordinal_count;
int append_index_entry(unsigned int *, int);
extern unsigned int lifetime_handle_chunks[2];
unsigned int lifetime_ordinal(SdsSourceBinding *binding)
{
  if ( binding->ordinal_index != -1 )
    return binding->ordinal_index;
  if ( (unsigned int)(lifetime_ordinal_count + 1) >= 0xFFFFFFFE )
    ccm_template_error(str_too_many_lifetimes);
  append_index_entry(lifetime_handle_chunks, (int)binding);
  return lifetime_ordinal_count++;
}
