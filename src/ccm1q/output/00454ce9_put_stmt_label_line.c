/* 00454ce9 put_stmt_label_line (READ: _8<octal> + newline) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym_stmt(unsigned int a1) __asm__("FUN_00405879");
extern int __cdecl put_label_line(char *Buffer) __asm__("FUN_00454bfc");
int __cdecl put_stmt_label_line(unsigned int statement_number) __asm__("FUN_00454ce9");

int __cdecl put_stmt_label_line(unsigned int statement_number)
{
  char *label_text; // eax

  label_text = gensym_stmt(statement_number);
  return put_label_line(label_text);
}
