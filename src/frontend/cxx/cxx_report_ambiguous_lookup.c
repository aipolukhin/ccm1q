/* Reports an ambiguous member or base reference. The second stack parameter is unused. */
#include "compiler_abi.h"
extern char __cdecl report_error_with_two_texts(char *Format, int, int);
extern char str_base_class_reference_is[];
extern char str_member_reference_is_amb[];
extern char identifier_text;
char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class);

char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class)
{
  if ( base_class )
    return report_error_with_two_texts(str_base_class_reference_is, lookup_class + 48, base_class + 48);
  else
    return report_error_with_two_texts(str_member_reference_is_amb, lookup_class + 48, (int)&identifier_text);
}
