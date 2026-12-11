/* 004663c8 cxx_spell_conversion_base_type (READ: IDA. Formats the base type and qualifiers used in a conversion operator name.) */
#include "ccm1q_raw.h"
extern void __cdecl cxx_append_conversion_spelling(char *, const char *) __asm__("FUN_004664dd");
extern char str_const[] __asm__("s_const:_004a8d20");
extern char str_volatile[] __asm__("s_volatile:_004a8d28");
extern char str_signed_004a8d34[] __asm__("s_signed:_004a8d34");
extern char str_unsigned[] __asm__("s_unsigned:_004a8d3c");
extern char *const cxx_conversion_base_type_spellings[9] __asm__("PTR_DAT_004a8cb8");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
void __cdecl cxx_spell_conversion_base_type(char *spelling, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004663c8");

void __cdecl cxx_spell_conversion_base_type(char *spelling, SdsTypeHeaderCandidate *type_header)
{
  SdsTypeDescriptorCandidate *class_descriptor;
  char *class_name;
  int base_type_code;

  *spelling = 0;
  base_type_code = type_header->kind_qualifiers & 0xF;
  if ( (type_header->kind_qualifiers & 0x40) != 0 )
    cxx_append_conversion_spelling(spelling, str_const);
  if ( (type_header->kind_qualifiers & 0x80u) != 0 )
    cxx_append_conversion_spelling(spelling, str_volatile);
  if ( base_type_code == 2 && (type_header->kind_qualifiers & 0x10) == 0 )
    cxx_append_conversion_spelling(spelling, str_signed_004a8d34);
  if ( (type_header->kind_qualifiers & 0x20) != 0 && base_type_code != 9 )
    cxx_append_conversion_spelling(spelling, str_unsigned);
  if ( base_type_code != 10 && base_type_code != 12 && base_type_code != 9 )
  {
    cxx_append_conversion_spelling(spelling, cxx_conversion_base_type_spellings[base_type_code]);
    return;
  }
  class_descriptor = struct_descriptor(type_header);
  class_name = cxx_class_name_text((SdsNominalRecordCandidate *)class_descriptor);
  cxx_append_conversion_spelling(spelling, class_name);
}
