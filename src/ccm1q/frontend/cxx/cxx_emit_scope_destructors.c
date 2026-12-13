/* Copies and emits the requested number of saved destructor expressions in reverse scope order. All paths discard the incidental return register. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern int local_frame_bytes;
extern char __cdecl ccm_template_error(char *) __attribute__((noreturn));
extern char str_cxxdstr[];
extern int __cdecl get_compiler_list_entry(const SdsNameListBlock *, int, int, int);
extern SdsNameListBlock *cxx_parameter_destructors;
extern int cxx_parameter_destructor_count;
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern void __cdecl add_or_note_expression(int);
void __cdecl cxx_emit_scope_destructors(int cleanup_count);

void __cdecl cxx_emit_scope_destructors(int cleanup_count)
{
  int index = local_frame_bytes;
  while ( --cleanup_count >= 0 )
  {
    if ( !index )
      ccm_template_error(str_cxxdstr);
    unsigned int *saved_destruction = (unsigned int *)get_compiler_list_entry(cxx_parameter_destructors, --index, cxx_parameter_destructor_count, 0);
    unsigned short *destruction = copy_expression_tree(saved_destruction);
    add_or_note_expression((int)destruction);
  }
}
