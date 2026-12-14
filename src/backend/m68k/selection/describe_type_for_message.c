#include "compiler_abi.h"
#include "type_queries.h"

enum { TYPE_TEXT_CAPACITY = 56 };
extern char type_text_buffer[TYPE_TEXT_CAPACITY];
char *lib_strcat(char *Destination, const char *Source);
extern char str_const_2[];
extern char str_volatile_2[];
extern char str_pointer[];
extern char unknown_backend_type_name[];
extern char str_const_4[];
extern char str_volatile_4[];
extern char str_unsigned_2[];
extern const char *base_type_names[];
const char *describe_type_for_message(const SdsTypeHeader *type_header)
{
  char derivation_bits;

  type_text_buffer[0] = 0;
  if ( type_header->derivation_count )
  {
    derivation_bits = ccm_derivation_kind(type_header);
    if ( (derivation_bits & SDS_DERIVATION_POINTER) != 0 )
    {
      if ( (derivation_bits & SDS_DERIVATION_CONST) != 0 )
        lib_strcat(type_text_buffer, str_const_2);
      if ( (derivation_bits & SDS_DERIVATION_VOLATILE) != 0 )
        lib_strcat(type_text_buffer, str_volatile_2);
      lib_strcat(type_text_buffer, str_pointer);
    }
    else
    {
      lib_strcat(type_text_buffer, unknown_backend_type_name);
    }
  }
  else
  {
    if ( (type_header->kind_qualifiers & CCM1Q_TYPE_CONST) != 0 )
      lib_strcat(type_text_buffer, str_const_4);
    if ( (type_header->kind_qualifiers & CCM1Q_TYPE_VOLATILE) != 0 )
      lib_strcat(type_text_buffer, str_volatile_4);
    if ( (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 )
      lib_strcat(type_text_buffer, str_unsigned_2);
    lib_strcat(type_text_buffer, base_type_names[type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK]);
  }
  return type_text_buffer;
}
