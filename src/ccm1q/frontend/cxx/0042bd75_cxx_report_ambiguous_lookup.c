/* 0042bd75 cxx_report_ambiguous_lookup (READ: IDA. Reports an ambiguous member or base reference. The second stack parameter is unused.) */
#include "ccm1q_raw.h"
extern char __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_base_class_reference_is[] __asm__("s_base_class_reference_'%s::%s'_is_004a5658");
extern char str_member_reference_is_amb[] __asm__("s_member_reference_'%s::%s'_is_amb_004a5630");
extern char identifier_text __asm__("DAT_004be4e0");
char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class) __asm__("FUN_0042bd75");

char __cdecl cxx_report_ambiguous_lookup(int lookup_class, int unused_lookup_path, int base_class)
{
  if ( base_class )
    return report_error_with_two_texts(str_base_class_reference_is, lookup_class + 48, base_class + 48);
  else
    return report_error_with_two_texts(str_member_reference_is_amb, lookup_class + 48, (int)&identifier_text);
}
