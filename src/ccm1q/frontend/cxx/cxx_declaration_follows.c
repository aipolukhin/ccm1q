/* Looks ahead for a declaration and restores the token and symbol state before returning. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "cxx_parse_state.h"
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern SdsSymbol *__cdecl cxx_find_lookahead_type(int flags, SdsClassLookupState *lookup_state);
extern char *__cdecl cxx_begin_declarator_lookahead(SdsDeclaratorLookahead *saved);
extern int next_token();
extern int __cdecl cxx_scan_declarator_tokens(int);
extern int __cdecl cxx_is_parenthesized_declarator_name(SdsDeclaratorLookahead *saved);
extern void __cdecl cxx_restore_declarator_lookahead(const SdsDeclaratorLookahead *saved);
extern SdsClassLookupState name_lookup_cache;
extern int cxx_lookahead_name_copied;
extern int peek_token();
extern int __cdecl cxx_is_noninitializer_prefix(int token);
extern int __cdecl cxx_read_type_start(int *token_in_out);
int __cdecl cxx_declaration_follows(int identifier_already_read, int next_token_code);

int __cdecl cxx_declaration_follows(int identifier_already_read, int next_token_code)
{
  int known_type_result;
  int inferred_type_result;
  SdsClassLookupState lookup_scope;
  int token;
  SdsDeclaratorLookahead saved;
  SdsSymbol *lookahead_type;

  if ( identifier_already_read )
  {
    if ( name_lookup_cache.depth != -1 || next_token_code != 53 )
    {
      cxx_copy_lookup_state(&lookup_scope, &cxx_class_depth);
      lookahead_type = cxx_find_lookahead_type(0, &lookup_scope);
      if ( !lookahead_type || next_token_code == 11 )
        return 0;
      cxx_begin_declarator_lookahead(&saved);
      if ( next_token_code == 13 )
      {
        token = next_token();
        if ( cxx_is_parenthesized_declarator_name(&saved) )
        {
          known_type_result = 1;
        }
        else
        {
          token = next_token();
          known_type_result = cxx_scan_declarator_tokens(1);
        }
      }
      else if ( next_token_code == 57 )
      {
        known_type_result = 1;
      }
      else
      {
        known_type_result = cxx_scan_declarator_tokens(0);
      }
      cxx_restore_declarator_lookahead(&saved);
      return known_type_result;
    }
    cxx_begin_declarator_lookahead(&saved);
    cxx_lookahead_name_copied = 1;
    token = TOKEN_IDENTIFIER;
  }
  else
  {
    token = peek_token();
    if ( cxx_is_noninitializer_prefix(token) || token == TOKEN_KEYWORD_TEMPLATE )
      return 1;
    if ( token != TOKEN_IDENTIFIER && token != TOKEN_SCOPE && !cxx_read_type_start(&token) )
      return 0;
    cxx_begin_declarator_lookahead(&saved);
    token = next_token();
  }
  inferred_type_result = cxx_read_type_start(&token);
  if ( inferred_type_result && next_token() == TOKEN_LEFT_PAREN )
  {
    if ( cxx_is_parenthesized_declarator_name(&saved) )
    {
      inferred_type_result = 1;
    }
    else
    {
      token = next_token();
      cxx_read_type_start(&token);
      token = next_token();
      inferred_type_result = cxx_scan_declarator_tokens(1);
    }
  }
  cxx_restore_declarator_lookahead(&saved);
  return inferred_type_result;
}
