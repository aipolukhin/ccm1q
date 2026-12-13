#include "compiler_abi.h"
extern unsigned char *__cdecl gensym_stmt(unsigned int);
extern int __cdecl put_label(char *Buffer);
int __cdecl put_stmt_label(unsigned int statement_number);

int __cdecl put_stmt_label(unsigned int statement_number)
{
  char *label_text;

  label_text = gensym_stmt(statement_number);
  return put_label(label_text);
}
