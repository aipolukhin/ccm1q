#include "compiler_abi.h"

unsigned char *gensym_stmt(unsigned int);
int put_label_line(char *Buffer);
int put_stmt_label_line(unsigned int statement_number)
{
  char *label_text;

  label_text = gensym_stmt(statement_number);
  return put_label_line(label_text);
}
