/* 004662d0 cxx_spell_conversion_formals (READ: IDA. Formats the parameter list for a function derivation within a conversion operator name.) */
#include "ccm1q_raw.h"
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern void __cdecl cxx_spell_conversion_declarator(char *Source, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00465f14");
extern void __cdecl cxx_spell_conversion_base_type(char *Destination, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004663c8");
extern void __cdecl cxx_append_conversion_spelling(char *, const char *) __asm__("FUN_004664dd");
extern char str_cxx_conversion_parameter_separator[] __asm__("DAT_004a8cb0");
extern char str_cxx_conversion_parameter_list_close[] __asm__("DAT_004a8cb4");
void __cdecl cxx_spell_conversion_formals(char *parameter_list, SdsNominalRecordCandidate *cursor) __asm__("FUN_004662d0");

void __cdecl cxx_spell_conversion_formals(char *parameter_list, SdsNominalRecordCandidate *cursor)
{
  int i;
  SdsTypeHeaderCandidate parameter_type;
  SdsNominalRecordCandidate *parameter_record;
  char declarator_spelling[256];
  char base_spelling[256];

  *parameter_list = 40;
  parameter_list[1] = 0;
  for ( i = 0; ; ++i )
  {
    parameter_record = *next_parameter_record(&cursor, &cursor);
    if ( parameter_record->record_class_14 == 115 )
      break;
    copy_words8(&parameter_type, &parameter_record->type_header_18.kind_qualifiers);
    cxx_spell_conversion_declarator(declarator_spelling, &parameter_type);
    cxx_spell_conversion_base_type(base_spelling, &parameter_type);
    if ( i )
      cxx_append_conversion_spelling(parameter_list, str_cxx_conversion_parameter_separator);
    cxx_append_conversion_spelling(parameter_list, base_spelling);
    cxx_append_conversion_spelling(parameter_list, declarator_spelling);
  }
  cxx_append_conversion_spelling(parameter_list, str_cxx_conversion_parameter_list_close);
}
