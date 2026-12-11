/* 00432e6c cxx_is_parenthesized_declarator_name (READ: IDA. Checks for a parenthesized identifier without a visible ordinary symbol and restores the saved lookahead position on failure.) */
#include "ccm1q_raw.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern char *copy_token_name() __asm__("FUN_0041a8da");
extern int next_token() __asm__("FUN_0041a750");
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source) __asm__("FUN_0042ef6c");
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern SdsNominalRecordCandidate *__cdecl cxx_find_in_lookup_scopes(SdsTypeHeaderCandidate **path_out, int *status_out, int *access_out, void *lookup_state, char lookup_mode) __asm__("FUN_00431460");
extern void *__cdecl cxx_rewind_lookahead_tokens(const SdsDeclaratorLookahead *saved) __asm__("FUN_00433730");
int __cdecl cxx_is_parenthesized_declarator_name(SdsDeclaratorLookahead *saved) __asm__("FUN_00432e6c");

int __cdecl cxx_is_parenthesized_declarator_name(SdsDeclaratorLookahead *saved)
{
  int status_out;
  SdsClassLookupState lookup_scope;
  int following_token;
  SdsTypeHeaderCandidate *path_out;
  SdsNominalRecordCandidate *visible_symbol;

  if ( next_token() == 57 )
  {
    copy_token_name();
    if ( next_token() == 14 )
    {
      following_token = next_token();
      if ( following_token == 13 || following_token == 11 || following_token == 44 || following_token == 32 )
      {
        cxx_copy_lookup_state(&lookup_scope, &cxx_class_depth);
        if ( lookup_scope.depth )
        {
          visible_symbol = nullptr;
          if ( *(_WORD *)(scope_stack_top + 2) )
          {
            visible_symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(8);
            if ( visible_symbol )
            {
              if ( cxx_symbol_scope_id(lookup_scope.scopes[0]) >= (int)cxx_symbol_scope_id(visible_symbol) )
                visible_symbol = nullptr;
            }
          }
          if ( !visible_symbol )
            visible_symbol = cxx_find_in_lookup_scopes(&path_out, &status_out, &status_out, &lookup_scope, 0);
        }
        else
        {
          visible_symbol = (SdsNominalRecordCandidate *)ccm_find_internal_symbol(0);
        }
        if ( !visible_symbol )
          return 1;
      }
    }
  }
  cxx_rewind_lookahead_tokens(saved);
  return 0;
}
