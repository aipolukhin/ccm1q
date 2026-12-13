/* Speculatively reads tokens past the left parenthesis to distinguish an initializer from a function declarator and restores lookahead state. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *);
extern int next_token();
extern char *copy_token_name();
extern int peek_token();
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *);
extern int __cdecl cxx_is_noninitializer_prefix(int);
extern int __cdecl cxx_read_type_start(int *);
extern void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *);
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern SdsClassLookupState name_lookup_cache;
extern int cxx_explicit_scope;
extern int cxx_lookahead_name_copied;
int __cdecl cxx_paren_is_initializer(void);

int __cdecl cxx_paren_is_initializer(void)
{
  int is_initializer;
  int following_token;
  SdsClassLookupState saved_class_scopes;
  int lookahead_code;
  SdsDeclaratorLookahead saved_lookahead;

  cxx_begin_declarator_lookahead(&saved_lookahead);
  lookahead_code = next_token();
  if ( lookahead_code == TOKEN_IDENTIFIER )
  {
    copy_token_name();
    following_token = peek_token();
    if ( following_token == TOKEN_COMMA || following_token == TOKEN_RIGHT_PAREN )
    {
      do
        lookahead_code = next_token();
      while ( lookahead_code == TOKEN_COMMA && next_token() == TOKEN_IDENTIFIER );
      if ( lookahead_code == TOKEN_RIGHT_PAREN )
      {
        lookahead_code = next_token();
        if ( lookahead_code == TOKEN_LEFT_BRACE || cxx_is_noninitializer_prefix(lookahead_code) || cxx_read_type_start(&lookahead_code) )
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
  if ( lookahead_code == TOKEN_IDENTIFIER )
    cxx_lookahead_name_copied = 1;
  while ( lookahead_code != TOKEN_ELLIPSIS )
  {
    if ( !cxx_read_type_start(&lookahead_code) )
    {
      is_initializer = cxx_is_noninitializer_prefix(lookahead_code) == 0;
      goto restore_lookahead;
    }
    if ( next_token() != TOKEN_LEFT_PAREN || next_token() != TOKEN_IDENTIFIER || next_token() != TOKEN_RIGHT_PAREN )
    {
      is_initializer = 0;
      goto restore_lookahead;
    }
    lookahead_code = next_token();
    if ( lookahead_code != TOKEN_COMMA )
      break;
    lookahead_code = next_token();
  }
  if ( lookahead_code == TOKEN_ELLIPSIS )
    lookahead_code = next_token();
  is_initializer = lookahead_code != TOKEN_RIGHT_PAREN;
restore_lookahead:
  if ( cxx_explicit_scope )
    cxx_copy_lookup_state(&cxx_class_depth, &saved_class_scopes);
  cxx_restore_declarator_lookahead(&saved_lookahead);
  return is_initializer;
}
