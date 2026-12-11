/* 00455682 mkinter (BINARY_TAG: its error template name "mkinter"; names the temporary "_t_%d") */
#include "ccm1q_raw.h"
extern int lib_sprintf(char *const Buffer, const char *const Format, ...) __asm__("_sprintf");
extern char str_t[] __asm__("s__t_%d_004a7bf8");
extern int temporaries_count __asm__("DAT_004a7b7c");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_mkinter[] __asm__("s_mkinter_004a7c00");
extern char temporaries_closed __asm__("DAT_004bd6c0");
extern int function_block_scope __asm__("DAT_004be880");
extern int current_block_scope __asm__("DAT_004be878");
extern int internal_symbol_tail __asm__("DAT_004bc81c");
extern int return_label __asm__("DAT_004bd6ac");
extern int *__cdecl ccm_create_internal_symbol(int *a1, char *Source, char a3, int a4) __asm__("FUN_004291f5");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char a2, int a3) __asm__("FUN_0042fe77");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern int current_function_symbol __asm__("DAT_004bd6a8");
int __cdecl mkinter(const SdsTypeHeaderCandidate *source_header) __asm__("FUN_00455682");

int __cdecl mkinter(const SdsTypeHeaderCandidate *source_header)
{
  int *function_first; // [esp+Ch] [ebp-34h]
  char temporary_name[20]; // [esp+10h] [ebp-30h] BYREF
  char move_to_function; // [esp+24h] [ebp-1Ch]
  SdsTypeHeaderCandidate temporary_type; // [esp+28h] [ebp-18h] BYREF
  int frame_word; // [esp+30h] [ebp-10h]
  _DWORD *tail_before; // [esp+34h] [ebp-Ch]
  int temporary; // [esp+38h] [ebp-8h]
  int temporary_out; // [esp+3Ch] [ebp-4h] BYREF

  lib_sprintf(temporary_name, str_t, ++temporaries_count);
  if ( temporaries_closed )
    ccm_template_error(str_mkinter);
  if ( function_block_scope && current_block_scope == function_block_scope )
    frame_word = *(_DWORD *)(function_block_scope + 4);
  else
    frame_word = current_block_scope;
  if ( return_label )
  {
    move_to_function = 1;
    tail_before = (_DWORD *)internal_symbol_tail;
  }
  else
  {
    move_to_function = 0;
  }
  ccm_create_internal_symbol(&temporary_out, temporary_name, 96, 0);
  temporary = temporary_out;
  *(_DWORD *)(temporary_out + 8) = 4194570;
  temporary_type = *source_header;
  clear_qualifiers(&temporary_type, 192, 3);
  copy_words8((_DWORD *)(temporary + 24), &temporary_type);
  *(_DWORD *)(temporary + 44) = frame_word;
  if ( move_to_function )
  {
    if ( current_function_symbol )
    {
      *tail_before = 0;
      internal_symbol_tail = (int)tail_before;
      function_first = *(int **)current_function_symbol;
      if ( *(_DWORD *)current_function_symbol )
      {
        *(_DWORD *)temporary_out = *function_first;
        *function_first = temporary_out;
      }
    }
  }
  return temporary_out;
}
