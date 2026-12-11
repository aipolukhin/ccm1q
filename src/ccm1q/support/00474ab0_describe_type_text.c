/* 00474ab0 describe_type_text (READ: the word for an aggregate type in a message: "union" for kind 12, else "class/struct" under the C++ dialect byte, "struct" in C (parse_postfix_expression's "%s has no member", convert_for_assignment, initialize_struct, complete_struct_descriptor). Stub category a before: a C path. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char str_union[] __asm__("s_union_004adf28");
extern char str_class_struct[] __asm__("s_class/struct_004adf30");
extern char opt_50_dialect __asm__("DAT_004be690");
extern char str_struct[] __asm__("s_struct_004adf40");
char *__cdecl describe_type_text(_BYTE *aggregate_header) __asm__("FUN_00474ab0");

char *__cdecl describe_type_text(_BYTE *aggregate_header)
{
  if ( (*aggregate_header & 0xF) == 0xC )
    return str_union;
  if ( opt_50_dialect )
    return str_class_struct;
  return str_struct;
}
