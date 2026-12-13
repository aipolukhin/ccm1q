#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_invalid_void_parameter[];
extern int __cdecl header_is_void(unsigned char *);
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern void __cdecl make_pointer_type(SdsTypeHeader *source, SdsTypeHeader *destination);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned int __cdecl copy_type_derivations(SdsTypeHeader *type_header, SdsTypeHeader *, unsigned int);
extern int __cdecl set_derivation(int, int, int, int);
extern int __cdecl cxx_is_abstract_class(SdsTypeHeader *, int);
extern char str_cannot_instantiate_abstract_clas[];
int __cdecl adjust_parameter_type(SdsTypeHeader *type_header);

int __cdecl adjust_parameter_type(SdsTypeHeader *type_header)
{
  int result;
  int parameter_derivation;
  SdsTypeHeader destination;

  if ( header_is_void(type_header) )
  {
    ccm_raw_template_message(str_invalid_void_parameter);
    type_header->kind_qualifiers = CCM1Q_TYPE_KIND_INT;
    type_header->derivation_count = 0;
  }
  parameter_derivation = ccm_derivation_kind(type_header);
  if ( parameter_derivation == 2 )
  {
    make_pointer_type(type_header, &destination);
    copy_words8(type_header, &destination);
  }
  else if ( parameter_derivation == 3 )
  {
    copy_words8(&destination, type_header);
    copy_type_derivations(&destination, type_header, 0);
    set_derivation((int)type_header, 0, 4, 0);
  }
  result = compiler_options.dialect;
  if ( compiler_options.dialect )
  {
    result = cxx_is_abstract_class(type_header, 0);
    if ( result )
      return ccm_raw_template_message(str_cannot_instantiate_abstract_clas);
  }
  return result;
}
