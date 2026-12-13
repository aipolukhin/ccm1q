/* Checks how a member function address is used, resolves its qualified symbol and queues that symbol. All callers discard EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern char *__cdecl diagnostic_context_text(int);
extern char __cdecl report_error_with_text(char *, int);
extern char str_cannot_use_static_member_funct[];
extern char str_cannot_take_address_of_destruc[];
extern char str_cannot_use_nonstatic_member_fu[];
extern int __cdecl derivation_has_kind16(SdsTypeHeader *);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern char __cdecl ccm_template_error(char *);
extern char str_cxxfptr[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern void *__cdecl cxx_push_class_scope(void *, SdsSymbol *);
extern SdsSymbol *__cdecl cxx_find_or_declare_qualified_method(SdsSymbol *, SdsClassLookupState *);
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern short __cdecl queue_cxx_static_initializer(SdsSymbol *);
void __cdecl cxx_check_member_function_address(SdsExpression *function_expression, int argument_index, int address_mode);

void __cdecl cxx_check_member_function_address(SdsExpression *function_expression, int argument_index, int address_mode)
{
  SdsTypeHeader *function_type = &function_expression->type_header;
  SdsSymbol *symbol = (SdsSymbol *)function_expression->value_or_left;
  if ( address_mode == 1 || (address_mode == -1 && derivation_has_kind16(function_type)) )
  {
    if ( address_mode != -1 && (symbol->flags & 0x2000000) != 0 )
    {
      report_error_with_text(str_cannot_use_static_member_funct, (int)diagnostic_context_text(argument_index));
      return;
    }
    if ( (symbol->member_function_flags & 8) != 0 )
      report_error_with_text(str_cannot_take_address_of_destruc, (int)diagnostic_context_text(argument_index));
  }
  else if ( !address_mode && symbol->record_class == SDS_SYMBOL_MEMBER && (symbol->flags & 0x2000000) == 0 )
  {
    report_error_with_text(str_cannot_use_nonstatic_member_fu, (int)diagnostic_context_text(argument_index));
    return;
  }

  if ( symbol->record_class == SDS_SYMBOL_MEMBER )
  {
    SdsTypeHeader owner_type;
    copy_words8((unsigned int *)&owner_type, (const unsigned int *)function_type);
    if ( !derivation_has_kind16(&owner_type) )
    {
      if ( owner_type.derivation_index <= 0 )
        ccm_template_error(str_cxxfptr);
      else
      {
        --owner_type.derivation_index;
        if ( !derivation_has_kind16(&owner_type) )
          ccm_template_error(str_cxxfptr);
      }
    }
    SdsClassLookupState lookup_state;
    lookup_state.depth = 0;
    SdsSymbol *owner = (SdsSymbol *)ccm_function_descriptor(&owner_type);
    cxx_push_class_scope(&lookup_state, owner);
    SdsSymbol *qualified_symbol = cxx_find_or_declare_qualified_method(symbol, &lookup_state);
    if ( (symbol->flags & 0x2000000) != 0 )
    {
      function_expression->value_or_left = (unsigned int)qualified_symbol;
      make_pointer_type(&qualified_symbol->type_header, function_type);
    }
    symbol = qualified_symbol;
  }
  queue_cxx_static_initializer(symbol);
}
