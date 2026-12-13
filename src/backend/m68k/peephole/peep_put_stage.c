#include "compiler_abi.h"
#include "peephole_state.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern FILE *asm_output;
extern int __cdecl lib_fputc(int Character, FILE *Stream);

int __cdecl peep_put_stage(PeepholeStage *stage, int newline_before, int newline_after)
{
  int label_state;
  size_t comments_length;
  int comments_end_in_newline;

  label_state = 0;
  comments_length = lib_strlen(stage->comments);
  comments_end_in_newline = comments_length && stage->comments[comments_length - 1] == '\n';
  if ( comments_end_in_newline )
    lib_fputs(stage->comments, asm_output);
  if ( stage->label[0] )
  {
    label_state = 1;
    if ( newline_before )
      lib_fputc(10, asm_output);
    lib_fputs(stage->label, asm_output);
    if ( newline_after )
    {
      label_state = 2;
      lib_fputc(10, asm_output);
    }
  }
  if ( !comments_end_in_newline )
    lib_fputs(stage->comments, asm_output);
  stage->comments[0] = 0;
  stage->label[0] = 0;
  return label_state == 1;
}
