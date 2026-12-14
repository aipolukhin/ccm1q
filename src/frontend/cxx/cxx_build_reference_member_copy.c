/* Creates a temporary internal record view to copy the stored address in a reference member. */
#include "compiler_abi.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "expression_operands.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"

extern char reference_wrapper_tag_name[4];
short push_new_scope(void);
void advance_scope_stack(void);
extern char reference_wrapper_end_name[4];
void make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
SdsExpression *cxx_build_reference_member_copy(const SdsTypeHeader *member_type, SdsExpression *destination_object, SdsExpression *source_object)
{
  int record_bytes;
  SdsExpression *destination_record_address;
  SdsExpression *source_record_address;
  SdsTypeHeader source;
  SdsTypeHeader type_header;
  SdsSymbol *current_record;
  SdsSymbol *wrapper_record;
  SdsExpression *destination_record;
  SdsExpression *source_record;

  type_header = *member_type;
  wrapper_record = new_scoped_symbol(reference_wrapper_tag_name, SDS_SYMBOL_STRUCT_TAG);
  current_record = wrapper_record;
  record_bytes = backend_type_size_bytes(&type_header);
  current_record->payload = record_bytes;
  current_record->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT | 0x80u;
  make_tagged_type(&source, current_record);
  push_new_scope();
  current_record = add_member_symbol(wrapper_record, &type_header, 0);
  current_record->payload = 0;
  current_record->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  advance_scope_stack();
  current_record = ccm_create_internal_symbol(reference_wrapper_end_name, SDS_SYMBOL_STRUCT_END, 0);
  current_record->payload = 0;
  current_record->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
  make_pointer_type(&source, &type_header);
  destination_record_address = backend_convert_expression_type(destination_object, &type_header);
  destination_record = make_indirection(destination_record_address);
  source_record_address = backend_convert_expression_type(source_object, &type_header);
  source_record = make_indirection(source_record_address);
  return make_assignment(EXPR_ASSIGN, destination_record, source_record);
}
