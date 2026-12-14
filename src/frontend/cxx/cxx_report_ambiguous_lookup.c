#include "cxx_parse_state.h"
#include "driver_diagnostics.h"

extern char str_base_class_reference_is[];
extern char str_member_reference_is_amb[];
extern char identifier_text;

char cxx_report_ambiguous_lookup(const SdsSymbol *lookup_class, const SdsSymbol *base_class)
{
  if (base_class)
    return report_error_with_two_texts(str_base_class_reference_is, (int)lookup_class->name, (int)base_class->name);
  return report_error_with_two_texts(str_member_reference_is_amb, (int)lookup_class->name, (int)&identifier_text);
}
