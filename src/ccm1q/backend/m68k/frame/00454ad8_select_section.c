/* 00454ad8 select_section (READ: prints the SECTION line when the output region changes (current_section, section_names)) */
#include "ccm1q_raw.h"
extern int current_section __asm__("DAT_004bd604");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_doreg[] __asm__("s_doreg_004a7b94");
extern char drop_region_open __asm__("DAT_004bd4bc");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *region_directive __asm__("PTR_s_REGION_004ae7c8");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char *section_names __asm__("DAT_004be5e0");
extern int __cdecl lib_flsbuf(int Ch, FILE *File) __asm__("__flsbuf");
extern _DWORD __cdecl check_output_stream(FILE *) __asm__("FUN_0048f3d0");
int __cdecl select_section(int section) __asm__("FUN_00454ad8");

int __cdecl select_section(int section)
{
  int result; // eax

  result = current_section;
  if ( section != current_section )
  {
    if ( drop_region_open )
      ccm_template_error(str_doreg);
    lib_fputs(region_directive, asm_output);
    current_section = section;
    lib_fputs((&section_names)[section], asm_output);
    if ( --asm_output->_cnt < 0 )
      lib_flsbuf(10, asm_output);
    else
      *asm_output->_ptr++ = 10;
    return check_output_stream(asm_output);
  }
  return result;
}
