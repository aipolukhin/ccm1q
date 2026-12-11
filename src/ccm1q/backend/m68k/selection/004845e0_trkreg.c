/* 004845e0 trkreg (BINARY_TAG: prints "trkreg( r=%s, en=" under opt_37; records a reuse entry (register, memory class, expression, dependency mask) unless a duplicate's clone is already in the register) */
#include "ccm1q_raw.h"
extern char clone_memory_class __asm__("DAT_004bc461");
extern int clone_dependency_mask __asm__("DAT_004bc45c");
extern SdsNodeCandidate *__cdecl backend_clone_expression_form(_DWORD *a1, int a2) __asm__("FUN_004215d8");
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_trkreg_r_en[] __asm__("s_trkreg(_r=%s,_en=_004b4a54");
extern char *register_names __asm__("PTR_DAT_004abf78");
extern int __cdecl print_hex_word(FILE *Stream, int) __asm__("FUN_0048f251");
extern FILE debug_output_file __asm__("DAT_004b60a0");
extern char str_dupflg_eind_regs[] __asm__("s_,_dupflg=%d,_eind=%x,_regs=%lx)_004b4a68");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char opt_37 __asm__("DAT_004be677");
extern SdsReuseEntryCandidate *__cdecl reuse_entry_allocate(void) __asm__("FUN_00483589");
extern SdsReuseEntryCandidate *__cdecl reuse_list_push(SdsReuseEntryCandidate **head, SdsReuseEntryCandidate *entry) __asm__("FUN_004835cf");
extern SdsReuseEntryCandidate *reuse_entries __asm__("DAT_004bb8a8");
extern char opt_2f __asm__("DAT_004be66f");
extern int __cdecl find_register_node(SdsNodeCandidate *node, int a2) __asm__("FUN_00420a13");
SdsNodeCandidate *__cdecl trkreg(int tracked_register, SdsNodeCandidate *tracked_expression, int duplicate, char entry_memory_class, SdsNodeCandidate *entry_dependency_mask) __asm__("FUN_004845e0");

SdsNodeCandidate *__cdecl trkreg(int tracked_register, SdsNodeCandidate *tracked_expression, int duplicate, char entry_memory_class, SdsNodeCandidate *entry_dependency_mask)
{
  SdsNodeCandidate *result; // eax
  SdsReuseEntryCandidate *new_entry; // eax

  if ( duplicate )
  {
    clone_memory_class = 0;
    clone_dependency_mask = 0;
    result = backend_clone_expression_form(tracked_expression, 1);
    tracked_expression = result;
  }
  else
  {
    clone_memory_class = entry_memory_class;
    result = entry_dependency_mask;
    clone_dependency_mask = (int)entry_dependency_mask;
  }
  if ( !duplicate
    || tracked_expression
    && (opt_2f || (result = (SdsNodeCandidate *)clone_memory_class) == nullptr)
    && (result = (SdsNodeCandidate *)find_register_node(tracked_expression, tracked_register)) == nullptr )
  {
    if ( opt_37 )
    {
      lib_printf(str_trkreg_r_en, (&register_names)[tracked_register]);
      print_hex_word(&debug_output_file, (int)tracked_expression);
      lib_printf(str_dupflg_eind_regs, duplicate, clone_memory_class, clone_dependency_mask);
      dump_expression_node((int)tracked_expression);
    }
    new_entry = reuse_entry_allocate();
    new_entry->register_id = tracked_register;
    new_entry->memory_class = clone_memory_class;
    new_entry->expression = tracked_expression;
    new_entry->dependency_mask = clone_dependency_mask;
    return (SdsNodeCandidate *)reuse_list_push(&reuse_entries, new_entry);
  }
  return result;
}
