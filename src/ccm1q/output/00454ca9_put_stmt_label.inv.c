/* Inverse of put_stmt_label (00454ca9), from its code: put_label of gensym_stmt's name.
   So the name by inv_put_label, the number by inv_gensym_stmt, or -1. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_put_stmt_label(const char *text, unsigned int *number)
{
  static char name[2048];
  int n = inv_put_label(text, name);
  if ( n < 0 || inv_gensym_stmt(name, number) < 0 )
    return -1;
  return n + 1;
}
