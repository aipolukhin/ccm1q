/* Checks for a parenthesized identifier without a visible ordinary symbol and restores the saved lookahead position on failure. */
#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char *copy_token_name();
extern int next_token();
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern int __cdecl ccm_find_internal_symbol(char);
extern int scope_stack_top;
extern SdsSymbol *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeader **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode);
extern void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *saved);
int __cdecl cxx_is_parenthesized_declarator_name(SdsDeclaratorLookahead *saved);

int __cdecl cxx_is_parenthesized_declarator_name(SdsDeclaratorLookahead *saved)
{
  int status_out;
  SdsClassLookupState lookup_scope;
  int following_token;
  SdsTypeHeader *path_out;
  SdsSymbol *visible_symbol;

  if ( next_token() == TOKEN_IDENTIFIER )
  {
    copy_token_name();
    if ( next_token() == TOKEN_RIGHT_PAREN )
    {
      following_token = next_token();
      if ( following_token == TOKEN_LEFT_PAREN || following_token == TOKEN_ASSIGN || following_token == TOKEN_COMMA || following_token == TOKEN_SEMICOLON )
      {
        cxx_copy_lookup_state(&lookup_scope, &cxx_class_depth);
        if ( lookup_scope.depth )
        {
          visible_symbol = 0;
          if ( *(unsigned short *)(scope_stack_top + 2) )
          {
            visible_symbol = (SdsSymbol *)ccm_find_internal_symbol(8);
            if ( visible_symbol )
            {
              if ( cxx_symbol_scope_id(lookup_scope.scopes[0]) >= (int)cxx_symbol_scope_id(visible_symbol) )
                visible_symbol = 0;
            }
          }
          if ( !visible_symbol )
            visible_symbol = cxx_find_in_lookup_scopes(&path_out, &status_out, &status_out, &lookup_scope, 0);
        }
        else
        {
          visible_symbol = (SdsSymbol *)ccm_find_internal_symbol(0);
        }
        if ( !visible_symbol )
          return 1;
      }
    }
  }
  cxx_rewind_lookahead_tokens(saved);
  return 0;
}
