/* 00454c5e put_export_line (READ: the EXPORT directive and the label line) */
#include "ccm1q_raw.h"
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *export_directive __asm__("PTR_s_EXPORT_004ae7c0");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl put_label_line(char *Buffer) __asm__("FUN_00454bfc");
int __cdecl put_export_line(char *export_name) __asm__("FUN_00454c5e");

int __cdecl put_export_line(char *export_name)
{
  lib_fputs(export_directive, asm_output);
  return put_label_line(export_name);
}
