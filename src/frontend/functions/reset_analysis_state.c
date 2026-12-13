#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl vfree(char *, unsigned int);
extern void *ccm1q_ref_pool;
extern unsigned int __cdecl clear_word_pair(void *);
extern unsigned int ccm1q_ref_block_handle_chunks[2];
extern int block_ordinal_count;
extern unsigned int block_set_bits;
extern SdsEventHandleChunk *ccm1q_ref_words;
extern unsigned int statement_count;
extern unsigned int ccm1q_ref_object_handle_chunks[2];
extern int owner_ordinal_count;
extern SdsEventHandleChunk *ccm1q_ref_definition_handle_table_storage;
extern unsigned int definition_count;
extern unsigned int definition_set_bits;
extern unsigned int ccm1q_ref_variable_handle_chunks[2];
extern unsigned int membership_count;
extern unsigned int membership_set_bits;
extern unsigned int ccm1q_ref_lifetime_handle_chunks[2];
extern int ccm1q_ref_lifetime_ordinal_count_storage;
extern SdsSourceScopeOwner *scope_owner_list;
extern int ccm1q_ref_owner_ordinal_limit_storage;
unsigned int __cdecl reset_analysis_state();

unsigned int __cdecl reset_analysis_state()
{
  unsigned int result;

  vfree((char *)ccm1q_ref_pool, 0);
  clear_word_pair(&ccm1q_ref_block_handle_chunks);
  block_ordinal_count = 0;
  block_set_bits = 0;
  clear_word_pair(&ccm1q_ref_words);
  statement_count = 0;
  clear_word_pair(&ccm1q_ref_object_handle_chunks);
  owner_ordinal_count = 0;
  clear_word_pair(&ccm1q_ref_definition_handle_table_storage);
  definition_count = 0;
  definition_set_bits = 0;
  clear_word_pair(ccm1q_ref_variable_handle_chunks);
  membership_count = 0;
  membership_set_bits = 0;
  clear_word_pair(&ccm1q_ref_lifetime_handle_chunks);
  ccm1q_ref_lifetime_ordinal_count_storage = 0;
  scope_owner_list = 0;
  result = compiler_options.scope_owner_limit;
  if ( compiler_options.scope_owner_limit )
  {
    ccm1q_ref_owner_ordinal_limit_storage = compiler_options.scope_owner_limit;
    return compiler_options.scope_owner_limit;
  }
  else
  {
    ccm1q_ref_owner_ordinal_limit_storage = -2;
  }
  return result;
}
