#include "compiler_abi.h"
#include "memory_options.h"
#include "options_file.h"

extern SdsVirtualPool *index_pool;
extern int block_ordinal_count;
extern unsigned int block_set_bits;
extern unsigned int statement_count;
extern int owner_ordinal_count;
extern unsigned int definition_count;
extern unsigned int definition_set_bits;
extern unsigned int membership_count;
extern unsigned int membership_set_bits;
extern int lifetime_ordinal_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern int owner_ordinal_limit;
unsigned int reset_analysis_state(void)
{
  unsigned int result;

  vfree(index_pool, 0);
  reset_event_handles(&block_handle_chunks);
  block_ordinal_count = 0;
  block_set_bits = 0;
  reset_event_handles(&action_handle_chunks);
  statement_count = 0;
  reset_event_handles(&object_handle_chunks);
  owner_ordinal_count = 0;
  reset_event_handles(&definition_handle_table);
  definition_count = 0;
  definition_set_bits = 0;
  reset_event_handles(&variable_handle_chunks);
  membership_count = 0;
  membership_set_bits = 0;
  reset_event_handles(&lifetime_handle_chunks);
  lifetime_ordinal_count = 0;
  scope_owner_list = 0;
  result = compiler_options.scope_owner_limit;
  if ( compiler_options.scope_owner_limit )
  {
    owner_ordinal_limit = compiler_options.scope_owner_limit;
    return compiler_options.scope_owner_limit;
  }
  else
  {
    owner_ordinal_limit = -2;
  }
  return result;
}
