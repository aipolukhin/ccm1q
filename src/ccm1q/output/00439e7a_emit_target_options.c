/* 00439e7a emit_target_options (READ: the OPTION lines: target name and flags (gG_kwi), symlength, the type widths, ldouble/ptrd/ptrf/sizeof) */
#include "ccm1q_raw.h"
extern char opt_21 __asm__("DAT_004be661");
extern char keep_output_flag __asm__("DAT_004a26ac");
extern char opt_14_copy __asm__("DAT_004b58b4");
extern char opt_15_copy __asm__("DAT_004b58b8");
extern char *__cdecl target_name_text(unsigned __int16) __asm__("FUN_0049216e");
extern __int16 target_magic __asm__("DAT_004b5cc8");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_target_flags[] __asm__("s_%starget=%s,flags=%s_004a6414");
extern char *option_directive __asm__("PTR_s_OPTION_004ae7c4");
extern char str_symlength[] __asm__("s_,symlength=%d_004a642c");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern char symbol_length_set __asm__("DAT_004a2768");
extern char str_char_short_int_long[] __asm__("s_%schar=%d,short=%d,int=%d,long=%_004a643c");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern __int16 short_type_width __asm__("DAT_004bdb86");
extern __int16 int_type_width __asm__("DAT_004bdb88");
extern __int16 long_type_width __asm__("DAT_004bdb8a");
extern __int16 ccm1q_ref_004bdb8c __asm__("DAT_004bdb8c");
extern __int16 ccm1q_ref_004bdb8e __asm__("DAT_004bdb8e");
extern char str_ldouble_ptrd_ptrf_siz[] __asm__("s_%sldouble=%d,ptrd=%d,ptrf=%d,siz_004a6474");
extern __int16 ccm1q_ref_004bdb90 __asm__("DAT_004bdb90");
extern __int16 ccm_internal_object_unit __asm__("DAT_004bdb78");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern int __cdecl check_output_stream(int) __asm__("FUN_0048f3d0");
int emit_target_options() __asm__("FUN_00439e7a");

int emit_target_options()
{
  char *target_name; // eax
  char flag_letters[20]; // [esp+Ch] [ebp-18h] BYREF
  char *flag_end; // [esp+20h] [ebp-4h]

  qmemcpy(flag_letters, "gG", 2);
  flag_end = &flag_letters[2];
  if ( opt_21 )
    *flag_end++ = 95;
  if ( keep_output_flag )
    *flag_end++ = 107;
  if ( opt_14_copy )
    *flag_end++ = 119;
  if ( opt_15_copy )
    *flag_end++ = 105;
  *flag_end++ = 0;
  target_name = target_name_text(target_magic);
  lib_fprintf(asm_output, str_target_flags, option_directive, target_name, flag_letters);
  if ( symbol_length_set )
  {
    lib_fprintf(asm_output, str_symlength, symbol_length_limit + 1);
  }
  else if ( --asm_output->_cnt < 0 )
  {
    lib_flsbuf(10, asm_output);
  }
  else
  {
    *asm_output->_ptr++ = 10;
  }
  lib_fprintf(
    asm_output,
    str_char_short_int_long,
    option_directive,
    char_type_width,
    short_type_width,
    int_type_width,
    long_type_width,
    ccm1q_ref_004bdb8c,
    ccm1q_ref_004bdb8e);
  lib_fprintf(
    asm_output,
    str_ldouble_ptrd_ptrf_siz,
    option_directive,
    ccm1q_ref_004bdb90,
    ccm_internal_object_unit,
    ptrf_option,
    ccm_type_widths[sizeof_result_type->kind_qualifiers & 0xF],
    1856);
  return check_output_stream((int)asm_output);
}
