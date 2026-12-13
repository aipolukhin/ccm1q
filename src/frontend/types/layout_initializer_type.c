#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl type_base_code(unsigned char *);
extern int cxx_constructor_initializer;
extern int initializer_offset;
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern unsigned int __cdecl initialize_array(SdsTypeHeader *source);
extern void __cdecl cxx_construct_object(SdsTypeHeader *object_type, int parenthesized);
extern void __cdecl initialize_struct(SdsTypeHeader *);
extern int __cdecl cxx_is_constructed_aggregate(SdsTypeHeader *);
extern void __cdecl initialize_scalar(SdsTypeHeader *);
int __cdecl layout_initializer_type(SdsTypeHeader *type_header);

int __cdecl layout_initializer_type(SdsTypeHeader *type_header)
{
  int byte_count;
  int base_code;
  int open_bound;
  int constructor_initializer;

  base_code = type_base_code(type_header);
  constructor_initializer = cxx_constructor_initializer;
  cxx_constructor_initializer = 0;
  open_bound = 0;
  byte_count = initializer_offset;
  if ( base_code != 768 || ccm_header_mode_word(type_header) )
    initializer_offset = allocate_member_offset(&byte_count, type_header, 5, 0);
  if ( base_code == 768 )
  {
    open_bound = initialize_array(type_header);
  }
  else if ( base_code == 10 )
  {
    if ( compiler_options.dialect && cxx_is_constructed_aggregate(type_header) )
      cxx_construct_object(type_header, constructor_initializer);
    else
      initialize_struct(type_header);
  }
  else
  {
    initialize_scalar(type_header);
  }
  initializer_offset = byte_count;
  return open_bound;
}
