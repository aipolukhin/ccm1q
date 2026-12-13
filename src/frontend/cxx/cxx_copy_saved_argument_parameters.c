/* Recreates the saved parameter symbols in the active scope and queues their required destruction. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int internal_symbol_tail;
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int current_block_scope;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_expression_destructor_records;
extern int cxx_temporaries_pending;
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *input_type);
int __cdecl cxx_copy_saved_argument_parameters(SdsSymbol *saved_formals);

int __cdecl cxx_copy_saved_argument_parameters(SdsSymbol *saved_formals)
{
  SdsSymbol *symbol;
  int previous_symbol_tail;
  SdsSymbol *copied_parameter;
  SdsSymbol *cursor;

  if ( !saved_formals )
    return 0;
  cursor = saved_formals;
  previous_symbol_tail = internal_symbol_tail;
  while ( 1 )
  {
    copied_parameter = *next_parameter_record(&cursor, &cursor);
    if ( copied_parameter->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    ccm_create_internal_symbol((int *)&symbol, copied_parameter->name, SDS_SYMBOL_FRAME_OBJECT, 0);
    copied_parameter = symbol;
    symbol->flags = 328;
    copied_parameter->flags |= cursor->flags & 0x8400402;
    copy_words8(&copied_parameter->type_header.kind_qualifiers, &cursor->type_header.kind_qualifiers);
    copied_parameter->declaration_block_scope = current_block_scope;
    if ( (copied_parameter->flags & 2) != 0 && (copied_parameter->flags & 0x8000000) == 0 )
    {
      if ( cxx_type_needs_destruction(&copied_parameter->type_header) )
      {
        append_symbol_to_block_list(symbol, &cxx_expression_destructor_records);
        ++cxx_temporaries_pending;
      }
    }
  }
  return previous_symbol_tail;
}
