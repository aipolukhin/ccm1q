/* Inverse of integer_class_of_size (00486c62), from its code: it compares the size with
   the char, short, int and long widths in turn (2, 3, 4, 5 for the first equal one, 0
   for none).  So class c has the size of its width unless an earlier width is the same
   (then no size), and 0 has every size but the four widths. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern short type_widths_inverse[4] __asm__("DAT_004bdb84");   /* char, short, int, long */

static int compare_ints(const void *a, const void *b)
{
  int x = *(const int *)a, y = *(const int *)b;
  return (x > y) - (x < y);
}

void inv_integer_class_of_size(int integer_class, InvValueSet *sizes)
{
  int k, earlier;
  sizes->except = 0, sizes->count = 0;
  if ( integer_class == 0 )
  {
    sizes->except = 1;
    for ( k = 0; k < 4; ++k )
      sizes->value[sizes->count++] = type_widths_inverse[k];
    qsort(sizes->value, 4, sizeof(int), compare_ints);
    return;
  }
  if ( integer_class < 2 || integer_class > 5 )
    return;
  for ( earlier = 0; earlier < integer_class - 2; ++earlier )
    if ( type_widths_inverse[earlier] == type_widths_inverse[integer_class - 2] )
      return;
  sizes->value[sizes->count++] = type_widths_inverse[integer_class - 2];
}
