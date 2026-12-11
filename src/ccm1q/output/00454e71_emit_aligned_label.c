/* 00454e71 emit_aligned_label (READ: select_section, a new internal id as a label, "\tALIGN\t<n>" unless 1, a label symbol of class 8 flagged 8) */
#include "ccm1q_raw.h"
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int ccm_new_internal_name_id() __asm__("FUN_004058a7");
extern int __cdecl put_internal_label(unsigned int a1) __asm__("FUN_00454c89");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *align_directive_text __asm__("PTR_s_ALIGN_004ae7ac");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char str_012345678_004a7bb0[] __asm__("s_012345678_004a7bb0");
extern char str_012345678_004a7ba4[] __asm__("s_012345678_004a7ba4");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
extern int __cdecl new_valued_label_symbol(int a1, int a2) __asm__("FUN_00454e17");
int __cdecl emit_aligned_label(int section, int alignment) __asm__("FUN_00454e71");

int __cdecl emit_aligned_label(int section, int alignment)
{
  int result; // eax
  int label_id; // [esp+10h] [ebp-4h]

  select_section(section);
  label_id = ccm_new_internal_name_id();
  put_internal_label(label_id);
  if ( alignment != 1 )
  {
    lib_fputs(align_directive_text, asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(str_012345678_004a7bb0[alignment], asm_output);
    else
      *asm_output->_ptr++ = str_012345678_004a7ba4[alignment];
  }
  if ( --asm_output->_cnt < 0 )
    lib_flsbuf(10, asm_output);
  else
    *asm_output->_ptr++ = 10;
  check_output_stream((int)asm_output);
  result = new_valued_label_symbol(label_id, 8);
  *(_DWORD *)(result + 8) |= 8u;
  return result;
}
