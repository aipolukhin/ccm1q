/* Builds a synthesized method parameter list and derivation descriptor, including the reserved this and that names. */
#include "compiler_abi.h"
#include "frontend_scope.h"
#include "symbol_kinds.h"

void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *parameter_type);
short push_numbered_scope(void);
int *ccm_create_internal_symbol(int *, char *Source, char, int);
extern char str_thunk_this_parameter[];
int allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern char str_dtor[];
extern char str_thunk_that_parameter[];
int *allocate_derivation_table(int *, short);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
int set_derivation_at(int, int, int, int);
int cxx_encode_formal_byte_count(int);
SdsDerivationEntry *cxx_make_thunk_parameter_table(SdsTypeHeader *type_header, int thunk_kind, short derivation_size)
{
  unsigned int class_referent;
  int formal_list_flags;
  SdsDerivationEntry *formals_derivation;
  int byte_count;
  SdsTypeHeader parameter_type;
  SdsFunctionDescriptor *formal_list;
  SdsSymbol *parameter_symbol;

  make_pointer_type(type_header, &parameter_type);
  byte_count = 0;
  push_numbered_scope();
  ccm_create_internal_symbol((int *)&formal_list, 0, SDS_SYMBOL_FORMAL_LIST, 0);
  ccm_create_internal_symbol((int *)&parameter_symbol, str_thunk_this_parameter, SDS_SYMBOL_FRAME_OBJECT, 0);
  parameter_symbol->flags |= SDS_SYMBOL_FORMAL_PARAMETER;
  parameter_symbol->type_header = parameter_type;
  allocate_member_offset(&byte_count, &parameter_type, 3, 0);
  if ( thunk_kind == 2 )
  {
    ccm_create_internal_symbol((int *)&parameter_symbol, str_dtor, SDS_SYMBOL_FRAME_OBJECT, 0);
    parameter_symbol->flags |= SDS_SYMBOL_FORMAL_PARAMETER;
    parameter_type.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    parameter_type.derivation_count = 0;
    parameter_symbol->type_header = parameter_type;
    allocate_member_offset(&byte_count, &parameter_type, 3, 0);
  }
  else if ( thunk_kind == 3 || thunk_kind == 4 )
  {
    ccm_create_internal_symbol((int *)&parameter_symbol, str_thunk_that_parameter, SDS_SYMBOL_FRAME_OBJECT, 0);
    parameter_symbol->flags |= SDS_SYMBOL_FORMAL_PARAMETER;
    allocate_derivation_table((int *)&parameter_type.derivation_table, 2);
    parameter_type.kind_qualifiers = type_header->kind_qualifiers;
    parameter_type.derivation_count = 1;
    parameter_type.derivation_index = 0;
    set_derivation(&parameter_type, 0, 8, 0);
    class_referent = ccm_function_descriptor(type_header);
    set_derivation_at((int)&parameter_type, 1, 0, class_referent);
    parameter_symbol->type_header = parameter_type;
    allocate_member_offset(&byte_count, &parameter_type, 3, 0);
  }
  ccm_create_internal_symbol((int *)&parameter_symbol, 0, SDS_SYMBOL_FORMAL_END, 0);
  advance_counter();
  formal_list_flags = cxx_encode_formal_byte_count(byte_count);
  formal_list->flags_and_parameter_count = formal_list_flags;
  allocate_derivation_table((int *)&formals_derivation, derivation_size);
  formals_derivation->kind_or_flags = SDS_DERIVATION_FUNCTION;
  formals_derivation->polymorphic_payload = (unsigned int)formal_list;
  return formals_derivation;
}
