/* 00432955 cxx_paren_is_initializer (READ: IDA. Speculatively reads tokens past the left parenthesis to distinguish an initializer from a function declarator and restores lookahead state.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *) __asm__("FUN_004323d7");
extern int next_token() __asm__("FUN_0041a750");
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int peek_token() __asm__("FUN_0041a8b7");
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *) __asm__("FUN_00432481");
extern int __cdecl cxx_is_noninitializer_prefix(int) __asm__("FUN_00433466");
extern int __cdecl cxx_read_type_start(int *) __asm__("FUN_00433204");
extern void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *) __asm__("FUN_00433730");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern int cxx_explicit_scope __asm__("DAT_004bdc0c");
extern int cxx_lookahead_name_copied __asm__("DAT_004b7b34");
BOOL __cdecl cxx_paren_is_initializer(void) __asm__("FUN_00432955");

BOOL __cdecl cxx_paren_is_initializer(void)
{
  BOOL is_initializer;
  int following_token;
  SdsClassLookupState saved_class_scopes;
  int lookahead_code;
  SdsDeclaratorLookahead saved_lookahead;

  cxx_begin_declarator_lookahead(&saved_lookahead);
  lookahead_code = next_token();
  if ( lookahead_code == 57 )
  {
    copy_token_name();
    following_token = peek_token();
    if ( following_token == 44 || following_token == 14 )
    {
      do
        lookahead_code = next_token();
      while ( lookahead_code == 44 && next_token() == 57 );
      if ( lookahead_code == 14 )
      {
        lookahead_code = next_token();
        if ( lookahead_code == 39 || cxx_is_noninitializer_prefix(lookahead_code) || cxx_read_type_start(&lookahead_code) )
        {
          cxx_restore_declarator_lookahead(&saved_lookahead);
          return 0;
        }
      }
      cxx_rewind_lookahead_tokens(&saved_lookahead);
      lookahead_code = next_token();
      copy_token_name();
    }
  }
  if ( cxx_explicit_scope )
  {
    cxx_copy_lookup_state(&saved_class_scopes, &cxx_class_depth);
    cxx_copy_lookup_state(&cxx_class_depth, &name_lookup_cache);
  }
  if ( lookahead_code == 57 )
    cxx_lookahead_name_copied = 1;
  while ( lookahead_code != 30 )
  {
    if ( !cxx_read_type_start(&lookahead_code) )
    {
      is_initializer = cxx_is_noninitializer_prefix(lookahead_code) == 0;
      goto restore_lookahead;
    }
    if ( next_token() != 13 || next_token() != 57 || next_token() != 14 )
    {
      is_initializer = 0;
      goto restore_lookahead;
    }
    lookahead_code = next_token();
    if ( lookahead_code != 44 )
      break;
    lookahead_code = next_token();
  }
  if ( lookahead_code == 30 )
    lookahead_code = next_token();
  is_initializer = lookahead_code != 14;
restore_lookahead:
  if ( cxx_explicit_scope )
    cxx_copy_lookup_state(&cxx_class_depth, &saved_class_scopes);
  cxx_restore_declarator_lookahead(&saved_lookahead);
  return is_initializer;
}
