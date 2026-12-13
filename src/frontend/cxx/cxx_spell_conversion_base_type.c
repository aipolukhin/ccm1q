/* Formats the base type and qualifiers used in a conversion operator name. */
#include "compiler_abi.h"
extern void __cdecl cxx_append_conversion_spelling(char *, const char *);
extern char str_const[];
extern char str_volatile[];
extern char str_signed_2[];
extern char str_unsigned[];
extern char *const cxx_conversion_base_type_spellings[9];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
void __cdecl cxx_spell_conversion_base_type(char *spelling, SdsTypeHeader *type_header);

void __cdecl cxx_spell_conversion_base_type(char *spelling, SdsTypeHeader *type_header)
{
  SdsTypeDescriptor *class_descriptor;
  char *class_name;
  int base_type_code;

  *spelling = 0;
  base_type_code = type_header->kind_qualifiers & CCM1Q_TYPE_BASE_MASK;
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_CONST) != 0 )
    cxx_append_conversion_spelling(spelling, str_const);
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_VOLATILE) != 0 )
    cxx_append_conversion_spelling(spelling, str_volatile);
  if ( base_type_code == 2 && (type_header->kind_qualifiers & CCM1Q_TYPE_IMPLICIT_SIGNEDNESS) == 0 )
    cxx_append_conversion_spelling(spelling, str_signed_2);
  if ( (type_header->kind_qualifiers & CCM1Q_TYPE_UNSIGNED) != 0 && base_type_code != 9 )
    cxx_append_conversion_spelling(spelling, str_unsigned);
  if ( base_type_code != 10 && base_type_code != 12 && base_type_code != 9 )
  {
    cxx_append_conversion_spelling(spelling, cxx_conversion_base_type_spellings[base_type_code]);
    return;
  }
  class_descriptor = struct_descriptor(type_header);
  class_name = cxx_class_name_text((SdsSymbol *)class_descriptor);
  cxx_append_conversion_spelling(spelling, class_name);
}
