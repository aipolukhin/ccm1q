/* Searches constructor overloads for one callable with no explicit arguments and reports the matched constructor access. */
#include "compiler_abi.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl first_constructor_record(SdsSymbol *descriptor);
extern SdsSymbol *__cdecl cxx_find_virtual_base_list(SdsSymbol *descriptor);
extern char identifier_text;
extern int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeader *function_type, unsigned int flags);
extern SdsSymbol *__cdecl cxx_next_same_name_in_scope(SdsSymbol *initial_symbol, unsigned int lookup_flags);
int __cdecl cxx_default_constructor_missing(SdsTypeHeader *class_type, int *access_out);

int __cdecl cxx_default_constructor_missing(SdsTypeHeader *class_type, int *access_out)
{
  int encoded_parameter_count;
  int marked_parameters;
  SdsSymbol *virtual_base_list;
  int saved_identifier_first_byte;
  int required_parameter_count;
  SdsSymbol *class_record;
  SdsSymbol *constructor;
  int implicit_parameter_count;

  *access_out = 0;
  class_record = (SdsSymbol *)ccm_function_descriptor(class_type);
  constructor = first_constructor_record(class_record);
  if ( !constructor )
    return 0;
  virtual_base_list = cxx_find_virtual_base_list(class_record);
  implicit_parameter_count = virtual_base_list != 0;
  saved_identifier_first_byte = identifier_text;
  identifier_text = 0;
  while ( 1 )
  {
    encoded_parameter_count = cxx_count_function_parameters(&marked_parameters, &constructor->type_header, 8u);
    required_parameter_count = encoded_parameter_count < 0 ? -(encoded_parameter_count + 1) - marked_parameters : encoded_parameter_count - marked_parameters;
    if ( implicit_parameter_count == required_parameter_count )
      break;
    constructor = cxx_next_same_name_in_scope(constructor, 0);
    if ( !constructor )
    {
      identifier_text = saved_identifier_first_byte;
      return 1;
    }
  }
  if ( (constructor->flags & 0x800) != 0 )
  {
    *access_out = -1;
  }
  else if ( (constructor->flags & 0x1000) != 0 )
  {
    *access_out = 1;
  }
  identifier_text = saved_identifier_first_byte;
  return 0;
}
