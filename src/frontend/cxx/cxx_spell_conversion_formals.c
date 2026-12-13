/* Formats the parameter list for a function derivation within a conversion operator name. */
#include "compiler_abi.h"
#include "symbol_kinds.h"
extern SdsSymbol **__cdecl next_parameter_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern void __cdecl cxx_spell_conversion_declarator(char *Source, SdsTypeHeader *type_header);
extern void __cdecl cxx_spell_conversion_base_type(char *Destination, SdsTypeHeader *type_header);
extern void __cdecl cxx_append_conversion_spelling(char *, const char *);
extern char str_cxx_conversion_parameter_separator[];
extern char str_cxx_conversion_parameter_list_close[];
void __cdecl cxx_spell_conversion_formals(char *parameter_list, SdsSymbol *cursor);

void __cdecl cxx_spell_conversion_formals(char *parameter_list, SdsSymbol *cursor)
{
  int i;
  SdsTypeHeader parameter_type;
  SdsSymbol *parameter_record;
  char declarator_spelling[256];
  char base_spelling[256];

  *parameter_list = 40;
  parameter_list[1] = 0;
  for ( i = 0; ; ++i )
  {
    parameter_record = *next_parameter_record(&cursor, &cursor);
    if ( parameter_record->record_class == SDS_SYMBOL_FORMAL_END )
      break;
    copy_words8(&parameter_type, &parameter_record->type_header.kind_qualifiers);
    cxx_spell_conversion_declarator(declarator_spelling, &parameter_type);
    cxx_spell_conversion_base_type(base_spelling, &parameter_type);
    if ( i )
      cxx_append_conversion_spelling(parameter_list, str_cxx_conversion_parameter_separator);
    cxx_append_conversion_spelling(parameter_list, base_spelling);
    cxx_append_conversion_spelling(parameter_list, declarator_spelling);
  }
  cxx_append_conversion_spelling(parameter_list, str_cxx_conversion_parameter_list_close);
}
