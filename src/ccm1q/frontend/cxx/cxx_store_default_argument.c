/* Adds or replaces a stored default expression and its paired synthetic scope descriptor. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern SdsSymbol *__cdecl set_reverse_compiler_list_entry(SdsNameListBlock *, int, int, SdsSymbol *);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern SdsSymbol *internal_symbol_tail;
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
void *__cdecl cxx_store_default_argument(SdsSymbol *expression_record, SdsSymbol *declaration, SdsNameListBlock **expression_blocks, SdsNameListBlock **scope_blocks, int argument_index, int existing_count);

void *__cdecl cxx_store_default_argument(
        SdsSymbol *expression_record,
        SdsSymbol *declaration,
        SdsNameListBlock **expression_blocks,
        SdsNameListBlock **scope_blocks,
        int argument_index,
        int existing_count)
{
  SdsSymbol *next_declaration;
  SdsSymbol *scope_marker;

  scope_marker = 0;
  if ( existing_count )
    set_reverse_compiler_list_entry(*expression_blocks, argument_index, existing_count, expression_record);
  else
    append_symbol_to_block_list(expression_record, expression_blocks);
  if ( internal_symbol_tail != declaration )
  {
    while ( 1 )
    {
      next_declaration = declaration->next;
      if ( !next_declaration || next_declaration->record_class != SDS_SYMBOL_FORMAL_LIST )
        break;
      while ( (*next_parameter_record(&next_declaration, &next_declaration))->record_class != SDS_SYMBOL_FORMAL_END )
        ;
      declaration = next_declaration;
    }
    if ( next_declaration )
    {
      next_declaration = internal_symbol_tail;
      ccm_create_internal_symbol((unsigned int *)&scope_marker, 0, SDS_SYMBOL_FORMAL_LIST, 0);
      scope_marker->flags |= 8u;
      internal_symbol_tail = next_declaration;
      next_declaration = declaration->next;
      scope_marker->next = next_declaration;
      declaration->next = scope_marker;
      ccm_create_internal_symbol((unsigned int *)&next_declaration, 0, SDS_SYMBOL_FORMAL_END, 0);
      next_declaration->flags |= 8u;
    }
  }
  if ( existing_count )
    return set_reverse_compiler_list_entry(*scope_blocks, argument_index, existing_count, scope_marker);
  else
    return append_symbol_to_block_list(scope_marker, scope_blocks);
}
