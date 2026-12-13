#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_t[];
extern int temporaries_count;
extern int __cdecl ccm_template_error(char *Source);
extern char str_mkinter[];
extern char temporaries_closed;
extern int function_block_scope;
extern int current_block_scope;
extern int internal_symbol_tail;
extern int return_label;
extern int *__cdecl ccm_create_internal_symbol(int *, char *Source, char, int);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char, int);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int current_function_symbol;
int __cdecl mkinter(const SdsTypeHeader *source_header);

int __cdecl mkinter(const SdsTypeHeader *source_header)
{
  int *function_first;
  char temporary_name[20];
  char move_to_function;
  SdsTypeHeader temporary_type;
  int frame_word;
  unsigned int *tail_before;
  int temporary;
  int temporary_out;

  lib_sprintf(temporary_name, str_t, ++temporaries_count);
  if ( temporaries_closed )
    ccm_template_error(str_mkinter);
  if ( function_block_scope && current_block_scope == function_block_scope )
    frame_word = *(unsigned int *)(function_block_scope + 4);
  else
    frame_word = current_block_scope;
  if ( return_label )
  {
    move_to_function = 1;
    tail_before = (unsigned int *)internal_symbol_tail;
  }
  else
  {
    move_to_function = 0;
  }
  ccm_create_internal_symbol(&temporary_out, temporary_name, SDS_SYMBOL_FRAME_OBJECT, 0);
  temporary = temporary_out;
  *(unsigned int *)(temporary_out + 8) = 4194570;
  temporary_type = *source_header;
  clear_qualifiers(&temporary_type, 192, 3);
  copy_words8((unsigned int *)(temporary + 24), &temporary_type);
  *(unsigned int *)(temporary + 44) = frame_word;
  if ( move_to_function )
  {
    if ( current_function_symbol )
    {
      *tail_before = 0;
      internal_symbol_tail = (int)tail_before;
      function_first = *(int **)current_function_symbol;
      if ( *(unsigned int *)current_function_symbol )
      {
        *(unsigned int *)temporary_out = *function_first;
        *function_first = temporary_out;
      }
    }
  }
  return temporary_out;
}
