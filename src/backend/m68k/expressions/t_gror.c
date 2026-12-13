#include "compiler_abi.h"
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl class_size_bytes(unsigned int type_class);
extern char *register_names;
extern int __cdecl ccm_template_error(char *Source);
extern char str_t_gror_1[];
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_ror_b[];
extern char str_ro_w[];
extern char str_swap[];
extern char str_ro_l[];
extern char str_t_gror_2[];
int __cdecl t_gror(SdsTypeHeader *selector_header, int rotate_count);

int __cdecl t_gror(SdsTypeHeader *selector_header, int rotate_count)
{
  unsigned int selector_class;
  int result;
  int width_bytes;
  char word_direction;
  char long_direction;
  const char *register_text;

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
