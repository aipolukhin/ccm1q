/* Recognizes built-in and qualified type names during declaration lookahead. Updates the input token on the qualified path. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "scanner_tokens.h"
#include "symbol_kinds.h"
extern int __cdecl cxx_copy_lookup_state(void *destination, const void *source);
extern SdsClassLookupState cxx_class_depth;
extern int next_token();
extern char *copy_token_name();
extern int cxx_lookahead_name_copied;
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_find_member_in_class(SdsSymbol *class_record, SdsSymbol **member_out, SdsTypeHeader **path_out, int *access_out, char lookup_mode);
extern SdsSymbol *__cdecl cxx_find_lookahead_type(int, SdsClassLookupState *);
extern int unget_token();
extern char cxx_builtin_type_tokens[9];
int __cdecl cxx_read_type_start(int *token_in_out);

int __cdecl cxx_read_type_start(int *token_in_out)
{
  int resolved_access;
  SdsClassLookupState scope_search;
  SdsTypeHeader *base_path;
  SdsSymbol *class_record;
  int lookup_flags;

  lookup_flags = 0;
  cxx_copy_lookup_state(&scope_search, &cxx_class_depth);
  if ( *token_in_out == TOKEN_SCOPE )
  {
    *token_in_out = next_token();
    if ( *token_in_out != TOKEN_IDENTIFIER )
      return 0;
    lookup_flags = 16;
    scope_search.depth = 0;
  }
  if ( *token_in_out == TOKEN_IDENTIFIER )
  {
    int next_token_code;
    class_record = 0;
    while ( 1 )
    {
      if ( !cxx_lookahead_name_copied )
        copy_token_name();
      cxx_lookahead_name_copied = 0;
      if ( class_record )
      {
        if ( class_record->record_class == SDS_SYMBOL_TYPEDEF || (class_record->flags & 0x4000) != 0 )
          class_record = (SdsSymbol *)struct_descriptor(&class_record->type_header);
        cxx_find_member_in_class(class_record, &class_record, &base_path, &resolved_access, 2);
      }
      else
      {
        class_record = cxx_find_lookahead_type(lookup_flags, &scope_search);
      }
      if ( !class_record )
        return 0;
      next_token_code = next_token();
      if ( next_token_code != TOKEN_SCOPE )
        break;
      *token_in_out = next_token();
      if ( *token_in_out != TOKEN_IDENTIFIER )
        break;
      if ( class_record->record_class != SDS_SYMBOL_STRUCT_TAG && class_record->record_class != SDS_SYMBOL_UNION_TAG )
      {
        if ( class_record->record_class != SDS_SYMBOL_TYPEDEF )
          break;
        if ( class_record->type_header.derivation_count )
          break;
        resolved_access = class_record->type_header.kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
        if ( resolved_access != 10 && resolved_access != 12 )
          break;
      }
    }
    if ( class_record->record_class == SDS_SYMBOL_STRUCT_TAG
      || class_record->record_class == SDS_SYMBOL_UNION_TAG
      || class_record->record_class == SDS_SYMBOL_ENUM_TAG
      || class_record->record_class == SDS_SYMBOL_TYPEDEF )
    {
      if ( next_token_code == TOKEN_SCOPE )
      {
        if ( *token_in_out != TOKEN_STAR )
        {
          unget_token();
          *token_in_out = TOKEN_SCOPE;
        }
        return 0;
      }
      else
      {
        unget_token();
        return 1;
      }
    }
    else
    {
      return 0;
    }
  }
  else
  {
    for ( size_t token_index = 0; token_index < sizeof cxx_builtin_type_tokens; ++token_index )
    {
      if ( cxx_builtin_type_tokens[token_index] == *token_in_out )
        return 1;
    }
    return 0;
  }
}
