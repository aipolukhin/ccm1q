/* 004825fe peep_put_stage (READ: prints a stage buffer (comments, then label)) */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl lib_fputc(int Character, FILE *Stream) __asm__("_fputc");
BOOL __cdecl peep_put_stage(char *stage, int newline_before, int newline_after) __asm__("FUN_004825fe");

BOOL __cdecl peep_put_stage(char *stage, int newline_before, int newline_after)
{
  int label_state; // [esp+Ch] [ebp-8h]
  size_t comments_length; // [esp+10h] [ebp-4h]

  label_state = 0;
  comments_length = lib_strlen(stage);
  if ( stage[comments_length - 1] == 10 )
    lib_fputs(stage, asm_output);
  if ( stage[512] )
  {
    label_state = 1;
    if ( newline_before )
      lib_fputc(10, asm_output);
    lib_fputs(stage + 512, asm_output);
    if ( newline_after )
    {
      label_state = 2;
      lib_fputc(10, asm_output);
    }
  }
  if ( stage[comments_length - 1] != 10 )
    lib_fputs(stage, asm_output);
  *stage = 0;
  stage[512] = 0;
  return label_state == 1;
}
