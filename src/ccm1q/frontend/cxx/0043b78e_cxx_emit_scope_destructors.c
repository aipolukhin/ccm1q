/* 0043b78e cxx_emit_scope_destructors (READ: IDA. Copies and emits the requested number of saved destructor expressions in reverse scope order. All paths discard the incidental return register.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern int local_frame_bytes __asm__("DAT_004bd6e0");
extern char __cdecl ccm_template_error(char *) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_cxxdstr[] __asm__("s_cxxdstr_004a656c");
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int) __asm__("FUN_004320d0");
extern SdsNameListBlock *cxx_parameter_destructors __asm__("DAT_004bd6e4");
extern int cxx_parameter_destructor_count __asm__("DAT_004b81cc");
extern _WORD *__cdecl copy_expression_tree(_DWORD *) __asm__("FUN_00421931");
extern void __cdecl add_or_note_expression(int) __asm__("FUN_0042bf31");
void __cdecl cxx_emit_scope_destructors(int cleanup_count) __asm__("FUN_0043b78e");

void __cdecl cxx_emit_scope_destructors(int cleanup_count)
{
  int index = local_frame_bytes;
  while ( --cleanup_count >= 0 )
  {
    if ( !index )
      ccm_template_error(str_cxxdstr);
    _DWORD *saved_destruction = (_DWORD *)get_compiler_list_entry(cxx_parameter_destructors, --index, cxx_parameter_destructor_count, 0);
    _WORD *destruction = copy_expression_tree(saved_destruction);
    add_or_note_expression((int)destruction);
  }
}
