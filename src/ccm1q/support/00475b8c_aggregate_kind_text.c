/* 00475b8c aggregate_kind_text (READ: IDA Pro 9.3 at 00475b92–00475bbf returns the original diagnostic string for the aggregate allocation mode. Mode 6 selects "union" before the dialect check. The caller at 00475b71 passes the result to "invalid empty %s".) */
#include "ccm1q_raw.h"
extern const char str_union_004ae128[] __asm__("s_union_004ae128");
extern const char str_class_struct_004ae130[] __asm__("s_class/struct_004ae130");
extern char opt_50_dialect __asm__("DAT_004be690");
extern const char str_struct_004ae140[] __asm__("s_struct_004ae140");
const char *__cdecl aggregate_kind_text(int allocation_mode) __asm__("FUN_00475b8c");

const char *__cdecl aggregate_kind_text(int allocation_mode)
{
  if ( allocation_mode == 6 )
    return str_union_004ae128;
  if ( opt_50_dialect )
    return str_class_struct_004ae130;
  return str_struct_004ae140;
}
