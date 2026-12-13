#include "compiler_abi.h"
#include "target_profile.h"
#include "options_file.h"
extern char *register_names;
extern short function_pointer_width;
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl class_size_bytes(unsigned int type_class);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_and_w_0xff[];
extern char str_ext_w[];
extern int __cdecl fits_signed(int, int);
extern char *__cdecl emit_switch_jump(unsigned int, int, int, char);
extern char str_and_w_0xffff[];
extern char str_ext_l[];
extern char __cdecl ccm_template_error(char *Source);
extern char str_t_gdirect[];
char *__cdecl t_gdirect(SdsExpression *selector, unsigned int table_label, int table_span);

char *__cdecl t_gdirect(SdsExpression *selector, unsigned int table_label, int table_span)
{
  unsigned int value_class;
  int word_fits;
  int long_fits;
  int class_size;
  int register_index;
  const char *register_name;
  char index_size;
  char operation_size;

  register_index = (int)selector->value_or_left;
  register_name = (&register_names)[register_index];
  if ( compiler_options.use_long_branches && function_pointer_width != 2 && (target_profile.cpu_flags & M68K_CPU_LONG_BRANCH_AND_LINK) != 0 )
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
