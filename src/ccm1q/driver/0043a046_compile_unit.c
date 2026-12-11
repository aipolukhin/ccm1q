/* 0043a046 compile_unit (READ: external declarations, deferred blocks, unit tail) */
#include "ccm1q_raw.h"
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern int function_block_scope __asm__("DAT_004be880");
extern void __cdecl cxx_begin_unit(void) __asm__("FUN_0047e7b0");
extern char opt_50_dialect __asm__("DAT_004be690");
extern char frame_pointer_mode __asm__("DAT_004bd6a1");
extern int __cdecl declaration_statement(int, int) __asm__("FUN_004358e3");
extern void __cdecl cxx_finalize_translation_unit(void) __asm__("FUN_0047e883");
extern int __cdecl genblk(SdsCompilerBlockCandidate *first_block) __asm__("FUN_004479d4");
extern SdsCompilerBlockCandidate *unit_block __asm__("DAT_004bd670");
extern int __cdecl init_generation(struct SdsCompilerBlockCandidate *a1) __asm__("FUN_0040acd1");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_duplicate_expressions[] __asm__("s_Duplicate_Expressions_004a64a8");
extern int ccm1q_ref_004bccf0 __asm__("DAT_004bccf0");
extern char opt_57 __asm__("DAT_004be697");
extern int __cdecl select_section(int) __asm__("FUN_00454ad8");
extern int current_section __asm__("DAT_004bd604");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char *option_directive __asm__("PTR_s_OPTION_004ae7c4");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern char str_list_0[] __asm__("s_list=0_004a64c0");
extern _DWORD *tosssym(void) __asm__("FUN_0047b9d1");
extern int internal_symbol_head __asm__("DAT_004bcc28");
extern _DWORD __cdecl toobj(int, _DWORD) __asm__("FUN_0047bd6f");
extern char opt_1d __asm__("DAT_004be65d");
extern int final_output __asm__("DAT_004a26bc");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern int __cdecl stream_close_checked(FILE *Stream) __asm__("FUN_004913d0");
FILE *compile_unit() __asm__("FUN_0043a046");

FILE *compile_unit()
{
  FILE *result; // eax
  FILE *closing_output; // [esp+Ch] [ebp-8h]
  int internal_symbol; // [esp+10h] [ebp-4h]

  current_function_symbol = 0;
  cxx_current_class = nullptr;
  function_block_scope = 0;
  if ( opt_50_dialect )
    cxx_begin_unit();
  frame_pointer_mode = 0;
  declaration_statement(1, 0);
  if ( opt_50_dialect )
    cxx_finalize_translation_unit();
  genblk(unit_block);
  init_generation(unit_block);
  if ( ccm1q_ref_004bccf0 && !opt_57 )
    ccm_template_error(str_duplicate_expressions);
  if ( current_section == 8 )
    select_section(0);
  if ( !opt_1d )
  {
    lib_fputs(option_directive, asm_output);
    lib_fputs(str_list_0, asm_output);
    tosssym();
    for ( internal_symbol = internal_symbol_head; internal_symbol; internal_symbol = *(_DWORD *)internal_symbol )
    {
      if ( (*(_BYTE *)(internal_symbol + 8) & 8) == 0 )
        toobj(internal_symbol, 0);
    }
  }
  closing_output = (FILE *)final_output;
  final_output = 0;
  asm_output = nullptr;
  result = &debug_output_file;
  if ( &debug_output_file != closing_output )
    return (FILE *)stream_close_checked(closing_output);
  return result;
}
