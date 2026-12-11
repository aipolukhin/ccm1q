/* Inverse of put_stmt_label_line (00454ce9), from its code: put_label_line of gensym_stmt's
   name.  So the name by inv_put_label_line, the number by inv_gensym_stmt, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_stmt_label_line(const char *text, unsigned int *number)
{
  static char name[2048];
  if ( inv_put_label_line(text, name) < 0 )
    return -1;
  return inv_gensym_stmt(name, number);
}
