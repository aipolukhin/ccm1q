/* Creates a temporary internal record view to copy the stored address in a reference member. */
#include "compiler_abi.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int *__cdecl new_scoped_symbol(int *, char *Source, char);
extern char reference_wrapper_tag_name[4];
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl make_tagged_type(int, int);
extern short push_new_scope();
extern int __cdecl add_member_symbol(SdsSymbol *, SdsTypeHeader *, int);
extern void advance_scope_stack();
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern char reference_wrapper_end_name[4];
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
SdsExpression *__cdecl cxx_build_reference_member_copy(unsigned int *member_type, SdsExpression *destination_object, SdsExpression *source_object);

SdsExpression *__cdecl cxx_build_reference_member_copy(unsigned int *member_type, SdsExpression *destination_object, SdsExpression *source_object)
{
  int record_bytes;
  SdsExpression *destination_record_address;
  SdsExpression *source_record_address;
  SdsTypeHeader source;
  int temporary_symbol;
  SdsTypeHeader type_header;
  int current_record;
  int wrapper_record;
  SdsExpression *destination_record;
  SdsExpression *source_record;

  copy_words8(&type_header, member_type);
  current_record = *new_scoped_symbol(&wrapper_record, reference_wrapper_tag_name, SDS_SYMBOL_STRUCT_TAG);
  record_bytes = backend_type_size_bytes(&type_header);
  *(unsigned int *)(current_record + 4) = record_bytes;
  *(unsigned int *)(current_record + 8) |= 0x88u;
  make_tagged_type((int)&source, wrapper_record);
  push_new_scope();
  temporary_symbol = add_member_symbol((SdsSymbol *)wrapper_record, &type_header, 0);
  current_record = temporary_symbol;
  *(unsigned int *)(temporary_symbol + 4) = 0;
  *(unsigned int *)(current_record + 8) |= 8u;
  advance_scope_stack();
  current_record = *ccm_create_internal_symbol(&temporary_symbol, reference_wrapper_end_name, SDS_SYMBOL_STRUCT_END, 0);
  *(unsigned int *)(current_record + 4) = 0;
  *(unsigned int *)(current_record + 8) |= 8u;
  make_pointer_type(&source, &type_header);
  destination_record_address = backend_convert_expression_type(destination_object, &type_header);
  destination_record = make_indirection(destination_record_address);
  source_record_address = backend_convert_expression_type(source_object, &type_header);
  source_record = make_indirection(source_record_address);
  return make_assignment(EXPR_ASSIGN, destination_record, source_record);
}
