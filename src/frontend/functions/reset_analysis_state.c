#include "compiler_abi.h"
#include "memory_options.h"
#include "options_file.h"

int vfree(char *, unsigned int);
extern SdsVirtualPool *index_pool;
unsigned int clear_word_pair(void *);
extern unsigned int block_handle_chunks[2];
extern int block_ordinal_count;
extern unsigned int block_set_bits;
extern SdsEventHandleChunk *action_handle_chunks;
extern unsigned int statement_count;
extern unsigned int object_handle_chunks[2];
extern int owner_ordinal_count;
extern SdsEventHandleChunk *definition_handle_table;
extern unsigned int definition_count;
extern unsigned int definition_set_bits;
extern unsigned int variable_handle_chunks[2];
extern unsigned int membership_count;
extern unsigned int membership_set_bits;
extern unsigned int lifetime_handle_chunks[2];
extern int lifetime_ordinal_count;
extern SdsSourceScopeOwner *scope_owner_list;
extern int owner_ordinal_limit;
unsigned int reset_analysis_state(void)
{
  unsigned int result;

  vfree((char *)index_pool, 0);
  clear_word_pair(&block_handle_chunks);
  block_ordinal_count = 0;
  block_set_bits = 0;
  clear_word_pair(&action_handle_chunks);
  statement_count = 0;
  clear_word_pair(&object_handle_chunks);
  owner_ordinal_count = 0;
  clear_word_pair(&definition_handle_table);
  definition_count = 0;
  definition_set_bits = 0;
  clear_word_pair(variable_handle_chunks);
  membership_count = 0;
  membership_set_bits = 0;
  clear_word_pair(&lifetime_handle_chunks);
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
