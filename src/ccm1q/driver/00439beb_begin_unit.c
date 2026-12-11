/* 00439beb begin_unit (READ: output header records, unit init) */
#include "ccm1q_raw.h"
extern int unit_symbol __asm__("DAT_004bdb7c");
extern char labels_used __asm__("DAT_004bd6f8");
extern char include_unit_flag __asm__("DAT_004bdb02");
extern int __cdecl path_basename(char *Str) __asm__("FUN_004906eb");
extern _DWORD *__cdecl ccm_create_internal_symbol(_DWORD *, char *Source, char, int) __asm__("FUN_004291f5");
extern int __cdecl note_source_directory(char *Source) __asm__("FUN_0047b315");
extern char opt_34 __asm__("DAT_004be674");
extern char opt_32 __asm__("DAT_004be672");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char output_base_name __asm__("DAT_004bd700");
extern const char *translation_unit_input_name;
extern int open_assembly_output() __asm__("FUN_00417bc0");
extern int reset_name_list(void) __asm__("FUN_004547c1");
extern int init_mode_stack(void) __asm__("FUN_004548ae");
extern int clear_float_constants(void) __asm__("FUN_00441450");
extern int init_unit_modes(void) __asm__("FUN_00478270");
extern int reset_internal_labels(void) __asm__("FUN_004057e0");
extern int init_frame_register_nodes(void) __asm__("FUN_00467fe1");
extern char *section_names __asm__("DAT_004be5e0");
extern _UNKNOWN section_name_copies __asm__("DAT_004be610");
extern int set_mode(void) __asm__("FUN_00454736");
extern void __cdecl set_alignment_ceiling(int requested_alignment) __asm__("FUN_0045474b");
extern void __cdecl set_alignment_floor(int requested_alignment) __asm__("FUN_00454772");
extern int __cdecl exchange_unit_flag(char) __asm__("FUN_00454799");
extern int return_label __asm__("DAT_004bd6ac");
extern int current_function_symbol __asm__("DAT_004bd6a8");
extern unsigned int ccm_busy_register_mask __asm__("DAT_004bdc48");
int __cdecl begin_unit(char *source, int include_mode) __asm__("FUN_00439beb");

int __cdecl begin_unit(char *source, int include_mode)
{
  char *base_name; // eax
  int result; // eax
  char *include_name; // eax
  char **section_slot; // [esp+Ch] [ebp-18h]
  char **section_copy; // [esp+14h] [ebp-10h]
  char **section_cursor; // [esp+18h] [ebp-Ch]
  int debug_mode; // [esp+1Ch] [ebp-8h]
  int source_symbol; // [esp+20h] [ebp-4h] BYREF

  unit_symbol = 0;
  labels_used = 0;
  if ( include_mode )
  {
    include_unit_flag = 1;
    include_name = (char *)path_basename(source);
    ccm_create_internal_symbol(&unit_symbol, include_name, 110, 0);
    return note_source_directory(source);
  }
  else
  {
    debug_mode = 0;
    if ( opt_32 )
    {
      if ( opt_34 )
        debug_mode = 1;
      else
        debug_mode = 2;
    }
    lib_strcpy(&output_base_name, translation_unit_input_name ? translation_unit_input_name : source);
    base_name = (char *)path_basename(source);
    *(_DWORD *)(*ccm_create_internal_symbol(&source_symbol, base_name, 112, 0) + 4) = debug_mode;
    note_source_directory(source);
    open_assembly_output();
    reset_name_list();
    init_mode_stack();
    clear_float_constants();
    init_unit_modes();
    reset_internal_labels();
    init_frame_register_nodes();
    section_cursor = &section_names;
    section_copy = (char **)&section_name_copies;
    do
    {
      section_slot = section_cursor++;
      *section_slot = *section_copy++;
    }
    while ( *section_slot );
    set_mode();
    set_alignment_ceiling(0);
    set_alignment_floor(0);
    result = exchange_unit_flag(0);
    return_label = 0;
    current_function_symbol = 0;
    ccm_busy_register_mask = 0;
  }
  return result;
}
