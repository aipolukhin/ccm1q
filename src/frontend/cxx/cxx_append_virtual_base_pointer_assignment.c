/* Builds and appends the virtual base pointer assignment at the computed subobject offset. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl cxx_copy_stable_object_expression(int);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_virtual_base_member(SdsSymbol *descriptor, SdsSymbol *base_type);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_vbp_set[];
extern SdsExpression *__cdecl make_assignment(int, SdsExpression *, SdsExpression *node);
extern void __cdecl append_expression_sequence(SdsExpression **, SdsExpression *);
void __cdecl cxx_append_virtual_base_pointer_assignment(SdsExpression **initializer_chain, int object_expression, SdsSymbol *descriptor, unsigned int *virtual_base_type_header, unsigned int byte_offset);

void __cdecl cxx_append_virtual_base_pointer_assignment(SdsExpression **initializer_chain, int object_expression, SdsSymbol *descriptor, unsigned int *virtual_base_type_header, unsigned int byte_offset)
{
  SdsExpression *base_offset_object;
  SdsExpression *offset_argument_pair;
  SdsSymbol *virtual_base_type;
  SdsExpression *member_offset_object;
  SdsExpression *base_pointer_value;
  SdsExpression *pointer_assignment;
  unsigned int member_offset;
  SdsExpression *base_pointer_slot;
  SdsTypeHeader destination;
  SdsTypeHeader type_header;
  SdsSymbol *virtual_base_member;

  copy_words8(&type_header, virtual_base_type_header);
  make_pointer_type(&type_header, &destination);
  base_offset_object = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
  offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(base_offset_object, byte_offset, &destination);
  base_pointer_slot = make_indirection(offset_argument_pair);
  virtual_base_type = (SdsSymbol *)ccm_function_descriptor(&type_header);
  virtual_base_member = cxx_find_virtual_base_member(descriptor, virtual_base_type);
  if ( !virtual_base_member )
    ccm_template_error(str_vbp_set);
  member_offset = virtual_base_member->payload;
  member_offset_object = (SdsExpression *)cxx_copy_stable_object_expression(object_expression);
  base_pointer_value = (SdsExpression *)cxx_make_offset_argument_pair(member_offset_object, member_offset, &type_header);
  pointer_assignment = make_assignment(EXPR_ASSIGN, base_pointer_slot, base_pointer_value);
  append_expression_sequence(initializer_chain, (SdsExpression *)pointer_assignment);
}
