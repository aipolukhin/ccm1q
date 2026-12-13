#include "compiler_abi.h"
extern unsigned char *gensym_stmt(unsigned int);
extern int put_label(char *Buffer);
int put_stmt_label(unsigned int statement_number)
{
  char *label_text;

  label_text = gensym_stmt(statement_number);
  return put_label(label_text);
}
