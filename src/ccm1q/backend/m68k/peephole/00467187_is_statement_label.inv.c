/* Inverse of is_statement_label (00467187), from its code: a text of length n > 2 is a
   statement label when it is '_', '8' or '9', then octal digits only.

   The labels it accepts are put_stmt_label_line's "_8<octal>" (and "_9<octal>"):
   inv_is_statement_label gives the label of a statement number and digit (the preimage
   of 1, one text per number; any other text is a preimage of 0), and inv_statement_label_
   number reads a text the predicate accepts back into its digit and number (-1 else). */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_is_statement_label(int digit, unsigned int number, char *out)
{
  char octal[16];
  int n = 0, k = 0;
  out[k++] = '_';
  out[k++] = (char)('0' + digit);
  do
    octal[n++] = (char)('0' + (number & 7)), number >>= 3;
  while ( number );
  while ( n )
    out[k++] = octal[--n];
  out[k] = 0;
  return k;
}

int inv_statement_label_number(const char *text, int n, int *digit)
{
  int k, number = 0;
  if ( n <= 2 || text[0] != '_' || (text[1] != '8' && text[1] != '9') )
    return -1;
  for ( k = 2; k < n; ++k )
  {
    if ( text[k] < '0' || text[k] > '7' )
      return -1;
    number = number * 8 + (text[k] - '0');
  }
  *digit = text[1] - '0';
  return number;
}
