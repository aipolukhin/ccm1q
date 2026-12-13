/* Adjusts an object expression to the selected base, including the indirect offset through a virtual base pointer. */
#include "compiler_abi.h"
extern int __cdecl cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset);
extern char __cdecl ccm_template_error(char *message) __attribute__((noreturn));
extern char str_cxxfbcl[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern ccm1q_expression_view *__cdecl cxx_make_offset_argument_pair(SdsExpression *first, unsigned int byte_offset, SdsTypeHeader *offset_type);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern SdsExpression *__cdecl make_indirection(SdsExpression *);
ccm1q_expression_view *__cdecl cxx_build_base_object_argument(SdsExpression *first, SdsSymbol *derived_class, SdsSymbol *base_record);

ccm1q_expression_view *__cdecl cxx_build_base_object_argument(
        SdsExpression *first,
        SdsSymbol *derived_class,
        SdsSymbol *base_record)
{
  SdsExpression *offset_argument_pair;
  int virtual_pointer_offset;
  unsigned int byte_offset;
  SdsTypeHeader destination;
  SdsTypeHeader source;
  int fixed_offset;
  SdsExpression *firsta;

  byte_offset = cxx_base_offset(derived_class, base_record, &fixed_offset, &virtual_pointer_offset);
  if ( byte_offset == -1 )
    ccm_template_error(str_cxxfbcl);
  copy_words8(&source, &base_record->type_header.kind_qualifiers);
  if ( fixed_offset == -1 )
    return cxx_make_offset_argument_pair(first, byte_offset, &source);
  make_pointer_type(&source, &destination);
  offset_argument_pair = (SdsExpression *)cxx_make_offset_argument_pair(first, virtual_pointer_offset, &destination);
  firsta = make_indirection(offset_argument_pair);
  return cxx_make_offset_argument_pair(firsta, fixed_offset, &source);
}
