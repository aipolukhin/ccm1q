/* 00420119 t_gror (BINARY_TAG: strings "t_gror - 1/2" (its internal errors); switch_prepare / switch_range with a stride (bias): the selector register rotated right by the bias in its width (ROR.B; RO%c.W, ROR or ROL by 16 - n; RO%c.L with SWAP above 8) into the assembly output. Restored in Phase 4 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl class_size_bytes(unsigned int type_class) __asm__("FUN_004863f0");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_t_gror_1[] __asm__("s_t_gror_-_1_004a46d0");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_ror_b[] __asm__("s_ROR.B_#%d,%s_004a46dc");
extern char str_ro_w[] __asm__("s_RO%c.W_#%d,%s_004a46ec");
extern char str_swap[] __asm__("s_SWAP_%s_004a46fc");
extern char str_ro_l[] __asm__("s_RO%c.L_#%d,%s_004a4708");
extern char str_t_gror_2[] __asm__("s_t_gror_-_2_004a4718");
int __cdecl t_gror(SdsTypeHeaderCandidate *selector_header, int rotate_count) __asm__("FUN_00420119");

int __cdecl t_gror(SdsTypeHeaderCandidate *selector_header, int rotate_count)
{
  unsigned int selector_class; // eax
  int result; // eax
  int width_bytes; // [esp+14h] [ebp-Ch]
  char word_direction; // [esp+18h] [ebp-8h]
  char long_direction; // [esp+18h] [ebp-8h]
  const char *register_text; // [esp+1Ch] [ebp-4h]

  selector_class = backend_type_class(selector_header);
  width_bytes = class_size_bytes(selector_class);
  register_text = (&register_names)[(int)selector_header[3].derivation_table];
  if ( 8 * width_bytes <= rotate_count )
    ccm_template_error(str_t_gror_1);
  switch ( width_bytes )
  {
    case 1:
      return lib_fprintf(asm_output, str_ror_b, rotate_count, register_text);
    case 2:
      if ( rotate_count <= 8 )
        word_direction = 82;
      else
        word_direction = 76;
      if ( rotate_count <= 8 )
        return lib_fprintf(asm_output, str_ro_w, word_direction, rotate_count, register_text);
      else
        return lib_fprintf(asm_output, str_ro_w, word_direction, 16 - rotate_count, register_text);
    case 4:
      if ( rotate_count > 8 )
      {
        if ( rotate_count < 24 )
        {
          lib_fprintf(asm_output, str_swap, register_text);
          if ( rotate_count <= 16 )
          {
            if ( rotate_count >= 16 )
            {
              long_direction = 0;
            }
            else
            {
              long_direction = 76;
              rotate_count = 16 - rotate_count;
            }
          }
          else
          {
            long_direction = 82;
            rotate_count -= 16;
          }
        }
        else
        {
          long_direction = 76;
          rotate_count = 32 - rotate_count;
        }
      }
      else
      {
        long_direction = 82;
      }
      result = long_direction;
      if ( long_direction )
        return lib_fprintf(asm_output, str_ro_l, long_direction, rotate_count, register_text);
      break;
    default:
      return ccm_template_error(str_t_gror_2);
  }
  return result;
}
