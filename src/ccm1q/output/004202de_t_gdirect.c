/* 004202de t_gdirect (BINARY_TAG: string t_gdirect) */
#include "ccm1q_raw.h"
extern char *register_names __asm__("PTR_DAT_004abf78");
extern char opt_16 __asm__("DAT_004be656");
extern __int16 ptrf_option __asm__("DAT_004bdb7a");
extern char target_cpu_flags_3 __asm__("DAT_004bd3fc+3");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_and_w_0xff[] __asm__("s_AND.W_#0xFF,%s_004a4730");
extern char str_ext_w[] __asm__("s_EXT.W_%s_004a4724");
extern BOOL __cdecl fits_signed(int, int) __asm__("FUN_0048f5e1");
extern char *__cdecl emit_switch_jump(unsigned int, int, int, char) __asm__("FUN_004204c3");
extern char str_and_w_0xffff[] __asm__("s_AND.W_#0xFFFF,%s_004a4750");
extern char str_ext_l[] __asm__("s_EXT.L_%s_004a4744");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_t_gdirect[] __asm__("s_t_gdirect_004a4764");
char *__cdecl t_gdirect(SdsNodeCandidate *selector, unsigned int table_label, int table_span) __asm__("FUN_004202de");

char *__cdecl t_gdirect(SdsNodeCandidate *selector, unsigned int table_label, int table_span)
{
  unsigned int value_class; // eax
  BOOL word_fits; // eax
  BOOL long_fits; // eax
  int class_size; // [esp+Ch] [ebp-1Ch]
  int register_index; // [esp+18h] [ebp-10h]
  const char *register_name; // [esp+1Ch] [ebp-Ch]
  char index_size; // [esp+20h] [ebp-8h]
  char operation_size; // [esp+24h] [ebp-4h]

  register_index = (int)selector->value_or_left_1c;
  register_name = (&register_names)[register_index];
  if ( opt_16 && ptrf_option != 2 && (target_cpu_flags_3 & 0x10) != 0 )
    operation_size = 76;
  else
    operation_size = 87;
  value_class = backend_type_class(&selector->type_header);
  class_size = class_size_bytes(value_class);
  switch ( class_size )
  {
    case 1:
      index_size = 87;
      if ( (table_span & 0x80u) != 0 )
        lib_fprintf(asm_output, str_and_w_0xff, register_name);
      else
        lib_fprintf(asm_output, str_ext_w, register_name);
      break;
    case 2:
      if ( operation_size == 76 )
        word_fits = fits_signed(4 * table_span, 16);
      else
        word_fits = fits_signed(2 * table_span, 16);
      if ( word_fits )
        return emit_switch_jump(table_label, table_span, register_index, 87);
      index_size = 76;
      if ( (table_span & 0x8000) != 0 )
        lib_fprintf(asm_output, str_and_w_0xffff, register_name);
      else
        lib_fprintf(asm_output, str_ext_l, register_name);
      break;
    case 4:
      index_size = 76;
      if ( operation_size == 76 )
        long_fits = fits_signed(4 * table_span, 16);
      else
        long_fits = fits_signed(2 * table_span, 16);
      if ( long_fits )
        index_size = 87;
      break;
    default:
      /* Internal diagnostic 0x229 terminates the compiler in report_diagnostic. */
      ccm_template_error(str_t_gdirect);
      __builtin_unreachable();
  }
  return emit_switch_jump(table_label, table_span, register_index, index_size);
}
