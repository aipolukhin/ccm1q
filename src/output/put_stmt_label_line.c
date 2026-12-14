#include "compiler_abi.h"
#include "label_text.h"

int put_label_line(char *Buffer);
int put_stmt_label_line(unsigned int statement_number)
{
  char *label_text;

  label_text = format_statement_label(statement_number);
  return put_label_line(label_text);
}
