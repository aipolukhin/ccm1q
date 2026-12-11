/* Inverse of emit_target_options (00439e7a), from its code: the option lines written to
   asm_output from the state: "<OPTION>target=<target_name_text of target_magic>,flags=gG"
   with _ (opt_21), k (keep_output_flag), w (004b58b4), i (004b58b8), then ",symlength=n+1"
   (004a2768 set) or a newline; the type widths line; the ldouble, ptrd, ptrf, sizeof and
   1856 line; the value the stream check's.  The state is not changed, so the text is a
   member when it is the one the state prints: read back by printing it once and comparing
   (inv_emit_target_options_holds: 1, or 0; target_name_text's own buffer is its inverse's). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char opt_21_target_options __asm__("DAT_004be661");
extern char keep_output_flag_target_options __asm__("DAT_004a26ac");
extern char flag_w_target_options __asm__("DAT_004b58b4");
extern char flag_i_target_options __asm__("DAT_004b58b8");
extern char *option_directive_target_options __asm__("PTR_s_OPTION_004ae7c4");
extern char str_target_flags_target_options[] __asm__("s_%starget=%s,flags=%s_004a6414");
extern char str_symlength_target_options[] __asm__("s_,symlength=%d_004a642c");
extern char symlength_set_target_options __asm__("DAT_004a2768");
extern unsigned short symlength_target_options __asm__("DAT_004a2764");
extern char str_widths_target_options[] __asm__("s_%schar=%d,short=%d,int=%d,long=%_004a643c");
extern short type_widths_target_options[7] __asm__("DAT_004bdb84");
extern char str_ldouble_target_options[] __asm__("s_%sldouble=%d,ptrd=%d,ptrf=%d,siz_004a6474");
extern short internal_object_unit_target_options __asm__("DAT_004bdb78");
extern short ptrf_option_target_options __asm__("DAT_004bdb7a");
extern unsigned char *sizeof_result_type_target_options __asm__("DAT_004bd6f4");
extern short ccm_type_widths_target_options[] __asm__("DAT_004bdb80");
int inv_emit_target_options_holds(const char *text, const char *target_name)
{
  static char want[1024];
  char flags[8];
  int n, k = 2;
  flags[0] = 'g', flags[1] = 'G';
  if ( opt_21_target_options )
    flags[k++] = '_';
  if ( keep_output_flag_target_options )
    flags[k++] = 'k';
  if ( flag_w_target_options )
    flags[k++] = 'w';
  if ( flag_i_target_options )
    flags[k++] = 'i';
  flags[k] = 0;
  n = snprintf(want, sizeof(want), str_target_flags_target_options, option_directive_target_options, target_name, flags);
  if ( symlength_set_target_options )
    n += snprintf(want + n, sizeof(want) - (unsigned int)n, str_symlength_target_options, symlength_target_options + 1);
  else
    want[n++] = '\n', want[n] = 0;
  n += snprintf(want + n, sizeof(want) - (unsigned int)n, str_widths_target_options, option_directive_target_options, type_widths_target_options[0],
                type_widths_target_options[1], type_widths_target_options[2], type_widths_target_options[3], type_widths_target_options[4],
                type_widths_target_options[5]);
  snprintf(want + n, sizeof(want) - (unsigned int)n, str_ldouble_target_options, option_directive_target_options, type_widths_target_options[6],
           internal_object_unit_target_options, ptrf_option_target_options, ccm_type_widths_target_options[sizeof_result_type_target_options[0] & 15], 1856);
  return !strcmp(want, text);
}
