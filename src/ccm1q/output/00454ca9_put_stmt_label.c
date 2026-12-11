/* 00454ca9 put_stmt_label (READ: _8<octal>) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl gensym_stmt(unsigned int a1) __asm__("FUN_00405879");
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
int __cdecl put_stmt_label(unsigned int statement_number) __asm__("FUN_00454ca9");

int __cdecl put_stmt_label(unsigned int statement_number)
{
  char *label_text; // eax

  label_text = gensym_stmt(statement_number);
  return put_label(label_text);
}
