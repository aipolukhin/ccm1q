#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int __cdecl lib_fputc(int Character, FILE *Stream);
int __cdecl peep_put_stage(char *stage, int newline_before, int newline_after);

int __cdecl peep_put_stage(char *stage, int newline_before, int newline_after)
{
  int label_state;
  size_t comments_length;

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
