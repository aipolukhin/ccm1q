#include "compiler_abi.h"
#include "assembly_output.h"
#include "label_text.h"

void put_stmt_label_line(unsigned int statement_number)
{
  char *label_text;

  label_text = format_statement_label(statement_number);
  put_label_line(label_text);
}
